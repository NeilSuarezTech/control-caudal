#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// Configuracion del Sistema de Control de Caudal  -  v3.1
// ============================================================
// Cambios respecto a v3.0:
//   . DIAG_*: parametros de la fase de diagnostico al arranque
//   . BTN_OK_MS: duracion de pantalla "PULSADOR OK"
//   . CONFIRMAR_TIMEOUT_MS: tiempo en espera antes de FASE_ESPERA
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
#define KP_MIN            0.1f
#define KP_MAX            10.0f
#define KI_MIN            0.0f
#define KI_MAX            5.0f

// ---------- PULSADOR (antirrebote) ----------
#define DEBOUNCE_MS       50

// ---------- FASE DIAGNOSTICO (arranque) ----------
#define DIAG_PUMP_CYCLE_MS   5000UL  // bomba ON/OFF cada 5 s en diagnostico
#define DIAG_PUMP_PWM        150     // PWM fijo durante prueba de bomba
#define DIAG_SCREEN_MS       3000UL  // duracion de cada pantalla diagnostico
#define DIAG_DRAW_MS          300UL  // refresco LCD en diagnostico

// ---------- SECUENCIA DE ARRANQUE ----------
#define BTN_OK_MS          3000UL   // tiempo que se muestra "PULSADOR OK"
#define CONFIRMAR_TIMEOUT_MS 30000UL // timeout en pantalla confirmar -> espera

// ---------- LCD 16x2 ----------
#define LCD_DIR           0x27
#define LCD_COLS          16
#define LCD_FILAS         2

// Duracion de cada pantalla del ciclo LCD (milisegundos)
// Ciclo total = 20000 + 2000 + 2000 = 24000 ms
#define LCD_T_NORMAL      20000UL   // Pantalla principal (SP, PV, E, PWM)
#define LCD_T_POT          2000UL   // Pantalla potenciometro (ADC, V, SP)
#define LCD_T_PWM          2000UL   // Pantalla potencia (PWM %, 0-255)

// ---------- POTENCIOMETRO (SetPoint) ----------
#define SP_MAX            6.0

// ---------- PUERTO SERIE ----------
#define SERIAL_BAUD       9600
#define SERIAL_INTERVAL   1000

#endif
