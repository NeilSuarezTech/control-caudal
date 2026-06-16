#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// Configuración del Sistema de Control de Caudal  —  v2.0
// ============================================================
// Cambios respecto a v1.0:
//   · TS: 0.1 s → 0.5 s  (más pulsos por ventana, medición estable)
//   · PWM_ARRANQUE: nuevo (compensa zona muerta de la bomba)
//   · ALPHA_FILTRO: nuevo (filtro paso bajo exponencial en caudal)
// ============================================================

// ---------- PINES DE CONEXIÓN ----------
// Pin 2:  Señal del sensor GFS401 (cable amarillo)
//         El Arduino cuenta cada pulso mediante interrupción
#define PIN_SENSOR       2

// Pin 9:  Salida PWM para controlar la velocidad de la bomba
//         0 = bomba detenida  |  255 = bomba a máxima velocidad
#define PIN_PWM          9

// Pines 7 y 8: Dirección de giro del L298N
// IN1=HIGH, IN2=LOW → bomba hacia adelante (dirección fija)
#define PIN_IN1          7
#define PIN_IN2          8

// Pin A0: Potenciómetro de SetPoint
// 0V → 0 L/min  |  5V → SP_MAX L/min
#define PIN_POT          A0

// ---------- SENSOR GFS401 ----------
// 5880 pulsos por litro (dato del fabricante)
#define PULSOS_POR_LITRO  5880.0

// ---------- CONTROLADOR PI ----------
// KP y KI son valores iniciales de Ziegler-Nichols.
// Sintonizar experimentalmente tras la prueba de escalón.
#define KP                2.0
#define KI                0.5

// TS = 0.5 s (aumentado desde 0.1 s en v1.0)
// Justificación: la dinámica del sistema (τ ≈ 2–5 s) tolera TS = 0.5 s.
// A 1 L/min se cuentan ~49 pulsos en 0.5 s (vs ~10 pulsos en 0.1 s).
// Más pulsos por ventana → lectura de caudal más estable → PI más suave.
#define TS                0.5

#define PWM_MIN           0
#define PWM_MAX           255

// ---------- ZONA MUERTA DE LA BOMBA ----------
// Las bombas DC tienen un umbral mínimo de arranque: por debajo de este
// PWM el motor no vence la fricción estática y permanece parado.
// Sin esta compensación, el integrador acumula hasta que la bomba
// arranca de golpe, produciendo las fluctuaciones bruscas observadas.
//
// Cómo medir PWM_ARRANQUE:
//   1. Conectar el Arduino y abrir el Monitor Serial.
//   2. Subir el PWM manualmente de 5 en 5 desde 0.
//   3. El primer valor donde la bomba empieza a girar = PWM_ARRANQUE.
//   Valor inicial conservador: 60. Rango típico: 50–100.
#define PWM_ARRANQUE      60

// ---------- FILTRO PASO BAJO (medición de caudal) ----------
// Filtro exponencial: caudal = α × raw + (1−α) × caudal_anterior
//   α = 1.0 → sin filtro (igual que v1.0)
//   α = 0.0 → congelado (sin respuesta)
//   α = 0.3 → suavizado moderado (valor inicial recomendado)
// Si la respuesta al escalón se siente lenta, subir α a 0.5.
#define ALPHA_FILTRO      0.3

// ---------- LCD 16x2 (con módulo I2C) ----------
#define LCD_DIR           0x27
#define LCD_COLS          16
#define LCD_FILAS         2

// ---------- POTENCIÓMETRO (SetPoint) ----------
#define SP_MAX            6.0

// ---------- PUERTO SERIE ----------
#define SERIAL_BAUD       9600
#define SERIAL_INTERVAL   1000

#endif
