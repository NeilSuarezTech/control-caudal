// ============================================================
// calibrar_pwm.ino  -  Calibracion de zona muerta de la bomba
// Control Caudal - Universidad Santiago Marino
// Neil Suarez / Jose Salas
// ============================================================
// Gira el potenciometro A0 despacio desde 0 hasta que la bomba
// comience a moverse. El valor de PWM que aparece en ese momento
// es el PWM_ARRANQUE que debes poner en config.h
//
// LCD linea 1: PWM actual y voltaje del pot
// LCD linea 2: pulsos detectados por el sensor GFS401
// Serial 9600: mismo reporte cada 500 ms
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define PIN_SENSOR  2
#define PIN_PWM     9
#define PIN_IN1     7
#define PIN_IN2     8
#define PIN_POT     A0

LiquidCrystal_I2C lcd(0x27, 16, 2);

volatile unsigned long pulsos = 0;
void contar_pulso() { pulsos++; }

unsigned long serial_timer = 0;
unsigned long lcd_timer    = 0;

void setup() {
    pinMode(PIN_SENSOR, INPUT_PULLUP);
    pinMode(PIN_PWM,    OUTPUT);
    pinMode(PIN_IN1,    OUTPUT);
    pinMode(PIN_IN2,    OUTPUT);

    digitalWrite(PIN_IN1, HIGH);
    digitalWrite(PIN_IN2, LOW);
    analogWrite(PIN_PWM, 0);

    attachInterrupt(digitalPinToInterrupt(PIN_SENSOR), contar_pulso, RISING);

    Serial.begin(9600);

    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0); lcd.print("Calibrar PWM    ");
    lcd.setCursor(0, 1); lcd.print("Gira pot A0...  ");
    delay(2000);
    lcd.clear();
}

void loop() {
    unsigned long ahora = millis();

    int   adc  = analogRead(PIN_POT);
    int   pwm  = map(adc, 0, 1023, 0, 255);
    float volt = (adc / 1023.0f) * 5.0f;

    analogWrite(PIN_PWM, pwm);

    noInterrupts();
    unsigned long p = pulsos;
    interrupts();

    if (ahora - lcd_timer >= 200) {
        lcd_timer = ahora;

        lcd.setCursor(0, 0);
        lcd.print("PWM:");
        lcd.print(pwm);
        lcd.print("/255 ");
        lcd.print(volt, 1);
        lcd.print("V   ");

        lcd.setCursor(0, 1);
        lcd.print("Pulsos:");
        lcd.print(p);
        lcd.print("       ");
    }

    if (ahora - serial_timer >= 500) {
        serial_timer = ahora;
        Serial.print("ADC:"); Serial.print(adc);
        Serial.print(" PWM:"); Serial.print(pwm);
        Serial.print(" V:"); Serial.print(volt, 2);
        Serial.print(" Pulsos:"); Serial.println(p);
    }
}
