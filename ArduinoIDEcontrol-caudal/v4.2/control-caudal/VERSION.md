# Firmware v4.2

## Estado: construida (compilada con stub g++ en WSL, pendiente de carga en hardware real)
## Base: v4.1 (PID, pantallas simplificadas)

## Cambios respecto a v4.1

### 1. Unidad de trabajo fijada en L/min
La unidad oficial del proyecto es **L/min**. Aparece en la pantalla LCD (cada
flujo) y en la salida serial (`UNIT:L/min`). El firmware ya operaba internamente
en L/min; este cambio lo hace explícito y visible.

### 2. Pantalla principal limpia + contador de litros en pantalla dedicada
FASE_CONTROL ahora tiene **4 pantallas** que alternan con pulsacion corta:

| # | Pantalla | Contenido |
|---|---|---|
| 0 | Principal (limpia) | `SP:0.40 L/min` / `PV:0.38 L/min` |
| 1 | **Litros (dedicada)** | `Litros totales` / `LT:1.24 L` |
| 2 | Estado | `E:0.02` / `PWM:142` |
| 3 | Ganancias (en vivo) | `KP:2.00 KI:0.50` / `KD:0.00 PWM:142` |

La pantalla 0 muestra SOLO SP y PV con su unidad (el profesor la vio "ordenada").
Los litros tienen pantalla propia (no compartida con E).

### 3. Calibracion volumetrica por hardware (FASE_CAL)
Nuevo estado `FASE_CAL`. Se entra **manteniendo el pulsador 2 s en
FASE_DIAGNOSTICO** (pulsacion larga). Secuencia:

1. Vertido automatico: bomba a `CAL_PWM` (180) durante `CAL_TIEMPO` (10 s);
   se cuentan los pulsos del sensor.
2. Fin: bomba apagada, muestra `Pulsos:NNNN`.
3. El usuario mide el volumen real y lo marca girando **A0** (reutilizado como
   entrada de volumen en esta fase, mapeo 0..1023 -> 0..CAL_VOL_MAX L).
4. Pulsacion corta confirma: `K = pulsos / volumen`, se guarda en **EEPROM** y
   muestra `K:NNNN OK`. A los 2 s vuelve a DIAGNOSTICO.

Al reiniciar, `setup()` carga K de EEPROM (si es valido) y marca `CALIB:1` en
serial; si no hay calibracion, usa `PULSOS_POR_LITRO_DEF` (41689, sospechoso) y
marca `CALIB:0`. Esto resuelve el factor K marcado como sospechoso en v4.1.

El factor se renombro: `PULSOS_POR_LITRO` (defecto sospechoso) ->
`PULSOS_POR_LITRO_DEF`; en runtime se usa `factor_k` (cargado de EEPROM).

## Archivos modificados
| Archivo | Cambio |
|---|---|
| `config.h` | `UNIT`, `PULSOS_POR_LITRO_DEF`, constantes CAL_*, comentarios v4.2 |
| `control-caudal.ino` | `FASE_CAL` + `loop_cal()`, 4 pantallas, `factor_k` en `calcular_caudal()`, carga/guardado EEPROM, serial con `UNIT/K/CALIB` |
| `PIController.*` | Sin cambios (la logica PID no cambia) |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado |
| `src/versions/v4.2/*` | Este snapshot |

## Parametros activos
| Parametro | Valor |
|---|---|
| PULSOS_POR_LITRO_DEF | 41689.0 (defecto hasta calibrar) |
| factor_k (runtime) | de EEPROM si valido, sino 41689 |
| SP_MAX | 0.8 L/min |
| KP / KI / KD iniciales | 2.0 / 0.5 / 0.0 |
| KD_MIN-MAX | 0.0-2.0 (provisional) |
| TS | 0.5 s |
| PWM_ARRANQUE | 60 |
| ALPHA_FILTRO | 0.3 |
| CAL_PWM / CAL_TIEMPO / CAL_VOL_MAX | 180 / 10 s / 2.0 L |
| CAL_HOLD_MS | 2000 (mantener boton 2 s en DIAG) |
| UNIT | L/min |

## Verificacion realizada
- Compilacion del sketch con g++ 15.2 (WSL) usando stubs de Arduino
  (`-Wall -Wextra`, EXIT=0, sin errores ni warnings). Verificacion de
  sintaxis/tipos/includes, NO compilacion para el micro (no hay arduino-cli en
  este entorno).
- Tests unitarios del PID: 14/14 PASS (sin cambios en PIController).
- `src/firmware` y `ArduinoIDEcontrol-caudal/control-caudal` identicos (diff -rq).

## Pendientes
- [ ] Cargar al Arduino y verificar en hardware real (compilar con arduino-cli /
      Arduino IDE y subir).
- [ ] Ejecutar la calibracion volumetrica y anotar el K real obtenido.
- [ ] Demo al profesor (ver `docs/manual-demo.md`): SP 0.40 L/min, mostrar
      PV persiguiendo SP, prueba de escalon, efecto de ganancias.
- [ ] Actualizar `README.md` y `assets/diagrama-bloques.md` a v4.2.
