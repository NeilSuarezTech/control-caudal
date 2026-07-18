#ifndef CONFIG_H
#define CONFIG_H

// ============================================================
// Configuracion del Sistema de Control de Caudal  -  v4.2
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
//   (lo heredado por v4.2; ver abajo los cambios de v4.2)
//   . PIController incorpora el termino derivativo (Kd), calculado
//     sobre la medicion filtrada (caudal), no sobre el error.
//   . PIN_POT_KD (A3): tercer potenciometro, ganancia derivativa.
//   . Pantallas de FASE_CONTROL simplificadas a solo dos.
//
// v4.2 (Julio 2026) - pantalla limpia + calibracion volumetrica:
//   . Unidad de trabajo fijada en L/min (aparece en LCD y serial).
//   . FASE_CONTROL: 4 pantallas que alternan con pulsacion corta:
//       0 - Principal : SOLO SP y PV, cada uno con "L/min"
//       1 - Litros    : contador de litros totales (DEDICADO)
//       2 - Estado    : error (E) y PWM
//       3 - Ganancias : KP, KI, KD en vivo (igual que v4.1)
//   . CALIBRACION VOLUMETRICA por hardware (sin PC, sin serial):
//       manteniendo el pulsador 2 s en FASE_DIAGNOSTICO se entra a
//       FASE_CAL: el firmware vierte la bomba sola CAL_TIEMPO s,
//       cuenta pulsos, el usuario marca el volumen real girando A0
//       (reutilizado como entrada de volumen en esta fase) y una
//       pulsacion corta calcula K = pulsos/volumen y lo guarda en
//       EEPROM. Al reiniciar se usa el K calibrado (CALIB:1);
//       si no se ha calibrado, usa PULSOS_POR_LITRO_DEF (CALIB:0).
//   . Se renombra PULSOS_POR_LITRO -> PULSOS_POR_LITRO_DEF (valor por
//     defecto, sospechoso) y se agrega FACTOR_K (cargado de EEPROM en
//     setup(); si no hay calibracion valida, = PULSOS_POR_LITRO_DEF).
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
// Factor por DEFECTO (sospechoso, Sesion 023/024: el 7.09x probablemente
// compensa ruido de conteo, no es calibracion real). Se usa hasta que el
// usuario calibrre volumetricamente (FASE_CAL) y se guarde un K real en
// EEPROM. En runtime el firmware usa FACTOR_K (cargado de EEPROM en setup()),
// que arranca igual a PULSOS_POR_LITRO_DEF si no hay calibracion valida.
#define PULSOS_POR_LITRO_DEF  41689.0

// ---------- CALIBRACION VOLUMETRICA (FASE_CAL) ----------
// El K real (pulsos por litro) se obtiene vertiendo la bomba un tiempo fijo
// y midiendo el volumen en un envase. K = pulsos / volumen.
#define CAL_PWM          180     // PWM fijo de vertido durante la calibracion
#define CAL_TIEMPO       10UL    // segundos de vertido automatico
#define CAL_VOL_MAX      2.0f    // el pot A0 mapea 0..1023 -> 0..CAL_VOL_MAX L
#define CAL_HOLD_MS      2000UL  // mantener el boton 2 s en DIAG para entrar a CAL
#define CAL_EEPROM_ADDR  0       // direccion EEPROM (4 bytes float) del K calibrado
// Rango plausible de K para validar la lectura de EEPROM (fuera de rango = virgen)
#define CAL_K_MIN        1000.0f
#define CAL_K_MAX        200000.0f
#define CALIB_NO_CALIB   0
#define CALIB_CALIBRADO  1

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

// ---------- UNIDAD DE TRABAJO ----------
// Unidad oficial del proyecto: litros por minuto. Aparece en LCD y serial.
#define UNIT  "L/min"

// ---------- LCD 16x2 ----------
#define LCD_DIR           0x27
#define LCD_COLS          16
#define LCD_FILAS         2

// Pantallas en FASE_CONTROL (navegacion con pulsacion corta, alterna):
//   0 - Principal  : SOLO SP y PV, cada uno con unidad "L/min"
//   1 - Litros     : contador de litros totales (DEDICADO)
//   2 - Estado     : error (E) y PWM
//   3 - Ganancias  : KP, KI, KD -- EN VIVO (la bomba reacciona en
//                    tiempo real mientras se giran los pots A1/A2/A3)

// ---------- POTENCIOMETRO (SetPoint) ----------
// Reducido a capacidad real de la bomba (medida: 0.71 L/min max)
#define SP_MAX            0.8

// ---------- PUERTO SERIE ----------
#define SERIAL_BAUD       9600
#define SERIAL_INTERVAL   1000

#endif
