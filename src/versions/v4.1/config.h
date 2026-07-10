#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// Configuracion del Sistema de Control de Caudal  -  v4.1
// ============================================================
// (numeracion de version: base v3.4, salta a v4.1 por el cambio de
// ley de control PI -> PID. Ver nota v4.1 mas abajo.)
//
// Cambios respecto a v3.1:
//   . Eliminados LCD_T_NORMAL, LCD_T_POT, LCD_T_PWM
//     (navegacion LCD ahora manual con el pulsador)
//   . Pantalla 3: contador de litros totales
//
// Calibracion empirica (v3.3, Junio 2026):
//   . PULSOS_POR_LITRO calibrado con medicion real:
//     contador=7.09 L / fisico=1.0 L -> K = 5880 x 7.09 = 41689
//   . SP_MAX reducido a 0.8 L/min (capacidad real de la bomba ~0.71 L/min)
//   . NOTA (ver Sesion 023): este factor de correccion (7.09x) es
//     sospechoso de estar compensando ruido en el conteo de pulsos,
//     no una calibracion real del sensor. Pendiente de revalidar.
//
// v4.1 (Julio 2026) - PID + pantallas simplificadas, base v3.4:
//   . Se retoma desde v3.4 (no desde v4.0-v4.4, descartadas por la
//     Sesion 024: el problema real era que el sensor no genera senal,
//     no el firmware -- ver Sesion 024 en sesiones.md).
//   . PIController incorpora el termino derivativo (Kd), calculado
//     sobre la medicion filtrada (caudal), no sobre el error.
//   . PIN_POT_KD (A3): tercer potenciometro, ganancia derivativa.
//   . Pantallas de FASE_CONTROL simplificadas a solo dos:
//       0 - Principal: SP, PV, E, litros totales (reemplaza PWM que
//           mostraba v3.4 en esta pantalla)
//       1 - Ganancias: KP, KI, KD, ajustables EN VIVO -- la bomba
//           reacciona en tiempo real mientras se giran los pots,
//           sin pantalla de confirmacion ni gesto de pulsacion larga
//     Se eliminan las pantallas "Pot" y "Potencia" que tenia v3.4
//     (no pedidas), y el gesto de pulsacion larga (ya no hace falta:
//     una pulsacion corta simple alterna entre las dos pantallas).
//   . FASE_DIAGNOSTICO (arranque) se mantiene igual, se agrega una
//     4ta pantalla: potenciometro KD (A3) y pulsos del sensor GFS401
//     en la ultima ventana de 1 s, mientras la bomba cicla ON/OFF
//     (esto ya lo hacia el diagnostico desde v1.0) -- sirve para
//     confirmar que el sensor esta midiendo antes de entrar a control.
// ============================================================

// ---------- PINES DE CONEXION ----------
#define PIN_SENSOR       2    // GFS401 (interrupcion RISING)
#define PIN_PWM          9    // L298N ENA (PWM velocidad bomba)
#define PIN_IN1          7    // L298N IN1 (direccion fija HIGH)
#define PIN_IN2          8    // L298N IN2 (direccion fija LOW)
#define PIN_POT          A0   // Potenciometro SetPoint

#define PIN_BOTON        3    // Pulsador navegacion LCD
#define PIN_POT_KP       A1   // Potenciometro ganancia proporcional
#define PIN_POT_KI       A2   // Potenciometro ganancia integral
#define PIN_POT_KD       A3   // Potenciometro ganancia derivativa

// ---------- SENSOR GFS401 ----------
// Calibrado empiricamente: 5880 x (7.09 L sensor / 1.0 L fisico)
// Ver nota de la Sesion 023/024 mas arriba: pendiente de revalidar.
#define PULSOS_POR_LITRO  41689.0

// Debounce del sensor de pulsos (ver contar_pulso() en el .ino).
// No activo en esta version (retomada desde v3.4) -- si se confirma
// que el sensor genera ruido, ver la Sesion 023 para el patron a usar.

// ---------- CONTROLADOR PID ----------
#define KP                2.0
#define KI                0.5
#define KD                0.0   // Por defecto en 0: PID se comporta como PI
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
#define KD_MIN            0.0f
#define KD_MAX            2.0f     // Provisional, ajustar tras pruebas de campo

// ---------- PULSADOR ----------
#define DEBOUNCE_MS       50

// ---------- FASE DIAGNOSTICO (arranque) ----------
#define DIAG_PUMP_CYCLE_MS      5000UL
#define DIAG_PUMP_PWM           150
#define DIAG_SCREEN_MS          3000UL
#define DIAG_DRAW_MS             300UL
#define DIAG_PULSOS_WINDOW_MS   1000UL   // ventana de conteo para pulsos/seg en pantalla 3

// ---------- SECUENCIA DE ARRANQUE ----------
#define BTN_OK_MS            3000UL
#define CONFIRMAR_TIMEOUT_MS 30000UL

// ---------- LCD 16x2 ----------
#define LCD_DIR           0x27
#define LCD_COLS          16
#define LCD_FILAS         2

// Pantallas en FASE_CONTROL (navegacion con pulsacion corta, alterna):
//   0 - Principal  : SP, PV, E, litros totales acumulados
//   1 - Ganancias  : KP, KI, KD -- EN VIVO (la bomba reacciona en
//                    tiempo real mientras se giran los pots A1/A2/A3)

// ---------- POTENCIOMETRO (SetPoint) ----------
// Reducido a capacidad real de la bomba (medida: 0.71 L/min max)
#define SP_MAX            0.8

// ---------- PUERTO SERIE ----------
#define SERIAL_BAUD       9600
#define SERIAL_INTERVAL   1000

#endif
