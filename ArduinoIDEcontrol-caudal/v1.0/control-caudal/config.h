#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// Configuración del Sistema de Control de Caudal
// Aquí se definen todos los pines, constantes y parámetros
// del controlador. Ajusta estos valores según tu hardware.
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
#define TS                0.1

#define PWM_MIN           0
#define PWM_MAX           255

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
