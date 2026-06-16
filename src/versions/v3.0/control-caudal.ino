#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "PIController.h"

LiquidCrystal_I2C lcd(LCD_DIR, LCD_COLS, LCD_FILAS);
PIController pi(KP, KI, TS, 0.0, SP_MAX);

// -- Variables del sensor y lazo de control --------------------------------
volatile unsigned long pulsos   = 0;
unsigned long tiempo_anterior   = 0;
unsigned long serial_anterior   = 0;
unsigned long lcd_cycle_start   = 0;

float caudal_raw        = 0.0;
float caudal            = 0.0;
float setpoint          = 0.0;
float setpoint_anterior = -1.0;
float error             = 0.0;
int   pwm_out           = 0;

// -- Variables del modo de ajuste ------------------------------------------
bool  modo_ajuste       = false;   // false = MODO_NORMAL, true = MODO_AJUSTE
bool  boton_prev        = HIGH;    // estado anterior del pulsador
unsigned long boton_t   = 0;       // timestamp ultimo flanco (antirrebote)
float kp_nuevo          = KP;      // ganancia KP leida del pot A1
float ki_nuevo          = KI;      // ganancia KI leida del pot A2

// -- ISR: cuenta cada pulso del sensor -------------------------------------
void contar_pulso() { pulsos++; }

// -- Lectura de entradas analogicas ----------------------------------------
float leer_setpoint() {
    return (analogRead(PIN_POT) / 1023.0f) * SP_MAX;
}

float leer_kp() {
    return KP_MIN + (analogRead(PIN_POT_KP) / 1023.0f) * (KP_MAX - KP_MIN);
}

float leer_ki() {
    return KI_MIN + (analogRead(PIN_POT_KI) / 1023.0f) * (KI_MAX - KI_MIN);
}

// -- Caudal en L/min desde pulsos acumulados en TS segundos ---------------
float calcular_caudal() {
    noInterrupts();
    unsigned long p = pulsos;
    pulsos = 0;
    interrupts();
    return (p * 60.0f) / (PULSOS_POR_LITRO * TS);
}

// -- Pulsador con antirrebote por flanco descendente ----------------------
// Detecta HIGH->LOW; ignora flancos mas cortos que DEBOUNCE_MS.
// Entrada:  presionado = LOW  (INPUT_PULLUP)
// Al entrar a MODO_AJUSTE: el PI queda suspendido, PWM congelado.
// Al salir:  aplica nuevas ganancias, reinicia integral, resetea ciclo LCD.
void verificar_boton() {
    bool estado = digitalRead(PIN_BOTON);

    if (estado == LOW && boton_prev == HIGH
        && (millis() - boton_t) > DEBOUNCE_MS) {

        boton_t = millis();

        if (!modo_ajuste) {
            modo_ajuste = true;
            lcd.clear();
        } else {
            pi.setGains(kp_nuevo, ki_nuevo);
            pi.reset();
            setpoint_anterior = -1.0;
            lcd_cycle_start   = millis();   // pantalla principal al salir
            modo_ajuste = false;
            lcd.clear();
        }
    }
    boton_prev = estado;
}

// -------------------------------------------------------------------------
void setup() {
    pinMode(PIN_SENSOR, INPUT_PULLUP);
    pinMode(PIN_PWM,    OUTPUT);
    pinMode(PIN_IN1,    OUTPUT);
    pinMode(PIN_IN2,    OUTPUT);
    pinMode(PIN_BOTON,  INPUT_PULLUP);

    digitalWrite(PIN_IN1, HIGH);
    digitalWrite(PIN_IN2, LOW);

    Serial.begin(SERIAL_BAUD);

    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0); lcd.print("Control Caudal");
    lcd.setCursor(0, 1); lcd.print("v3.0 Iniciando");
    delay(1500);
    lcd.clear();

    attachInterrupt(digitalPinToInterrupt(PIN_SENSOR), contar_pulso, RISING);

    tiempo_anterior = millis();
    serial_anterior = millis();
    lcd_cycle_start = millis();
}

// -------------------------------------------------------------------------
void loop() {
    unsigned long ahora = millis();
    unsigned long dt    = ahora - tiempo_anterior;

    setpoint = leer_setpoint();
    verificar_boton();              // verificar pulsador en cada iteracion

    if (dt >= (unsigned long)(TS * 1000)) {

        // ── MODO AJUSTE ────────────────────────────────────────────────
        if (modo_ajuste) {
            kp_nuevo = leer_kp();
            ki_nuevo = leer_ki();

            // Pantalla SET: muestra KP y KI en tiempo real
            lcd.setCursor(0, 0);
            lcd.print("[SET] KP:");
            lcd.print(kp_nuevo, 2);
            lcd.print("  ");

            lcd.setCursor(0, 1);
            lcd.print("      KI:");
            lcd.print(ki_nuevo, 2);
            lcd.print("  ");

        // ── MODO NORMAL ────────────────────────────────────────────────
        } else {
            // 1. Leer y filtrar caudal
            caudal_raw = calcular_caudal();
            caudal = ALPHA_FILTRO * caudal_raw + (1.0f - ALPHA_FILTRO) * caudal;

            // 2. Reset integrador si el SP cambio bruscamente
            if (fabs(setpoint - setpoint_anterior) > 0.05f) {
                pi.reset();
                setpoint_anterior = setpoint;
            }

            // 3. Calculo PI
            error        = setpoint - caudal;
            float pi_out = pi.compute(setpoint, caudal);

            // 4. Escalado PWM con compensacion de zona muerta
            if (pi_out <= 0.0f) {
                pwm_out = 0;
            } else {
                pwm_out = PWM_ARRANQUE
                          + (int)((pi_out / SP_MAX) * (float)(PWM_MAX - PWM_ARRANQUE));
            }
            analogWrite(PIN_PWM, pwm_out);

            // 5. Ciclo LCD configurable desde config.h
            //    Normal: 20 s | Pot: 2 s | PWM: 2 s = 24 s total
            unsigned long ciclo_ms = ahora - lcd_cycle_start;

            if (ciclo_ms < LCD_T_NORMAL) {
                // Pantalla 1: SP, PV filtrado, Error, PWM
                lcd.setCursor(0, 0);
                lcd.print("SP:"); lcd.print(setpoint, 1);
                lcd.print(" PV:"); lcd.print(caudal, 1);
                lcd.print("      ");

                lcd.setCursor(0, 1);
                lcd.print("E:"); lcd.print(error, 1);
                lcd.print(" PWM:"); lcd.print(pwm_out);
                lcd.print("   ");
            }
            else if (ciclo_ms < LCD_T_NORMAL + LCD_T_POT) {
                // Pantalla 2: ADC, voltaje del pot SP
                int   adc  = analogRead(PIN_POT);
                float volt = (adc / 1023.0f) * 5.0f;

                lcd.setCursor(0, 0);
                lcd.print("ADC:"); lcd.print(adc);
                lcd.print(" "); lcd.print(volt, 1); lcd.print("V   ");

                lcd.setCursor(0, 1);
                lcd.print("SP:"); lcd.print(setpoint, 1);
                lcd.print(" L/min   ");
            }
            else {
                // Pantalla 3: PWM absoluto y porcentaje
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

    // -- Reporte serial (independiente del lazo) ---------------------------
    // Incluye KP y KI activos para registrar ganancias en cada prueba
    if (ahora - serial_anterior >= SERIAL_INTERVAL) {
        Serial.print("SP:");   Serial.print(setpoint,  2);
        Serial.print(",PV:");  Serial.print(caudal,     2);
        Serial.print(",PVR:"); Serial.print(caudal_raw, 2);
        Serial.print(",E:");   Serial.print(error,      2);
        Serial.print(",PWM:"); Serial.print(pwm_out);
        Serial.print(",KP:");  Serial.print(kp_nuevo,   2);
        Serial.print(",KI:");  Serial.println(ki_nuevo,  2);
        serial_anterior = ahora;
    }
}
