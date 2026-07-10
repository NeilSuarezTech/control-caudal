#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "PIController.h"

LiquidCrystal_I2C lcd(LCD_DIR, LCD_COLS, LCD_FILAS);
PIController pi(KP, KI, TS, 0.0, SP_MAX);

// ---- Maquina de estados del sistema -----------------------------
typedef enum {
    FASE_DIAGNOSTICO,
    FASE_BTN_OK,
    FASE_CONFIRMAR,
    FASE_ESPERA,
    FASE_CONTROL
} EstadoSistema;

EstadoSistema estado     = FASE_DIAGNOSTICO;
bool          lcd_redraw = true;

// ---- Variables del lazo de control ------------------------------
volatile unsigned long pulsos    = 0;
unsigned long tiempo_anterior    = 0;

float caudal_raw        = 0.0;
float caudal            = 0.0;
float setpoint          = 0.0;
float setpoint_anterior = -1.0;
float error             = 0.0;
int   pwm_out           = 0;
float kp_nuevo          = KP;
float ki_nuevo          = KI;
float kd_nuevo          = KD;

// ---- Contador de litros -----------------------------------------
float litros_total = 0.0;

// ---- Navegacion de pantallas ------------------------------------
// 0: Principal (SP/PV/E/Litros) | 1: Ganancias (KP/KI/KD, en vivo)
int lcd_pantalla = 0;

// ---- Variables del diagnostico ----------------------------------
bool          diag_pump_on         = false;
unsigned long diag_pump_timer      = 0;
int           diag_screen          = 0;
int           diag_screen_prev     = -1;
unsigned long diag_pulsos_timer    = 0;
unsigned long diag_pulsos_anterior = 0;
unsigned long diag_pulsos_seg      = 0;
unsigned long diag_screen_timer = 0;
unsigned long diag_draw_timer   = 0;

// ---- Temporizadores de arranque ---------------------------------
unsigned long fase_timer      = 0;
unsigned long confirmar_timer = 0;

// ---- Pulsador ---------------------------------------------------
bool          boton_prev    = HIGH;
unsigned long boton_t       = 0;
unsigned long boton_press_t = 0;
bool          boton_held    = false;

// ---- Serial -----------------------------------------------------
unsigned long serial_anterior = 0;

// ---- ISR: cuenta pulsos del sensor GFS401 -----------------------
void contar_pulso() { pulsos++; }

// ---- Entradas analogicas ----------------------------------------
float leer_setpoint() { return (analogRead(PIN_POT)    / 1023.0f) * SP_MAX; }
float leer_kp()       { return KP_MIN + (analogRead(PIN_POT_KP) / 1023.0f) * (KP_MAX - KP_MIN); }
float leer_ki()       { return KI_MIN + (analogRead(PIN_POT_KI) / 1023.0f) * (KI_MAX - KI_MIN); }
float leer_kd()       { return KD_MIN + (analogRead(PIN_POT_KD) / 1023.0f) * (KD_MAX - KD_MIN); }

float calcular_caudal() {
    noInterrupts();
    unsigned long p = pulsos; pulsos = 0;
    interrupts();
    return (p * 60.0f) / (PULSOS_POR_LITRO * TS);
}

// ================================================================
// PULSADOR
// Fases no-CONTROL: accion en flanco de bajada (igual que v3.1)
// FASE_CONTROL:     una pulsacion corta en flanco de subida alterna
//   entre pantalla 0 (Principal) y 1 (Ganancias). No hay gesto de
//   pulsacion larga: las dos pantallas corren el control en vivo,
//   asi que no hace falta un modo de ajuste separado.
// ================================================================
void verificar_boton() {
    bool est = digitalRead(PIN_BOTON);
    unsigned long ahora = millis();

    // Flanco de bajada
    if (est == LOW && boton_prev == HIGH && (ahora - boton_t) > DEBOUNCE_MS) {
        boton_t       = ahora;
        boton_press_t = ahora;
        boton_held    = true;

        switch (estado) {
            case FASE_DIAGNOSTICO:
                noInterrupts(); pulsos = 0; interrupts();
                analogWrite(PIN_PWM, 0);
                fase_timer = ahora;
                estado     = FASE_BTN_OK;
                lcd.clear();
                lcd_redraw = true;
                break;

            case FASE_BTN_OK:
                break;

            case FASE_CONFIRMAR:
                noInterrupts(); pulsos = 0; interrupts();
                caudal            = 0.0;
                litros_total      = 0.0;
                pi.reset();
                setpoint_anterior = -1.0;
                tiempo_anterior   = ahora;
                lcd_pantalla      = 0;
                estado            = FASE_CONTROL;
                lcd.clear();
                break;

            case FASE_ESPERA:
                confirmar_timer = ahora;
                estado          = FASE_CONFIRMAR;
                lcd.clear();
                lcd_redraw = true;
                break;

            case FASE_CONTROL:
                // Se procesa en flanco de subida
                break;
        }
    }

    // Flanco de subida: solo aplica en FASE_CONTROL
    if (est == HIGH && boton_prev == LOW && boton_held) {
        boton_held = false;
        if (estado == FASE_CONTROL) {
            // Pulsacion corta: alterna entre pantalla 0 y 1. Ambas
            // corren el control en vivo -- no hace falta limpiar
            // pulsos ni resetear nada al cambiar de pantalla.
            lcd_pantalla = (lcd_pantalla + 1) % 2;
            lcd.clear();
        }
    }

    boton_prev = est;
}

// ================================================================
// FASE_DIAGNOSTICO
// ================================================================
void loop_diagnostico() {
    unsigned long ahora = millis();

    if (ahora - diag_pump_timer >= DIAG_PUMP_CYCLE_MS) {
        diag_pump_on    = !diag_pump_on;
        diag_pump_timer = ahora;
        analogWrite(PIN_PWM, diag_pump_on ? DIAG_PUMP_PWM : 0);
    }
    unsigned long t_left = DIAG_PUMP_CYCLE_MS - (ahora - diag_pump_timer);

    int   adc_sp = analogRead(PIN_POT);
    int   adc_kp = analogRead(PIN_POT_KP);
    int   adc_ki = analogRead(PIN_POT_KI);
    int   adc_kd = analogRead(PIN_POT_KD);
    float v_sp   = (adc_sp / 1023.0f) * 5.0f;
    float v_kp   = (adc_kp / 1023.0f) * 5.0f;
    float v_ki   = (adc_ki / 1023.0f) * 5.0f;
    float v_kd   = (adc_kd / 1023.0f) * 5.0f;
    bool  btn    = (digitalRead(PIN_BOTON) == LOW);

    // Pulsos del sensor en la ultima ventana de 1 s (no resetea el
    // contador real: calcula la diferencia contra la lectura
    // anterior, para no interferir con nada mas). Sirve para
    // confirmar que el sensor esta midiendo mientras la bomba
    // cicla ON/OFF, antes de entrar a control.
    if (ahora - diag_pulsos_timer >= DIAG_PULSOS_WINDOW_MS) {
        diag_pulsos_timer = ahora;
        noInterrupts();
        unsigned long p = pulsos;
        interrupts();
        diag_pulsos_seg      = p - diag_pulsos_anterior;
        diag_pulsos_anterior = p;
    }

    if (ahora - diag_screen_timer >= DIAG_SCREEN_MS) {
        diag_screen       = (diag_screen + 1) % 4;
        diag_screen_timer = ahora;
    }

    bool changed = (diag_screen != diag_screen_prev);
    if (changed || (ahora - diag_draw_timer >= DIAG_DRAW_MS)) {
        diag_draw_timer = ahora;
        if (changed) { lcd.clear(); diag_screen_prev = diag_screen; }

        switch (diag_screen) {
            case 0:
                lcd.setCursor(0, 0);
                lcd.print("A0:"); lcd.print(adc_sp); lcd.print(" "); lcd.print(v_sp, 2); lcd.print("V      ");
                lcd.setCursor(0, 1);
                lcd.print("A1:"); lcd.print(adc_kp); lcd.print(" "); lcd.print(v_kp, 2); lcd.print("V      ");
                break;
            case 1:
                lcd.setCursor(0, 0);
                lcd.print("A2:"); lcd.print(adc_ki); lcd.print(" "); lcd.print(v_ki, 2); lcd.print("V      ");
                lcd.setCursor(0, 1);
                lcd.print("BTN:"); lcd.print(btn ? "PRESIONADO  " : "libre       ");
                break;
            case 2:
                lcd.setCursor(0, 0);
                lcd.print("BOMBA:"); lcd.print(diag_pump_on ? "ON " : "OFF");
                lcd.print(" t:"); lcd.print((int)(t_left / 1000)); lcd.print("s      ");
                lcd.setCursor(0, 1);
                lcd.print("PWM:"); lcd.print(diag_pump_on ? DIAG_PUMP_PWM : 0); lcd.print("/255        ");
                break;
            case 3:
                lcd.setCursor(0, 0);
                lcd.print("A3:"); lcd.print(adc_kd); lcd.print(" "); lcd.print(v_kd, 2); lcd.print("V      ");
                lcd.setCursor(0, 1);
                lcd.print("Puls:"); lcd.print(diag_pulsos_seg); lcd.print("/s ");
                lcd.print(diag_pump_on ? "ON " : "OFF"); lcd.print("  ");
                break;
        }
    }
}

// ================================================================
// FASE_BTN_OK
// ================================================================
void loop_btn_ok() {
    if (lcd_redraw) {
        lcd.setCursor(0, 0); lcd.print("*** PULSADOR  **");
        lcd.setCursor(0, 1); lcd.print("     O K !!     ");
        lcd_redraw = false;
    }
    if (millis() - fase_timer >= BTN_OK_MS) {
        confirmar_timer = millis();
        lcd.clear();
        lcd_redraw = true;
        estado = FASE_CONFIRMAR;
    }
}

// ================================================================
// FASE_CONFIRMAR
// ================================================================
void loop_confirmar() {
    if (lcd_redraw) {
        lcd.setCursor(0, 0); lcd.print("Iniciar control?");
        lcd.setCursor(0, 1); lcd.print("[Pulsar para si]");
        lcd_redraw = false;
    }
    if (millis() - confirmar_timer >= CONFIRMAR_TIMEOUT_MS) {
        lcd.clear();
        lcd_redraw = true;
        estado = FASE_ESPERA;
    }
}

// ================================================================
// FASE_ESPERA
// ================================================================
void loop_espera() {
    if (lcd_redraw) {
        lcd.setCursor(0, 0); lcd.print("En espera...    ");
        lcd.setCursor(0, 1); lcd.print("[Pulsar p/inic] ");
        lcd_redraw = false;
    }
}

// ================================================================
// FASE_CONTROL
// v4.1: las dos pantallas (0 y 1) corren el mismo calculo de control
// cada ciclo TS -- no hay pantalla congelada. La unica diferencia es
// que en pantalla 1 ademas se leen y aplican KP/KI/KD en vivo, y que
// se dibuja distinto.
// ================================================================
void loop_control() {
    unsigned long ahora = millis();
    unsigned long dt    = ahora - tiempo_anterior;

    setpoint = leer_setpoint();

    if (dt >= (unsigned long)(TS * 1000)) {

        if (fabs(setpoint - setpoint_anterior) > 0.05f) {
            pi.reset();
            setpoint_anterior = setpoint;
        }

        if (lcd_pantalla == 1) {
            kp_nuevo = leer_kp();
            ki_nuevo = leer_ki();
            kd_nuevo = leer_kd();
            pi.setGains(kp_nuevo, ki_nuevo);
            pi.setKd(kd_nuevo);
        }

        caudal_raw = calcular_caudal();
        caudal = ALPHA_FILTRO * caudal_raw + (1.0f - ALPHA_FILTRO) * caudal;
        litros_total += caudal * (TS / 60.0f);

        error         = setpoint - caudal;
        float pid_out = pi.compute(setpoint, caudal);

        if (pid_out <= 0.0f) {
            pwm_out = 0;
        } else {
            pwm_out = PWM_ARRANQUE
                      + (int)((pid_out / SP_MAX) * (float)(PWM_MAX - PWM_ARRANQUE));
        }
        analogWrite(PIN_PWM, pwm_out);

        switch (lcd_pantalla) {
            case 0:
                // Principal: SP, PV, E y litros totales acumulados
                lcd.setCursor(0, 0);
                lcd.print("SP:"); lcd.print(setpoint, 1);
                lcd.print(" PV:"); lcd.print(caudal, 1); lcd.print("      ");
                lcd.setCursor(0, 1);
                lcd.print("E:"); lcd.print(error, 1);
                lcd.print(" LT:"); lcd.print(litros_total, 2); lcd.print("  ");
                break;

            case 1:
                // Ganancias en vivo: KP/KI/KD, la bomba reacciona
                // en tiempo real mientras se giran los pots
                lcd.setCursor(0, 0);
                lcd.print("KP:"); lcd.print(kp_nuevo, 2);
                lcd.print(" KI:"); lcd.print(ki_nuevo, 2); lcd.print("  ");
                lcd.setCursor(0, 1);
                lcd.print("KD:"); lcd.print(kd_nuevo, 2);
                lcd.print("  PWM:"); lcd.print(pwm_out); lcd.print("  ");
                break;
        }

        tiempo_anterior = ahora;
    }
}

// ================================================================
// SERIAL
// ================================================================
void loop_serial() {
    unsigned long ahora = millis();
    if (ahora - serial_anterior >= SERIAL_INTERVAL) {
        serial_anterior = ahora;
        Serial.print("FASE:");  Serial.print((int)estado);
        Serial.print(",SP:");   Serial.print(setpoint,   2);
        Serial.print(",PV:");   Serial.print(caudal,     2);
        Serial.print(",PVR:");  Serial.print(caudal_raw, 2);
        Serial.print(",E:");    Serial.print(error,      2);
        Serial.print(",PWM:");  Serial.print(pwm_out);
        Serial.print(",KP:");   Serial.print(kp_nuevo,   2);
        Serial.print(",KI:");   Serial.print(ki_nuevo,   2);
        Serial.print(",KD:");   Serial.print(kd_nuevo,   2);
        Serial.print(",BTN:");  Serial.print(digitalRead(PIN_BOTON));
        Serial.print(",PAN:");  Serial.print(lcd_pantalla);
        Serial.print(",LT:");   Serial.println(litros_total, 2);
    }
}

// ================================================================
void setup() {
    pinMode(PIN_SENSOR, INPUT_PULLUP);
    pinMode(PIN_PWM,    OUTPUT);
    pinMode(PIN_IN1,    OUTPUT);
    pinMode(PIN_IN2,    OUTPUT);
    pinMode(PIN_BOTON,  INPUT_PULLUP);

    digitalWrite(PIN_IN1, HIGH);
    digitalWrite(PIN_IN2, LOW);
    analogWrite(PIN_PWM, 0);

    attachInterrupt(digitalPinToInterrupt(PIN_SENSOR), contar_pulso, RISING);

    Serial.begin(SERIAL_BAUD);

    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0); lcd.print("Control Caudal");
    lcd.setCursor(0, 1); lcd.print("v4.1 Iniciando");
    delay(1500);
    lcd.clear();

    unsigned long t0 = millis();
    diag_pump_timer   = t0;
    diag_screen_timer = t0;
    diag_draw_timer   = t0;
    diag_pulsos_timer = t0;
    serial_anterior   = t0;
}

// ================================================================
void loop() {
    verificar_boton();

    switch (estado) {
        case FASE_DIAGNOSTICO: loop_diagnostico(); break;
        case FASE_BTN_OK:      loop_btn_ok();      break;
        case FASE_CONFIRMAR:   loop_confirmar();   break;
        case FASE_ESPERA:      loop_espera();      break;
        case FASE_CONTROL:     loop_control();     break;
    }

    loop_serial();
}
