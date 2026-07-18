# Plan de Mejoras v4.2 — Pantalla limpia (SP+PV con unidad) + Calibración volumétrica

**Proyecto:** Control de Caudal PI/PID — Arduino Uno
**Autores:** Neil Edickson Suarez Arevalo / Jose Fabian Salas García
**Base:** v4.1 (PID, 2 pantallas, ajuste en vivo de KP/KI/KD)
**Objetivo:** Atender las exigencias de programación de la retro del profesor
(Semana 13): establecer la unidad de trabajo en el firmware, ordenar la pantalla
principal (solo SP y PV con su unidad) y calibrar volumétricamente el sistema para
obtener un factor K real.

> **Regla de este plan:** TODO es automático y por hardware. CERO comandos por
> puerto serie. La única interacción del usuario es el **pulsador** y los
> **potenciómetros** (A0 SetPoint, A1 KP, A2 KI, A3 KD). El serial sigue siendo
> solo telemetría de salida (lectura en PC), nunca entrada de comandos.

> **Alcance:** solo firmware/código. El informe es responsabilidad de otro
> compañero y queda fuera de este plan.

> **Este documento es un plan de diseño. No se tocó ningún archivo de firmware al
> escribirlo.** Se construye solo cuando lo apruebes.

---

## 1. Exigencias de programación mapeadas

| Exigencia del profesor | Qué toca el código |
|---|---|
| Establecer la unidad del proyecto | Firmware: fijar y mostrar `L/min` en LCD y serial |
| Pantalla desordenada: principal solo SP y PV, con caudal medido y su unidad | Firmware: rediseñar pantalla 0 |
| Calibrar volumétricamente (0,2 L/s → 2 L en 10 s) | Firmware: modo CAL por hardware (§4) |

(Los puntos de informe — primera página, plano eléctrico, diagrama de flujo — no
son de este plan; los cubre el compañero del informe.)

---

## 2. Unidad de trabajo (decisión de firmware)

- **Unidad oficial en el firmware: L/min (litros por minuto).** Razones:
  - El firmware ya opera en L/min internamente (`SP_MAX=0.8`, escalado a PWM con
    `SP_MAX`, PID limita a `[0, SP_MAX]`).
  - El sensor GFS401 se especifica en L/min (0.3–6 L/min, 5880 pulsos/L).
  - La bomba entrega ~0.71 L/min máx → números legibles en L/min.
- El ejemplo del profesor usa **L/s** (0,2 L/s → 2 L en 10 s) solo para ilustrar
  el concepto de calibración. La unidad a fijar y mostrar en el firmware es
  **L/min**. Si el profesor exigiera L/s, es solo etiqueta/escala (1 L/s = 60
  L/min) y se anota aparte.
- La unidad aparece en: pantalla LCD (cada flujo) y salida serial.

---

## 3. Pantalla principal limpia

Hoy (v4.1) la pantalla 0 muestra `SP/PV/E/Litros` — se ve desordenada. Nueva
pantalla 0 = **solo SP y PV**, cada uno con su unidad:

```
SP:0.80 L/min
PV:0.78 L/min
```

- Se elimina `E` y `Litros` de la pantalla principal.
- `E` (error) y `Litros totales` se mueven a la pantalla de estado (§3.1).
- Formato fijo: `SP:%.2f L/min` / `PV:%.2f L/min` (13 chars, cabe en 16).

### 3.1 Reordenamiento de pantallas en FASE_CONTROL

Navegación por pulsación corta (alterna entre pantallas), set nuevo de 4
pantallas. El contador de litros tiene su **pantalla dedicada** (no compartida
con el error ni con SP/PV):

| # | Pantalla | Contenido |
|---|---|---|
| 0 | Principal (limpia) | `SP:0.80 L/min` / `PV:0.78 L/min` |
| 1 | **Litros (dedicada)** | `Litros totales` / `LT:1.24 L     ` |
| 2 | Estado | `E:0.02 PWM:142  ` |
| 3 | Ganancias (en vivo) | `KP:2.00 KI:0.50` / `KD:0.00 PWM:142` (igual v4.1) |

- Pantalla 1 = solo los litros acumulados (`litros_total`, en L), con su unidad.
- Pantalla 2 = error + PWM (lo que antes estaba mezclado con litros).
- El contador NO se pierde: sigue sumando en cada ciclo
  (`litros_total += caudal * (TS/60)`) y se pone en 0 al entrar a control; solo
  cambia de pantalla (ahora dedicada).

> El diagnóstico de arranque (A3 + pulsos/seg, pantalla 3 de v4.1) solo aparece en
> `FASE_DIAGNOSTICO`; en `FASE_CONTROL` las pantallas son 0/1/2/3.

---

## 4. Calibración volumétrica (factor K) — 100% por hardware

### 4.1 Problema

`PULSOS_POR_LITRO = 41689.0` está marcado como **sospechoso** (Sesión 023/024):
el factor 7.09× probablemente compensa ruido de conteo, no es calibración real.
Hay que obtener K por método volumétrico, operado solo con pulsador y potes.

### 4.2 Flujo de calibración (sin serial, sin PC)

Se agrega `FASE_CAL` a la máquina de estados. Se entra desde `FASE_DIAGNOSTICO`
manteniendo el pulsador **2 s** (pulsación larga). En `FASE_CONTROL` la corta sigue
alternando pantallas, sin ambigüedad.

```
FASE_DIAGNOSTICO  --[mantener 2 s]-->  FASE_CAL  --[corto]-->  FASE_DIAGNOSTICO
```

Dentro de `FASE_CAL`, secuencia automática y guiada por pantalla:

1. **Arranque del vertido.** Al entrar, el firmware fija la bomba a `CAL_PWM`
   (p.ej. 180) durante `CAL_TIEMPO` (p.ej. 10 s, como el ejemplo del profesor).
   Cuenta los pulsos del sensor en ese intervalo.
   Pantalla: `CALIBRANDO...` / `espera 10 s   `.
2. **Fin del vertido.** Se apaga la bomba. Línea 1: `Pulsos:1234   `.
3. **El usuario mide el volumen** en su envase y lo **marca en el potenciómetro
   A0**: en `FASE_CAL`, A0 se reinterpreta como `VOLUMEN` (mapeo `0..1023` →
   `0..CAL_VOL_MAX` L, p.ej. 0..2.0 L). Línea 2 muestra el valor en vivo:
   `Vol:0.33 L     `.
4. **Confirmar.** Una **pulsación corta** congela el volumen, calcula
   `K = PULSOS / VOLUMEN`, lo guarda en **EEPROM** y muestra `K:3740 OK`. Tras 2 s
   vuelve a `FASE_DIAGNOSTICO`.

> Reusar A0 como entrada de volumen durante `FASE_CAL` es válido: su función normal
> (SetPoint) no se usa mientras se calibra. La etiqueta en pantalla aclara que
> ahora representa volumen.

### 4.3 Persistencia (EEPROM)

- `#include <EEPROM.h>`. Guardar K (`float`, 4 bytes) en `CAL_EEPROM_ADDR` (0).
- En `setup()`: leer K de EEPROM; si está fuera de rango plausible (p.ej. `<1000`
  o `>200000`, o bytes `0xFF` = virgen) usar 41689 por defecto y marcar `CALIB:0`
  en serial.
- Al calibrar: escribir K y marcar `CALIB:1`.
- La calibración sobrevive a reinicios (no hay que recalibrar cada vez).

### 4.4 Coherencia de la fórmula

Con K pulsos/L y P pulsos en V litros → `K = P / V`. El caudal queda
`Q = (pulsos_ventana * 60) / (K * TS)` — misma estructura que hoy, con K real.

### 4.5 Respaldo manual ya existente

Existe `ArduinoIDEcontrol-caudal/diagnostico/calibrar_pwm/calibrar_pwm.ino` como
respaldo manual; el modo CAL del firmware es la versión integrada y persistente.

---

## 5. Archivos a modificar (cuando se apruebe)

| Archivo | Acción |
|---|---|
| `src/firmware/config.h` | Añadir `FASE_CAL` (enum en .ino), `CAL_PWM`, `CAL_TIEMPO`, `CAL_VOL_MAX`, `CAL_EEPROM_ADDR`, `CAL_HOLD_MS` (2 s), etiqueta `UNIT` (`"L/min"`), rango de K válido; cabecera v4.2 |
| `src/firmware/control-caudal.ino` | Pantalla 0 limpia (§3); pantalla 1 = estado (E+LT+PWM); `verificar_boton()`: pulsación larga (2 s) en `FASE_DIAGNOSTICO` → `FASE_CAL`; corta en `FASE_CAL` → confirmar y volver; `loop_cal()`: vertido automático + lectura de volumen por A0 + cálculo/guardado EEPROM; carga de K en `setup()`; serial con `CALIB:` y unidad |
| `src/firmware/PIController.*` | Sin cambios (el PID no cambia; solo cambia el K de entrada) |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado (regla dual-source) |
| `test/unit/test_pi_controller.cpp` | Sin cambios esperados (la lógica PID no cambia) |
| `src/versions/v4.2/*` | Snapshot al cerrar la versión |
| `ArduinoIDEcontrol-caudal/v4.2/control-caudal/*` | Copia plana v4.2 |
| `sesiones/sesiones.md` | Sesión de implementación |

---

## 6. Criterios de aceptación (solo firmware)

- [ ] Pantalla principal muestra SOLO SP y PV, cada uno con `L/min`.
- [ ] `E` y `Litros` ya no saturan la pantalla principal (viven en pantalla 1).
- [ ] La unidad L/min aparece en LCD y serial.
- [ ] Mantener el pulsador 2 s en `FASE_DIAGNOSTICO` entra a `FASE_CAL` (sin PC).
- [ ] En `FASE_CAL`: la bomba vierte sola `CAL_TIEMPO` s, cuenta pulsos, el usuario
      marca el volumen en A0, una pulsación corta calcula `K = P/V` y lo guarda.
- [ ] Tras reinicio, el firmware usa el K calibrado (`CALIB:1` en serial).
- [ ] Con K sin calibrar, usa 41689 y muestra `CALIB:0`.
- [ ] Ninguna función del sistema requiere comandos por puerto serie.
- [ ] Las dos copias (`src/firmware` y `ArduinoIDEcontrol-caudal`) quedan idénticas.

---

*Plan creado a partir de las exigencias de programación de la retro del profesor
(Semana 13) y de la regla de usuario: toda interacción por pulsador y
potenciómetros, nada por serial. Alcance: solo firmware. En modo plan — la
construcción no arranca hasta que se indique explícitamente.*
