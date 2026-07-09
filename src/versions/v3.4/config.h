#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// Configuracion del Sistema de Control de Caudal  -  v3.4
// ============================================================
// Cambios respecto a v3.1:
//   . LONG_PRESS_MS: umbral para pulsacion larga (3 s -> ajuste KP/KI)
//   . Eliminados LCD_T_NORMAL, LCD_T_POT, LCD_T_PWM
//     (navegacion LCD ahora manual con el pulsador)
//   . Pantalla 3: contador de litros totales
//   . Pantalla 4: ajuste KP/KI (acceso por pulsacion larga)
//
// Calibracion empirica (v3.3, Junio 2026):
//   . PULSOS_POR_LITRO calibrado con medicion real:
//     contador=7.09 L / fisico=1.0 L -> K = 5880 x 7.09 = 41689
//   . SP_MAX reducido a 0.8 L/min (capacidad real de la bomba ~0.71 L/min)
//
// Fix v3.4:
//   . control-caudal.ino: se limpia el contador de pulsos al entrar y
//     salir de la pantalla de ajuste KP/KI (pantalla 4). Sin esto, los
//     pulsos acumulados durante el ajuste se sumaban al primer calculo
//     de PV al volver a control, generando un pico falso de caudal.
// ============================================================

// ---------- PINES DE CONEXION ----------
#define PIN_SENSOR       2    // GFS401 (interrupcion RISING)
#define PIN_PWM          9    // L298N ENA (PWM velocidad bomba)
#define PIN_IN1          7    // L298N IN1 (direccion fija HIGH)
#define PIN_IN2          8    // L298N IN2 (direccion fija LOW)
#define PIN_POT          A0   // Potenciometro SetPoint

#define PIN_BOTON        3    // Pulsador navegacion LCD / ajuste KP/KI
#define PIN_POT_KP       A1   // Potenciometro ganancia proporcional
#define PIN_POT_KI       A2   // Potenciometro ganancia integral

// ---------- SENSOR GFS401 ----------
// Calibrado empiricamente: 5880 x (7.09 L sensor / 1.0 L fisico)
#define PULSOS_POR_LITRO  41689.0

// ---------- CONTROLADOR PI ----------
#define KP                2.0
#define KI                0.5
#define TS                0.5   // Periodo de muestreo (s)

#define PWM_MIN           0
#define PWM_MAX           255

// ---------- ZONA MUERTA DE LA BOMBA ----------
#define PWM_ARRANQUE      60

// ---------- FILTRO PASO BAJO ----------
#define ALPHA_FILTRO      0.3

// ---------- RANGOS DE AJUSTE DE GANANCIAS ----------
#define KP_MIN            0.1f
#define KP_MAX            10.0f
#define KI_MIN            0.0f
#define KI_MAX            5.0f

// ---------- PULSADOR ----------
#define DEBOUNCE_MS       50
#define LONG_PRESS_MS     3000UL   // 3 s sostenido -> pantalla ajuste KP/KI

// ---------- FASE DIAGNOSTICO (arranque) ----------
#define DIAG_PUMP_CYCLE_MS   5000UL
#define DIAG_PUMP_PWM        150
#define DIAG_SCREEN_MS       3000UL
#define DIAG_DRAW_MS          300UL

// ---------- SECUENCIA DE ARRANQUE ----------
#define BTN_OK_MS            3000UL
#define CONFIRMAR_TIMEOUT_MS 30000UL

// ---------- LCD 16x2 ----------
#define LCD_DIR           0x27
#define LCD_COLS          16
#define LCD_FILAS         2

// Pantallas en FASE_CONTROL (navegacion manual con pulsador):
//   0 - Principal : SP, PV, E, PWM
//   1 - Pot       : ADC, voltaje, SP
//   2 - Potencia  : PWM/255, porcentaje
//   3 - Litros    : litros totales acumulados
//   4 - Ajuste    : KP/KI en tiempo real (acceso por pulsacion larga)

// ---------- POTENCIOMETRO (SetPoint) ----------
// Reducido a capacidad real de la bomba (medida: 0.71 L/min max)
#define SP_MAX            0.8

// ---------- PUERTO SERIE ----------
#define SERIAL_BAUD       9600
#define SERIAL_INTERVAL   1000

#endif
