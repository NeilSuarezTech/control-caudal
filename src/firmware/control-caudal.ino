#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>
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
    FASE_CONTROL,
    FASE_CAL            // Calibracion volumetrica (entra manteniendo el boton 2 s en DIAGNOSTICO)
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

// ---- Factor K del sensor (cargado de EEPROM en setup) ----------
float factor_k   = PULSOS_POR_LITRO_DEF;   // usado en calcular_caudal()
int   calibrado  = CALIB_NO_CALIB;         // CALIB:0 / CALIB:1 en serial

// ---- Navegacion de pantallas ------------------------------------
// 0: Principal (SP/PV) | 1: Litros | 2: Estado (E/PWM) | 3: Ganancias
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

// ---- Variables de FASE_CAL (calibracion volumetrica) ------------
enum { CAL_VERTIENDO, CAL_VOLUMEN, CAL_DONE };
unsigned long cal_t0         = 0;
unsigned long cal_done_timer = 0;
unsigned long cal_pulsos     = 0;
float         cal_volumen    = 0.0f;
int           cal_estado     = CAL_VERTIENDO;

// ---- ISR: cuenta pulsos del sensor GFS401 -----------------------
void contar_pulso() { pulsos++; }

// ---- Entradas analogicas ----------------------------------------
float leer_setpoint() { return (analogRead(PIN_POT)    / 1023.0f) * SP_MAX; }
float leer_kp()       { return KP_MIN + (analogRead(PIN_POT_KP) / 1023.0f) * (KP_MAX - KP_MIN); }
float leer_ki()       { return KI_MIN + (analogRead(PIN_POT_KI) / 1023.0f) * (KI_MAX - KI_MIN); }
float leer_kd()       { return KD_MIN + (analogRead(PIN_POT_KD) / 1023.0f) * (KD_MAX - KD_MIN); }
// En FASE_CAL, A0 se reinterpreta como VOLUMEN (0..1023 -> 0..CAL_VOL_MAX L)
float leer_volumen_cal() { return (analogRead(PIN_POT) / 1023.0f) * CAL_VOL_MAX; }

float calcular_caudal() {
    noInterrupts();
    unsigned long p = pulsos; pulsos = 0;
    interrupts();
    return (p * 60.0f) / (factor_k * TS);
}

// ================================================================
// CARGA / GUARDA DEL FACTOR K EN EEPROM
// ================================================================
void cargar_k_eeprom() {
    float k_leido;
    EEPROM.get(CAL_EEPROM_ADDR, k_leido);
    // Validar: fuera de rango plausible o bytes virgenes (0xFF...) = no calibrado
    bool virgen = (k_leido != k_leido); // NaN si EEPROM estaba sin escribir
    if (virgen || k_leido < CAL_K_MIN || k_leido > CAL_K_MAX) {
        factor_k  = PULSOS_POR_LITRO_DEF;
        calibrado = CALIB_NO_CALIB;
    } else {
        factor_k  = k_leido;
        calibrado = CALIB_CALIBRADO;
    }
}

void guardar_k_eeprom(float k) {
    factor_k  = k;
    calibrado = CALIB_CALIBRADO;
    EEPROM.put(CAL_EEPROM_ADDR, k);
}

// ================================================================
// PULSADOR
// Fases no-CONTROL/CAL: accion en flanco de bajada.
// FASE_CONTROL:     una pulsacion corta (flanco de subida) alterna pantallas.
// FASE_DIAGNOSTICO: mantener CAL_HOLD_MS -> entra a FASE_CAL.
// FASE_CAL:         una pulsacion corta confirma la calibracion y vuelve.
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

            case FASE_CAL:
                // Se procesa en flanco de subida (confirmar)
                break;
        }
    }

    // Flanco de subida: FASE_CONTROL o FASE_CAL
    if (est == HIGH && boton_prev == LOW && boton_held) {
        boton_held = false;

        if (estado == FASE_CONTROL) {
            // Pulsacion corta: alterna entre las 4 pantallas. Ambas
            // corren el control en vivo -- no limpia pulsos ni resetea.
            lcd_pantalla = (lcd_pantalla + 1) % 4;
            lcd.clear();
        }
        else if (estado == FASE_CAL) {
            // Pulsacion corta: confirmar volumen y calcular K = pulsos/volumen
            if (cal_pulsos > 0 && cal_volumen > 0.0001f) {
                float k = (float)cal_pulsos / cal_volumen;
                guardar_k_eeprom(k);
            }
            cal_estado = CAL_DONE;
            cal_done_timer = ahora;
            lcd.clear();
        }
    }

    // Mantener el boton en DIAGNOSTICO -> FASE_CAL (pulsacion larga)
    if (estado == FASE_DIAGNOSTICO && boton_held && est == LOW &&
        (ahora - boton_press_t) >= CAL_HOLD_MS) {
        boton_held = false;   // consume el gesto
        analogWrite(PIN_PWM, 0);
        cal_pulsos     = 0;
        cal_volumen    = 0.0f;
        cal_t0         = ahora;
        cal_estado     = CAL_VERTIENDO;
        estado         = FASE_CAL;
        lcd.clear();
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
// FASE_CAL  -  Calibracion volumetrica por hardware
//  ESTADO_VERTIENDO: bomba a CAL_PWM por CAL_TIEMPO s, cuenta pulsos.
//  ESTADO_VOLUMEN:   bomba apagada; usuario marca volumen en A0; corto confirma.
//  ESTADO_DONE:      muestra K guardado; a los 2 s vuelve a DIAGNOSTICO.
// ================================================================
void loop_cal() {
    unsigned long ahora = millis();

    if (cal_estado == CAL_VERTIENDO) {
        analogWrite(PIN_PWM, CAL_PWM);
        lcd.setCursor(0, 0); lcd.print("CALIBRANDO...  ");
        int seg_left = CAL_TIEMPO - (int)((ahora - cal_t0) / 1000UL);
        lcd.setCursor(0, 1); lcd.print("espera "); lcd.print(seg_left); lcd.print(" s       ");
        if (ahora - cal_t0 >= CAL_TIEMPO * 1000UL) {
            analogWrite(PIN_PWM, 0);
            noInterrupts();
            cal_pulsos = pulsos;   // pulsos acumulados durante el vertido
            pulsos = 0;
            interrupts();
            cal_estado = CAL_VOLUMEN;
            lcd.clear();
        }
    }
    else if (cal_estado == CAL_VOLUMEN) {
        cal_volumen = leer_volumen_cal();
        lcd.setCursor(0, 0);
        lcd.print("Pulsos:"); lcd.print((int)cal_pulsos); lcd.print("   ");
        lcd.setCursor(0, 1);
        lcd.print("Vol:"); lcd.print(cal_volumen, 2); lcd.print(" L  ");
        lcd.setCursor(13, 1); lcd.print("[OK]");
        // La confirmacion (pulsacion corta) la maneja verificar_boton()
    }
    else if (cal_estado == CAL_DONE) {
        lcd.setCursor(0, 0);
        lcd.print("K:"); lcd.print(factor_k, 0); lcd.print(" OK        ");
        lcd.setCursor(0, 1);
        lcd.print("CALIB:"); lcd.print(calibrado); lcd.print(" (guardado) ");
        if (ahora - cal_done_timer >= 2000UL) {
            lcd.clear();
            estado = FASE_DIAGNOSTICO;
        }
    }
}

// ================================================================
// FASE_CONTROL
// Pantallas 0/1/2/3 corren el mismo control; la unica diferencia es
// el dibujo y que en pantalla 3 se leen/aplican KP/KI/KD en vivo.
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

        if (lcd_pantalla == 3) {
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
                // Principal LIMPIA: solo SP y PV con unidad
                lcd.setCursor(0, 0);
                lcd.print("SP:"); lcd.print(setpoint, 2); lcd.print(" "); lcd.print(UNIT);
                lcd.setCursor(0, 1);
                lcd.print("PV:"); lcd.print(caudal,   2); lcd.print(" "); lcd.print(UNIT);
                break;

            case 1:
                // Litros (DEDICADO)
                lcd.setCursor(0, 0);
                lcd.print("Litros totales");
                lcd.setCursor(0, 1);
                lcd.print("LT:"); lcd.print(litros_total, 2); lcd.print(" L      ");
                break;

            case 2:
                // Estado: error y PWM
                lcd.setCursor(0, 0);
                lcd.print("E:");  lcd.print(error, 2);
                lcd.setCursor(0, 1);
                lcd.print("PWM:"); lcd.print(pwm_out); lcd.print("       ");
                break;

            case 3:
                // Ganancias en vivo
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
        Serial.print(",LT:");   Serial.print(litros_total, 2);
        Serial.print(",UNIT:"); Serial.print(UNIT);
        Serial.print(",K:");    Serial.print(factor_k, 0);
        Serial.print(",CALIB:");Serial.print(calibrado);
        Serial.print(",BTN:");  Serial.print(digitalRead(PIN_BOTON));
        Serial.print(",PAN:");  Serial.println(lcd_pantalla);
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
    lcd.setCursor(0, 1); lcd.print("v4.2 Iniciando");
    delay(1500);
    lcd.clear();

    cargar_k_eeprom();   // usa K calibrado si existe, sino el default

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
        case FASE_CAL:         loop_cal();         break;
    }

    loop_serial();
}
