// ============================================================
// test_sensor.ino  -  Test del sensor GFS401 con bomba activada
// Control Caudal - Universidad Santiago Marino
// Neil Suarez / Jose Salas
// ============================================================
// Enciende la bomba (ciclo 5s ON / 5s OFF, PWM fijo) para generar
// flujo real y verificar que el sensor GFS401 (pin 2) responde,
// sin depender de poder girar el rotor a mano.
//
// LCD linea 1: pulsos contados en la ultima ventana de 1000 ms
//              (se resetea a 0 cada 1000 ms) y estado de la bomba
// LCD linea 2: caudal instantaneo en L/s (litros por segundo) y
//              el PWM aplicado en este momento (0 si la bomba
//              esta en su fase OFF del ciclo)
// Serial 9600: mismo reporte cada 1000 ms, con detalle adicional
//              (total acumulado, L/min con ambos factores de
//              calibracion, estado crudo del pin)
//
// COMO INTERPRETAR EL RESULTADO:
//  - Bomba ON y "Pulsos" se queda en 0 todo el tiempo -> el sensor
//    no esta respondiendo. Revisar cableado (ver checklist abajo),
//    sentido de instalacion (flecha del cuerpo vs. flujo real), o
//    que realmente este pasando agua por el tramo del sensor.
//  - Bomba ON y "Pulsos" sube pero da un numero irreal (por ejemplo
//    miles por segundo de forma constante) -> sospechar ruido/EMI
//    del L298N acoplado a la señal del sensor, no falta de lectura.
//  - Bomba OFF y "Pulsos" en 0 -> comportamiento esperado. Si en
//    OFF sigue contando pulsos, hay ruido electrico induciendo
//    falsos pulsos (ver Sesion 009 en sesiones/sesiones.md).
//
// CHECKLIST DE CABLEADO (GFS401 / YF-S401):
//   Rojo    -> 5V del Arduino
//   Negro   -> GND del Arduino (compartido con el resto del circuito)
//   Amarillo-> Pin 2 (interrupcion)
//   - Confirmar continuidad de los 3 cables con multimetro si hay dudas.
//   - Confirmar que la flecha del cuerpo del sensor coincide con el
//     sentido real del flujo de agua.
//   - Confirmar orientacion vertical (inclinacion maxima ~5 grados).
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define PIN_SENSOR         2
#define PIN_PWM            9
#define PIN_IN1            7
#define PIN_IN2            8

#define PULSOS_POR_LITRO_DATASHEET  5880.0f
#define PULSOS_POR_LITRO_CALIBRADO  41689.0f   // ver src/versions/v3.3/VERSION.md

#define BOMBA_PWM_TEST     150UL   // PWM fijo mientras la bomba esta en ON (0-255)
#define BOMBA_CICLO_MS     5000UL  // duracion de cada fase ON / OFF

LiquidCrystal_I2C lcd(0x27, 16, 2);

volatile unsigned long pulsos_totales = 0;
void contar_pulso() { pulsos_totales++; }

unsigned long ventana_timer   = 0;
unsigned long pulsos_anterior = 0;

unsigned long bomba_timer = 0;
bool          bomba_on    = false;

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
    lcd.setCursor(0, 0); lcd.print("Test sensor     ");
    lcd.setCursor(0, 1); lcd.print("+bomba (pin 2)  ");
    delay(2000);
    lcd.clear();

    unsigned long t0 = millis();
    ventana_timer = t0;
    bomba_timer   = t0;
}

void loop() {
    unsigned long ahora = millis();

    // ---- Ciclo de la bomba: 5s ON / 5s OFF ----
    if (ahora - bomba_timer >= BOMBA_CICLO_MS) {
        bomba_on    = !bomba_on;
        bomba_timer = ahora;
        analogWrite(PIN_PWM, bomba_on ? BOMBA_PWM_TEST : 0);
    }
    int pwm_actual = bomba_on ? BOMBA_PWM_TEST : 0;

    // ---- Ventana de conteo: se resetea cada 1000 ms ----
    if (ahora - ventana_timer >= 1000) {
        ventana_timer = ahora;

        noInterrupts();
        unsigned long p = pulsos_totales;
        interrupts();

        unsigned long pulsos_ventana = p - pulsos_anterior;
        pulsos_anterior = p;

        float lseg_calibrado  = pulsos_ventana / PULSOS_POR_LITRO_CALIBRADO;          // L/s
        float lmin_datasheet  = (pulsos_ventana * 60.0f) / PULSOS_POR_LITRO_DATASHEET;
        float lmin_calibrado  = (pulsos_ventana * 60.0f) / PULSOS_POR_LITRO_CALIBRADO;
        bool  nivel_actual    = digitalRead(PIN_SENSOR);

        lcd.setCursor(0, 0);
        lcd.print("Puls:"); lcd.print(pulsos_ventana);
        lcd.print(" B:"); lcd.print(bomba_on ? "ON " : "OFF");

        lcd.setCursor(0, 1);
        lcd.print("L/s:"); lcd.print(lseg_calibrado, 3);
        lcd.print(" P:"); lcd.print(pwm_actual); lcd.print(" ");

        Serial.print("Bomba:");        Serial.print(bomba_on ? "ON " : "OFF");
        Serial.print(" PWM:");         Serial.print(pwm_actual);
        Serial.print(" | Pin:");       Serial.print(nivel_actual ? "HIGH" : "LOW");
        Serial.print(" | Pulsos(1s):"); Serial.print(pulsos_ventana);
        Serial.print(" | Total:");     Serial.print(p);
        Serial.print(" | L/s(calibrado):");          Serial.print(lseg_calibrado, 4);
        Serial.print(" | L/min(5880 datasheet):");    Serial.print(lmin_datasheet, 3);
        Serial.print(" | L/min(41689 calibrado):");   Serial.println(lmin_calibrado, 3);
    }
}
