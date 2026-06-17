// ============================================================
// diagnostico.ino  -  Test de hardware  v1.0
// Control Caudal - Universidad Santiago Marino
// Neil Suarez / Jose Salas
// ============================================================
// Verifica todas las entradas y salidas del circuito sin
// ejecutar el algoritmo PI. Cargar ANTES de la version 3.0
// para confirmar que el hardware responde correctamente.
//
// ENTRADAS verificadas:
//   A0  Potenciometro Setpoint
//   A1  Potenciometro KP
//   A2  Potenciometro KI
//   Pin3 Pulsador (INPUT_PULLUP)
//   Pin2 Sensor GFS401 (cuenta pulsos por ISR)
//
// SALIDAS verificadas:
//   Pin9 PWM bomba: ON 5 s (PWM=150) / OFF 5 s alternado
//   Pin7/8 L298N direccion fija (IN1=HIGH, IN2=LOW)
//
// LCD 16x2 (I2C 0x27) rota 3 pantallas cada 3 s:
//   [0] A0 y A1: valor ADC + voltaje
//   [1] A2 + estado del pulsador en tiempo real
//   [2] Estado bomba, cuenta regresiva, PWM aplicado
//
// Al presionar el pulsador: muestra "BOTON OK!!" 1 s.
// Serial 9600 baud: reporte de todos los valores cada 1 s.
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---- Pines (identicos al firmware v3.0) --------------------
#define PIN_SENSOR    2
#define PIN_PWM       9
#define PIN_IN1       7
#define PIN_IN2       8
#define PIN_POT_SP    A0
#define PIN_BOTON     3
#define PIN_POT_KP    A1
#define PIN_POT_KI    A2

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---- Ciclo de la bomba: 5 s ON / 5 s OFF ------------------
#define PUMP_CYCLE_MS  5000UL
#define PUMP_PWM_TEST  150          // PWM fijo para la prueba (0-255)

unsigned long pump_timer = 0;
bool pump_on = false;

// ---- Ciclo LCD: 3 pantallas x 3 s, repintar cada 300 ms ---
#define LCD_SCREEN_MS  3000UL
#define LCD_DRAW_MS     300UL

unsigned long lcd_screen_timer = 0;
unsigned long lcd_draw_timer   = 0;
int  lcd_screen      = 0;
int  lcd_screen_prev = -1;

// ---- Pulsador (antirrebote flanco descendente) -------------
#define DEBOUNCE_MS  50
bool boton_prev  = HIGH;
bool boton_flag  = false;
unsigned long boton_t = 0;

// ---- Reporte serial ----------------------------------------
#define SERIAL_MS  1000UL
unsigned long serial_timer = 0;

// ---- Sensor: solo cuenta pulsos para diagnostico -----------
volatile unsigned long pulsos = 0;
void contar_pulso() { pulsos++; }

// ------------------------------------------------------------
void verificar_boton() {
    bool estado = digitalRead(PIN_BOTON);
    if (estado == LOW && boton_prev == HIGH
        && (millis() - boton_t) > DEBOUNCE_MS) {
        boton_t    = millis();
        boton_flag = true;
    }
    boton_prev = estado;
}

// ============================================================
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

    Serial.begin(9600);

    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0); lcd.print("DIAGNOSTICO v1.0");
    lcd.setCursor(0, 1); lcd.print("Iniciando...    ");
    delay(2000);
    lcd.clear();

    unsigned long t0 = millis();
    pump_timer       = t0;
    lcd_screen_timer = t0;
    lcd_draw_timer   = t0;
    serial_timer     = t0;
}

// ============================================================
void loop() {
    unsigned long ahora = millis();
    verificar_boton();

    // ---- Leer todas las entradas ----
    int   adc_sp = analogRead(PIN_POT_SP);
    int   adc_kp = analogRead(PIN_POT_KP);
    int   adc_ki = analogRead(PIN_POT_KI);
    float v_sp   = (adc_sp / 1023.0f) * 5.0f;
    float v_kp   = (adc_kp / 1023.0f) * 5.0f;
    float v_ki   = (adc_ki / 1023.0f) * 5.0f;
    bool  btn    = (digitalRead(PIN_BOTON) == LOW);

    noInterrupts();
    unsigned long p = pulsos;
    interrupts();

    // ---- Ciclo bomba 5 s ON / 5 s OFF ----
    if (ahora - pump_timer >= PUMP_CYCLE_MS) {
        pump_on    = !pump_on;
        pump_timer = ahora;
        analogWrite(PIN_PWM, pump_on ? PUMP_PWM_TEST : 0);
    }
    unsigned long t_left = PUMP_CYCLE_MS - (ahora - pump_timer);

    // ---- Mensaje pulsador (bloquea 1 s para ser visible) ----
    if (boton_flag) {
        boton_flag = false;
        lcd.clear();
        lcd.setCursor(0, 0); lcd.print("  BOTON: OK!!   ");
        lcd.setCursor(0, 1); lcd.print("  PIN3 = LOW    ");
        delay(1000);
        lcd.clear();
        lcd_screen_prev  = -1;
        lcd_screen_timer = millis();
        lcd_draw_timer   = millis();
        return;
    }

    // ---- Rotar pantalla LCD cada 3 s ----
    if (ahora - lcd_screen_timer >= LCD_SCREEN_MS) {
        lcd_screen       = (lcd_screen + 1) % 3;
        lcd_screen_timer = ahora;
    }

    // ---- Dibujar LCD: al cambiar pantalla o cada 300 ms ----
    bool changed = (lcd_screen != lcd_screen_prev);
    if (changed || (ahora - lcd_draw_timer >= LCD_DRAW_MS)) {
        lcd_draw_timer = ahora;

        if (changed) {
            lcd.clear();
            lcd_screen_prev = lcd_screen;
        }

        switch (lcd_screen) {

            case 0:
                // Pot SP (A0) y Pot KP (A1): ADC + voltaje
                // Formato: "A0:XXXX V.VVV   " (16 chars max)
                lcd.setCursor(0, 0);
                lcd.print("A0:");
                lcd.print(adc_sp);
                lcd.print(" ");
                lcd.print(v_sp, 2);
                lcd.print("V      ");   // padding: cubre hasta col 15

                lcd.setCursor(0, 1);
                lcd.print("A1:");
                lcd.print(adc_kp);
                lcd.print(" ");
                lcd.print(v_kp, 2);
                lcd.print("V      ");
                break;

            case 1:
                // Pot KI (A2) + estado del pulsador en vivo
                lcd.setCursor(0, 0);
                lcd.print("A2:");
                lcd.print(adc_ki);
                lcd.print(" ");
                lcd.print(v_ki, 2);
                lcd.print("V      ");

                lcd.setCursor(0, 1);
                lcd.print("BTN:");
                // btn = true cuando PIN3 esta en LOW (presionado)
                lcd.print(btn ? "PRESIONADO  " : "libre       ");
                break;

            case 2:
                // Estado bomba: ON/OFF, cuenta regresiva, PWM
                lcd.setCursor(0, 0);
                lcd.print("BOMBA:");
                lcd.print(pump_on ? "ON " : "OFF");
                lcd.print(" t:");
                lcd.print((int)(t_left / 1000));
                lcd.print("s      ");

                lcd.setCursor(0, 1);
                lcd.print("PWM:");
                lcd.print(pump_on ? PUMP_PWM_TEST : 0);
                lcd.print("/255        ");
                break;
        }
    }

    // ---- Reporte serial cada 1 s ----
    if (ahora - serial_timer >= SERIAL_MS) {
        serial_timer = ahora;

        Serial.print("A0(SP):");  Serial.print(adc_sp);
        Serial.print("=");        Serial.print(v_sp, 2); Serial.print("V");
        Serial.print(" | A1(KP):"); Serial.print(adc_kp);
        Serial.print("=");        Serial.print(v_kp, 2); Serial.print("V");
        Serial.print(" | A2(KI):"); Serial.print(adc_ki);
        Serial.print("=");        Serial.print(v_ki, 2); Serial.print("V");
        Serial.print(" | BTN:");  Serial.print(btn ? "LOW(presionado)" : "HIGH(libre)");
        Serial.print(" | BOMBA:"); Serial.print(pump_on ? "ON" : "OFF");
        Serial.print(" PWM:");    Serial.print(pump_on ? PUMP_PWM_TEST : 0);
        Serial.print(" | PULSOS:"); Serial.println(p);
    }
}
