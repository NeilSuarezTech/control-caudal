#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// Configuración del Sistema de Control de Caudal  —  v2.0
// ============================================================

// ---------- PINES DE CONEXIÓN ----------
#define PIN_SENSOR       2
#define PIN_PWM          9
#define PIN_IN1          7
#define PIN_IN2          8
#define PIN_POT          A0

// ---------- SENSOR GFS401 ----------
#define PULSOS_POR_LITRO  5880.0

// ---------- CONTROLADOR PI ----------
#define KP                2.0
#define KI                0.5

// TS aumentado de 0.1 s a 0.5 s para acumular más pulsos por ventana
#define TS                0.5

#define PWM_MIN           0
#define PWM_MAX           255

// ---------- ZONA MUERTA DE LA BOMBA ----------
// Medir empíricamente: subir PWM desde 0 hasta que la bomba arranque
#define PWM_ARRANQUE      60

// ---------- FILTRO PASO BAJO ----------
// caudal = α × raw + (1−α) × anterior  |  subir a 0.5 si respuesta lenta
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
