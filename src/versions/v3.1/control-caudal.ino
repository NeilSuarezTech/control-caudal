#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "PIController.h"

LiquidCrystal_I2C lcd(LCD_DIR, LCD_COLS, LCD_FILAS);
PIController pi(KP, KI, TS, 0.0, SP_MAX);

// ---- Maquina de estados del sistema -----------------------------
typedef enum {
    FASE_DIAGNOSTICO,   // 0: diagnostico de hardware al arranque
    FASE_BTN_OK,        // 1: confirmacion visual del pulsador (3 s)
    FASE_CONFIRMAR,     // 2: pregunta si iniciar control (timeout 30 s)
    FASE_ESPERA,        // 3: sistema detenido, bomba apagada
    FASE_CONTROL        // 4: lazo PI activo (comportamiento v3.0)
} EstadoSistema;

EstadoSistema estado      = FASE_DIAGNOSTICO;
bool          modo_ajuste = false;  // sub-estado dentro de FASE_CONTROL
bool          lcd_redraw  = true;   // true = redibujar pantalla estatica

// ---- Variables del lazo de control ------------------------------
volatile unsigned long pulsos    = 0;
unsigned long tiempo_anterior    = 0;
unsigned long lcd_cycle_start    = 0;

float caudal_raw        = 0.0;
float caudal            = 0.0;
float setpoint          = 0.0;
float setpoint_anterior = -1.0;
float error             = 0.0;
int   pwm_out           = 0;
float kp_nuevo          = KP;
float ki_nuevo          = KI;

// ---- Variables del diagnostico (FASE_DIAGNOSTICO) ---------------
bool          diag_pump_on      = false;
unsigned long diag_pump_timer   = 0;
int           diag_screen       = 0;
int           diag_screen_prev  = -1;
unsigned long diag_screen_timer = 0;
unsigned long diag_draw_timer   = 0;

// ---- Temporizadores de secuencia de arranque --------------------
unsigned long fase_timer      = 0;   // BTN_OK: mide los 3 s
unsigned long confirmar_timer = 0;   // CONFIRMAR: mide timeout 30 s

// ---- Pulsador ---------------------------------------------------
bool          boton_prev = HIGH;
unsigned long boton_t    = 0;

// ---- Serial -----------------------------------------------------
unsigned long serial_anterior = 0;

// ---- ISR: cuenta pulsos del sensor GFS401 -----------------------
void contar_pulso() { pulsos++; }

// ---- Entradas analogicas ----------------------------------------
float leer_setpoint() { return (analogRead(PIN_POT)    / 1023.0f) * SP_MAX; }
float leer_kp()       { return KP_MIN + (analogRead(PIN_POT_KP) / 1023.0f) * (KP_MAX - KP_MIN); }
float leer_ki()       { return KI_MIN + (analogRead(PIN_POT_KI) / 1023.0f) * (KI_MAX - KI_MIN); }

float calcular_caudal() {
    noInterrupts();
    unsigned long p = pulsos; pulsos = 0;
    interrupts();
    return (p * 60.0f) / (PULSOS_POR_LITRO * TS);
}

// ================================================================
// PULSADOR: logica diferente segun la fase activa
// ================================================================
void verificar_boton() {
    bool est = digitalRead(PIN_BOTON);
    if (est == LOW && boton_prev == HIGH
        && (millis() - boton_t) > DEBOUNCE_MS) {
        boton_t = millis();

        switch (estado) {

            case FASE_DIAGNOSTICO:
                noInterrupts(); pulsos = 0; interrupts();
                analogWrite(PIN_PWM, 0);    // detener bomba de prueba
                fase_timer = millis();
                estado     = FASE_BTN_OK;
                lcd.clear();
                lcd_redraw = true;
                break;

            case FASE_BTN_OK:
                // transicion automatica por timer, ignorar aqui
                break;

            case FASE_CONFIRMAR:
                noInterrupts(); pulsos = 0; interrupts();
                caudal            = 0.0;
                pi.reset();
                setpoint_anterior = -1.0;
                lcd_cycle_start   = millis();
                tiempo_anterior   = millis();
                modo_ajuste       = false;
                estado            = FASE_CONTROL;
                lcd.clear();
                break;

            case FASE_ESPERA:
                confirmar_timer = millis();
                estado          = FASE_CONFIRMAR;
                lcd.clear();
                lcd_redraw = true;
                break;

            case FASE_CONTROL:
                if (!modo_ajuste) {
                    noInterrupts(); pulsos = 0; interrupts();
                    modo_ajuste = true;
                    lcd.clear();
                } else {
                    pi.setGains(kp_nuevo, ki_nuevo);
                    pi.reset();
                    caudal            = 0.0;
                    setpoint_anterior = -1.0;
                    lcd_cycle_start   = millis();
                    modo_ajuste       = false;
                    lcd.clear();
                }
                break;
        }
    }
    boton_prev = est;
}

// ================================================================
// FASE_DIAGNOSTICO: muestra entradas y cicla la bomba
// ================================================================
void loop_diagnostico() {
    unsigned long ahora = millis();

    // Ciclo bomba de prueba
    if (ahora - diag_pump_timer >= DIAG_PUMP_CYCLE_MS) {
        diag_pump_on    = !diag_pump_on;
        diag_pump_timer = ahora;
        analogWrite(PIN_PWM, diag_pump_on ? DIAG_PUMP_PWM : 0);
    }
    unsigned long t_left = DIAG_PUMP_CYCLE_MS - (ahora - diag_pump_timer);

    int   adc_sp = analogRead(PIN_POT);
    int   adc_kp = analogRead(PIN_POT_KP);
    int   adc_ki = analogRead(PIN_POT_KI);
    float v_sp   = (adc_sp / 1023.0f) * 5.0f;
    float v_kp   = (adc_kp / 1023.0f) * 5.0f;
    float v_ki   = (adc_ki / 1023.0f) * 5.0f;
    bool  btn    = (digitalRead(PIN_BOTON) == LOW);

    if (ahora - diag_screen_timer >= DIAG_SCREEN_MS) {
        diag_screen       = (diag_screen + 1) % 3;
        diag_screen_timer = ahora;
    }

    bool changed = (diag_screen != diag_screen_prev);
    if (changed || (ahora - diag_draw_timer >= DIAG_DRAW_MS)) {
        diag_draw_timer = ahora;
        if (changed) {
            lcd.clear();
            diag_screen_prev = diag_screen;
        }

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
        }
    }
}

// ================================================================
// FASE_BTN_OK: muestra confirmacion 3 s y avanza solo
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
// FASE_CONFIRMAR: espera confirmacion; timeout 30 s -> ESPERA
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
// FASE_ESPERA: bomba apagada, espera que el usuario actue
// ================================================================
void loop_espera() {
    if (lcd_redraw) {
        lcd.setCursor(0, 0); lcd.print("En espera...    ");
        lcd.setCursor(0, 1); lcd.print("[Pulsar p/inic] ");
        lcd_redraw = false;
    }
}

// ================================================================
// FASE_CONTROL: lazo PI completo (igual a v3.0 + fixes)
// ================================================================
void loop_control() {
    unsigned long ahora = millis();
    unsigned long dt    = ahora - tiempo_anterior;

    setpoint = leer_setpoint();

    if (dt >= (unsigned long)(TS * 1000)) {

        if (modo_ajuste) {
            kp_nuevo = leer_kp();
            ki_nuevo = leer_ki();
            lcd.setCursor(0, 0);
            lcd.print("[SET] KP:"); lcd.print(kp_nuevo, 2); lcd.print("  ");
            lcd.setCursor(0, 1);
            lcd.print("      KI:"); lcd.print(ki_nuevo, 2); lcd.print("  ");

        } else {
            caudal_raw = calcular_caudal();
            caudal = ALPHA_FILTRO * caudal_raw + (1.0f - ALPHA_FILTRO) * caudal;

            if (fabs(setpoint - setpoint_anterior) > 0.05f) {
                pi.reset();
                setpoint_anterior = setpoint;
            }

            error        = setpoint - caudal;
            float pi_out = pi.compute(setpoint, caudal);

            if (pi_out <= 0.0f) {
                pwm_out = 0;
            } else {
                pwm_out = PWM_ARRANQUE
                          + (int)((pi_out / SP_MAX) * (float)(PWM_MAX - PWM_ARRANQUE));
            }
            analogWrite(PIN_PWM, pwm_out);

            unsigned long ciclo_ms = ahora - lcd_cycle_start;

            if (ciclo_ms < LCD_T_NORMAL) {
                lcd.setCursor(0, 0);
                lcd.print("SP:"); lcd.print(setpoint, 1);
                lcd.print(" PV:"); lcd.print(caudal, 1); lcd.print("      ");
                lcd.setCursor(0, 1);
                lcd.print("E:"); lcd.print(error, 1);
                lcd.print(" PWM:"); lcd.print(pwm_out); lcd.print("   ");
            }
            else if (ciclo_ms < LCD_T_NORMAL + LCD_T_POT) {
                int   adc  = analogRead(PIN_POT);
                float volt = (adc / 1023.0f) * 5.0f;
                lcd.setCursor(0, 0);
                lcd.print("ADC:"); lcd.print(adc);
                lcd.print(" "); lcd.print(volt, 1); lcd.print("V   ");
                lcd.setCursor(0, 1);
                lcd.print("SP:"); lcd.print(setpoint, 1); lcd.print(" L/min   ");
            }
            else {
                float pct = (pwm_out * 100.0f) / 255.0f;
                lcd.setCursor(0, 0);
                lcd.print("PWM: "); lcd.print(pwm_out); lcd.print("/255 ");
                lcd.setCursor(0, 1);
                lcd.print(pct, 1); lcd.print("%         ");
            }

            if (ciclo_ms >= LCD_T_NORMAL + LCD_T_POT + LCD_T_PWM)
                lcd_cycle_start = ahora;
        }

        tiempo_anterior = ahora;
    }
}

// ================================================================
// SERIAL: reporte activo en todas las fases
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
        Serial.print(",BTN:");  Serial.print(digitalRead(PIN_BOTON));
        Serial.print(",MOD:");  Serial.println(modo_ajuste ? 1 : 0);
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
    lcd.setCursor(0, 1); lcd.print("v3.1 Iniciando");
    delay(1500);
    lcd.clear();

    unsigned long t0 = millis();
    diag_pump_timer   = t0;
    diag_screen_timer = t0;
    diag_draw_timer   = t0;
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
