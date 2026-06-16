#ifndef CONFIG_H
#define CONFIG_H

// Control de Caudal PI  -  v3.0

#define PIN_SENSOR       2
#define PIN_PWM          9
#define PIN_IN1          7
#define PIN_IN2          8
#define PIN_POT          A0
#define PIN_BOTON        3
#define PIN_POT_KP       A1
#define PIN_POT_KI       A2

#define PULSOS_POR_LITRO  5880.0

#define KP                2.0
#define KI                0.5
#define TS                0.5

#define PWM_MIN           0
#define PWM_MAX           255
#define PWM_ARRANQUE      60

#define ALPHA_FILTRO      0.3

#define KP_MIN            0.1f
#define KP_MAX            10.0f
#define KI_MIN            0.0f
#define KI_MAX            5.0f

#define DEBOUNCE_MS       50

#define LCD_DIR           0x27
#define LCD_COLS          16
#define LCD_FILAS         2

#define LCD_T_NORMAL      20000UL
#define LCD_T_POT          2000UL
#define LCD_T_PWM          2000UL

#define SP_MAX            6.0

#define SERIAL_BAUD       9600
#define SERIAL_INTERVAL   1000

#endif
