#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// Configuracion del Sistema de Control de Caudal  -  v2.0
// ============================================================
// Cambios respecto a v1.0:
//   . TS: 0.1 s -> 0.5 s  (mas pulsos por ventana, medicion estable)
//   . PWM_ARRANQUE: nuevo  (compensa zona muerta de la bomba)
//   . ALPHA_FILTRO: nuevo  (filtro paso bajo exponencial en caudal)
// ============================================================

// ---------- PINES DE CONEXION ----------
// Pin 2:  Senal del sensor GFS401 (cable amarillo)
//         El Arduino cuenta cada pulso mediante interrupcion
#define PIN_SENSOR       2

// Pin 9:  Salida PWM para controlar la velocidad de la bomba
//         0 = bomba detenida  |  255 = bomba a maxima velocidad
#define PIN_PWM          9

// Pines 7 y 8: Direccion de giro del L298N
// IN1=HIGH, IN2=LOW -> bomba hacia adelante (direccion fija)
#define PIN_IN1          7
#define PIN_IN2          8

// Pin A0: Potenciometro de SetPoint
// 0V -> 0 L/min  |  5V -> SP_MAX L/min
#define PIN_POT          A0

// ---------- SENSOR GFS401 ----------
// 5880 pulsos por litro (dato del fabricante)
#define PULSOS_POR_LITRO  5880.0

// ---------- CONTROLADOR PI ----------
// KP y KI son valores iniciales de Ziegler-Nichols.
// Sintonizar experimentalmente tras la prueba de escalon.
#define KP                2.0
#define KI                0.5

// TS = 0.5 s (aumentado desde 0.1 s en v1.0)
// A 1 L/min se cuentan ~49 pulsos en 0.5 s (vs ~10 pulsos en 0.1 s).
// Mas pulsos por ventana -> lectura de caudal mas estable -> PI mas suave.
#define TS                0.5

#define PWM_MIN           0
#define PWM_MAX           255

// ---------- ZONA MUERTA DE LA BOMBA ----------
// Por debajo de PWM_ARRANQUE el motor no vence la friccion estatica.
// Sin esta compensacion el integrador acumula hasta que la bomba
// arranca de golpe, produciendo las fluctuaciones bruscas observadas.
//
// Como medir PWM_ARRANQUE:
//   1. Subir el PWM manualmente de 5 en 5 desde 0.
//   2. El primer valor donde la bomba empieza a girar = PWM_ARRANQUE.
//   Valor inicial conservador: 60. Rango tipico: 50-100.
#define PWM_ARRANQUE      60

// ---------- FILTRO PASO BAJO (medicion de caudal) ----------
// Filtro exponencial: caudal = a x raw + (1-a) x caudal_anterior
//   a = 1.0 -> sin filtro (igual que v1.0)
//   a = 0.3 -> suavizado moderado (valor inicial recomendado)
// Si la respuesta al escalon se siente lenta, subir a a 0.5.
#define ALPHA_FILTRO      0.3

// ---------- LCD 16x2 (con modulo I2C) ----------
#define LCD_DIR           0x27
#define LCD_COLS          16
#define LCD_FILAS         2

// ---------- POTENCIOMETRO (SetPoint) ----------
#define SP_MAX            6.0

// ---------- PUERTO SERIE ----------
#define SERIAL_BAUD       9600
#define SERIAL_INTERVAL   1000

#endif
