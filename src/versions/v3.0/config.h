#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// Configuracion del Sistema de Control de Caudal  -  v3.0
// ============================================================
// Cambios respecto a v2.0:
//   . PIN_BOTON, PIN_POT_KP, PIN_POT_KI: sintonizacion en campo
//   . KP_MIN/MAX, KI_MIN/MAX: rangos de ajuste
//   . DEBOUNCE_MS: antirrebote del pulsador
//   . LCD_T_NORMAL: pantalla principal aumentada a 20 s
// ============================================================

// ---------- PINES DE CONEXION ----------
#define PIN_SENSOR       2    // GFS401 (interrupcion RISING)
#define PIN_PWM          9    // L298N ENA (PWM velocidad bomba)
#define PIN_IN1          7    // L298N IN1 (direccion fija HIGH)
#define PIN_IN2          8    // L298N IN2 (direccion fija LOW)
#define PIN_POT          A0   // Potenciometro SetPoint

// Nuevos en v3.0
#define PIN_BOTON        3    // Pulsador modo ajuste (INPUT_PULLUP)
#define PIN_POT_KP       A1   // Potenciometro ganancia proporcional
#define PIN_POT_KI       A2   // Potenciometro ganancia integral

// ---------- SENSOR GFS401 ----------
#define PULSOS_POR_LITRO  5880.0

// ---------- CONTROLADOR PI ----------
#define KP                2.0   // Valor inicial (ajustable en campo)
#define KI                0.5   // Valor inicial (ajustable en campo)
#define TS                0.5   // Periodo de muestreo (s)

#define PWM_MIN           0
#define PWM_MAX           255

// ---------- ZONA MUERTA DE LA BOMBA ----------
// Medir empiricamente: subir PWM de 5 en 5 hasta que la bomba arranque
#define PWM_ARRANQUE      60

// ---------- FILTRO PASO BAJO ----------
// caudal = a x raw + (1-a) x anterior  |  subir a 0.5 si respuesta lenta
#define ALPHA_FILTRO      0.3

// ---------- RANGOS DE AJUSTE DE GANANCIAS (v3.0) ----------
// El potenciometro KP (A1) mapea su rango 0-5V a KP_MIN - KP_MAX
// El potenciometro KI (A2) mapea su rango 0-5V a KI_MIN - KI_MAX
#define KP_MIN            0.1f
#define KP_MAX            10.0f
#define KI_MIN            0.0f
#define KI_MAX            5.0f

// ---------- PULSADOR (antirrebote) ----------
// Ignorar flancos mas cortos que DEBOUNCE_MS milisegundos
#define DEBOUNCE_MS       50

// ---------- LCD 16x2 ----------
#define LCD_DIR           0x27
#define LCD_COLS          16
#define LCD_FILAS         2

// Duracion de cada pantalla en el ciclo del LCD (milisegundos)
// Ciclo total = LCD_T_NORMAL + LCD_T_POT + LCD_T_PWM = 24000 ms
#define LCD_T_NORMAL      20000UL   // Pantalla principal (SP, PV, E, PWM)
#define LCD_T_POT          2000UL   // Pantalla potenciometro (ADC, V, SP)
#define LCD_T_PWM          2000UL   // Pantalla potencia (PWM %, 0-255)

// ---------- POTENCIOMETRO (SetPoint) ----------
#define SP_MAX            6.0

// ---------- PUERTO SERIE ----------
#define SERIAL_BAUD       9600
#define SERIAL_INTERVAL   1000

#endif
