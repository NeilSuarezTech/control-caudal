#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "PIController.h"

LiquidCrystal_I2C lcd(LCD_DIR, LCD_COLS, LCD_FILAS);
PIController pi(KP, KI, TS, 0.0, SP_MAX);

volatile unsigned long pulsos = 0;
unsigned long tiempo_anterior  = 0;
unsigned long serial_anterior  = 0;
unsigned long lcd_cycle_start  = 0;

float caudal_raw       = 0.0;   // lectura directa del sensor (sin filtrar)
float caudal           = 0.0;   // caudal filtrado — entra al PI y al LCD
float setpoint         = 0.0;
float setpoint_anterior = -1.0;
float error            = 0.0;
int   pwm_out          = 0;

// ── Interrupción: cuenta cada pulso del sensor ─────────────────────────────
void contar_pulso() {
    pulsos++;
}

// ── Lectura del potenciómetro → SetPoint en L/min ─────────────────────────
float leer_setpoint() {
    int adc = analogRead(PIN_POT);
    return (adc / 1023.0) * SP_MAX;
}

// ── Convierte pulsos acumulados en TS segundos a L/min ────────────────────
float calcular_caudal() {
    noInterrupts();
    unsigned long p = pulsos;
    pulsos = 0;
    interrupts();
    return (p * 60.0) / (PULSOS_POR_LITRO * TS);
}

// ──────────────────────────────────────────────────────────────────────────
void setup() {
    pinMode(PIN_SENSOR, INPUT_PULLUP);
    pinMode(PIN_PWM,    OUTPUT);
    pinMode(PIN_IN1,    OUTPUT);
    pinMode(PIN_IN2,    OUTPUT);

    // Dirección de giro fija: la bomba solo trabaja en un sentido
    digitalWrite(PIN_IN1, HIGH);
    digitalWrite(PIN_IN2, LOW);

    Serial.begin(SERIAL_BAUD);

    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0); lcd.print("Control Caudal");
    lcd.setCursor(0, 1); lcd.print("v2.0 Iniciando");
    delay(1500);
    lcd.clear();

    attachInterrupt(digitalPinToInterrupt(PIN_SENSOR), contar_pulso, RISING);

    tiempo_anterior = millis();
    serial_anterior = millis();
    lcd_cycle_start = millis();
}

// ──────────────────────────────────────────────────────────────────────────
void loop() {
    unsigned long ahora = millis();
    unsigned long dt    = ahora - tiempo_anterior;

    setpoint = leer_setpoint();

    // ── Lazo de control (cada TS segundos) ────────────────────────────────
    if (dt >= (unsigned long)(TS * 1000)) {

        // 1. Leer sensor y aplicar filtro paso bajo exponencial
        caudal_raw = calcular_caudal();
        caudal = ALPHA_FILTRO * caudal_raw + (1.0 - ALPHA_FILTRO) * caudal;

        // 2. Reset del integrador si el SetPoint cambió bruscamente
        if (fabs(setpoint - setpoint_anterior) > 0.05) {
            pi.reset();
            setpoint_anterior = setpoint;
        }

        // 3. Cálculo PI (opera en L/min, límites 0 – SP_MAX)
        error         = setpoint - caudal;
        float pi_out  = pi.compute(setpoint, caudal);

        // 4. Escalado a PWM con compensación de zona muerta
        //    pi_out = 0        → bomba apagada (no zona muerta: corte limpio)
        //    pi_out > 0        → PWM parte desde PWM_ARRANQUE hasta PWM_MAX
        //    Así la bomba nunca opera en la región donde no responde
        if (pi_out <= 0.0) {
            pwm_out = 0;
        } else {
            pwm_out = PWM_ARRANQUE
                      + (int)((pi_out / SP_MAX) * (float)(PWM_MAX - PWM_ARRANQUE));
        }
        analogWrite(PIN_PWM, pwm_out);

        // 5. Actualización del LCD (ciclo de 3 mensajes cada 10 s)
        unsigned long ciclo_ms = ahora - lcd_cycle_start;

        if (ciclo_ms < 6000) {
            // Mensaje 1: SP, PV filtrado, Error, PWM
            lcd.setCursor(0, 0);
            lcd.print("SP:"); lcd.print(setpoint, 1);
            lcd.print(" PV:"); lcd.print(caudal, 1);
            lcd.print("      ");

            lcd.setCursor(0, 1);
            lcd.print("E:"); lcd.print(error, 1);
            lcd.print(" PWM:"); lcd.print(pwm_out);
            lcd.print("   ");
        }
        else if (ciclo_ms < 8000) {
            // Mensaje 2: ADC, voltaje del potenciómetro, SP
            int   adc  = analogRead(PIN_POT);
            float volt = (adc / 1023.0) * 5.0;

            lcd.setCursor(0, 0);
            lcd.print("ADC:"); lcd.print(adc);
            lcd.print(" "); lcd.print(volt, 1); lcd.print("V   ");

            lcd.setCursor(0, 1);
            lcd.print("SP:"); lcd.print(setpoint, 1);
            lcd.print(" L/min   ");
        }
        else {
            // Mensaje 3: PWM absoluto y porcentaje de potencia
            float pct = (pwm_out * 100.0) / 255.0;

            lcd.setCursor(0, 0);
            lcd.print("PWM: "); lcd.print(pwm_out); lcd.print("/255 ");

            lcd.setCursor(0, 1);
            lcd.print(pct, 1); lcd.print("%         ");
        }

        if (ciclo_ms >= 10000)
            lcd_cycle_start = ahora;

        tiempo_anterior = ahora;
    }

    // ── Reporte serial (cada SERIAL_INTERVAL ms, independiente del lazo) ──
    if (ahora - serial_anterior >= SERIAL_INTERVAL) {
        Serial.print("SP:");   Serial.print(setpoint,   2);
        Serial.print(",PV:");  Serial.print(caudal,      2);  // filtrado
        Serial.print(",PVR:"); Serial.print(caudal_raw,  2);  // raw (diagnóstico)
        Serial.print(",E:");   Serial.print(error,       2);
        Serial.print(",PWM:"); Serial.println(pwm_out);
        serial_anterior = ahora;
    }
}
