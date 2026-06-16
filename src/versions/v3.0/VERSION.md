# Version 3.0

- **Fecha:** Junio 2026
- **Estado:** Lista para prueba en prototipo
- **Sesion:** 007
- **Basada en:** v2.0

## Mejoras implementadas

### 1. Sintonizacion de KP y KI en campo (hardware nuevo)

El usuario puede ajustar las ganancias del PI en tiempo real sin
reprogramar el Arduino:

- **Pin 3** — pulsador momentaneo N.O. (INPUT_PULLUP)
- **A1** — potenciometro KP (0.1 – 10.0)
- **A2** — potenciometro KI (0.0 – 5.0)

Presionar el pulsador alterna entre MODO_NORMAL y MODO_AJUSTE.
Al salir del modo ajuste se llama a `pi.setGains()` y `pi.reset()`.

### 2. Pantalla principal ampliada a 20 segundos

El ciclo del LCD pasa de 10 s a 24 s:

| Pantalla | Duracion v2.0 | Duracion v3.0 |
|----------|--------------|--------------|
| Normal (SP, PV, E, PWM) | 6 s | 20 s |
| Potenciometro (ADC, V, SP) | 2 s | 2 s |
| Potencia (PWM %, 0-255) | 2 s | 2 s |
| **Total ciclo** | **10 s** | **24 s** |

Los tiempos son configurables en `config.h` con LCD_T_NORMAL, LCD_T_POT y LCD_T_PWM.

### 3. Serial ampliado con KP y KI activos

```
SP:3.00,PV:2.85,PVR:3.20,E:0.15,PWM:142,KP:2.00,KI:0.50
```

Permite registrar exactamente que ganancias se usaron en cada prueba.

## Parametros clave

| Parametro | Valor | Cambio vs v2.0 |
|-----------|-------|----------------|
| TS | 0.5 s | sin cambio |
| KP inicial | 2.0 | sin cambio (ajustable en campo) |
| KI inicial | 0.5 | sin cambio (ajustable en campo) |
| KP_MIN / KP_MAX | 0.1 / 10.0 | nuevo |
| KI_MIN / KI_MAX | 0.0 / 5.0 | nuevo |
| PWM_ARRANQUE | 60 | sin cambio |
| ALPHA_FILTRO | 0.3 | sin cambio |
| LCD_T_NORMAL | 20000 ms | antes hardcodeado en 6000 ms |
| LCD_T_POT | 2000 ms | sin cambio |
| LCD_T_PWM | 2000 ms | sin cambio |

## Comportamiento de la maquina de estados

```
MODO_NORMAL  --[boton]-->  MODO_AJUSTE
  PI activo                  PI suspendido
  LCD: 3 pantallas           LCD: [SET] KP / KI
  PWM actualizado            PWM congelado (ultimo valor)

             <--[boton]--   aplica setGains + reset
```
