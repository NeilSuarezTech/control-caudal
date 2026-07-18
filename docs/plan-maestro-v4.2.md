# Plan Maestro de Mejoras v4.2 — Documento de Importancia

**Proyecto:** Sistema Inteligente de Control de Caudal (PI/PID) — Arduino Uno
**Asignatura:** Teoría Moderna de Control — Universidad Santiago Mariño
**Autores:** Neil Edickson Suarez Arevalo / Jose Fabian Salas García
**Fecha:** Julio 2026
**Estado:** PLAN (pendiente de aprobación para construcción)

---

## 0. Resumen ejecutivo

Este documento consolida las mejoras de firmware acordadas para la **versión 4.2**
del controlador de caudal, en respuesta a la retroalimentación del profesor
(Semana 13) y a las decisiones de diseño tomadas con el usuario. El alcance es
**solo programación/firmware**; el informe escrito es responsabilidad de otro
compañero y queda fuera de este plan.

Las tres exigencias de código que resuelve la v4.2:

1. **Establecer la unidad de trabajo** en el firmware → `L/min`.
2. **Ordenar la pantalla principal** → solo SP y PV con su unidad; el resto en
   pantallas separadas (litros con pantalla dedicada).
3. **Calibrar volumétricamente** el sensor → modo CAL por hardware (botón +
   potenciómetros, sin PC), factor K persistido en EEPROM.

Documentos relacionados generados:
- `sesiones/plan-mejoras-v4.2.md` — plan técnico de la versión.
- `docs/manual-demo.md` — manual de demostración para el profesor.

---

## 1. Contexto y origen de los requerimientos

Retroalimentación del profesor (Semana 13) — puntos que tocan firmware:

| # | Exigencia del profesor | Tipo | Resolución en v4.2 |
|---|---|---|---|
| 1 | Establecer la unidad del proyecto | Firmware | §3 (unidad L/min en LCD/serial) |
| 2 | Pantalla desordenada: principal solo SP y PV con unidad | Firmware | §4 (pantalla 0 limpia) |
| 3 | Calibrar volumétricamente el sistema | Firmware | §5 (modo CAL por hardware) |
| 4 | Plano eléctrico/electrónico | Informe (otro compañero) | Fuera de este plan |
| 5 | Sustituir código por diagrama de flujo | Informe (otro compañero) | Fuera de este plan |
| 6 | Primera página del informe en blanco | Informe (otro compañero) | Fuera de este plan |

> Regla de diseño impuesta por el usuario: **toda interacción es por hardware**
> (pulsador + potenciómetros). CERO comandos por puerto serie. El serial es
> telemetría de salida únicamente.

---

## 2. Estado actual (línea base = v4.1)

- Firmware activo: **v4.1**, controlador **PID** (KD=0 por defecto = PI puro).
- Máquina de estados: `DIAGNOSTICO → BTN_OK → CONFIRMAR → CONTROL`
  (timeout 30 s → ESPERA).
- Pantallas en CONTROL: 0 = SP/PV/E/Litros; 1 = KP/KI/KD en vivo.
- Factor `PULSOS_POR_LITRO = 41689.0` marcado como **sospechoso** (Sesión 023/024).
- Dos copias de firmware deben permanecer idénticas: `src/firmware/` y
  `ArduinoIDEcontrol-caudal/control-caudal/` (regla dual-source).
- Tests unitarios del PID: 14/14 PASS (verificado compilando y ejecutando en WSL
  g++ 15.2). `PIController.*` NO cambia en esta versión.

---

## 3. Unidad de trabajo (decisión)

- **Unidad oficial del firmware: L/min (litros por minuto).**
  - El firmware ya opera internamente en L/min (`SP_MAX=0.8`, escalado a PWM con
    `SP_MAX`, PID limita a `[0, SP_MAX]`).
  - El sensor GFS401 se especifica en L/min (0.3–6 L/min, 5880 pulsos/L).
  - La bomba entrega ~0.71 L/min máx → números legibles en L/min.
- El ejemplo del profesor usa **L/s** solo para ilustrar el concepto de
  calibración (0,2 L/s → 2 L en 10 s). La unidad a fijar y mostrar es **L/min**.
  Si el profesor exigiera L/s, es solo etiqueta/escala (1 L/s = 60 L/min).
- La unidad aparece en LCD (cada flujo) y en serial.

---

## 4. Rediseño de pantallas en FASE_CONTROL

### 4.1 Pantalla principal limpia (Pantalla 0)
```
SP:0.80 L/min
PV:0.78 L/min
```
- Solo SP y PV, cada uno con `L/min`. Formato fijo `%.2f L/min` (13 chars, cabe en 16).
- Se eliminan `E` y `Litros` de la pantalla principal.

### 4.2 Set de 4 pantallas (navegación por pulsación corta)
| # | Pantalla | Contenido |
|---|---|---|
| 0 | Principal (limpia) | `SP:0.80 L/min` / `PV:0.78 L/min` |
| 1 | **Litros (dedicada)** | `Litros totales` / `LT:1.24 L` |
| 2 | Estado | `E:0.02 PWM:142  ` |
| 3 | Ganancias (en vivo) | `KP:2.00 KI:0.50` / `KD:0.00 PWM:142` |

- Pantalla 1: contador de litros totales (`litros_total`, en L) con unidad.
- Pantalla 2: error + PWM.
- Pantalla 3: KP/KI/KD en vivo (misma lógica v4.1).
- El contador NO se pierde: sigue sumando `litros_total += caudal*(TS/60)` y se
  pone en 0 al entrar a control; solo cambia a pantalla dedicada.

### 4.3 Comportamiento del botón
- En CONTROL: pulsación CORTA alterna entre las 4 pantallas (todas regulan en vivo).
- En DIAGNOSTICO: mantener 2 s → FASE_CAL (ver §5). Una corta en diagnóstico →
  avanza a BTN_OK (comportamiento v4.1).

---

## 5. Calibración volumétrica (modo CAL, 100% hardware)

### 5.1 Problema
`PULSOS_POR_LITRO = 41689.0` es sospechoso: el factor 7.09× probablemente
compensa ruido de conteo, no es calibración real del sensor. Se obtiene K por
método volumétrico.

### 5.2 Máquina de estados
```
FASE_DIAGNOSTICO --[mantener botón 2 s]--> FASE_CAL --[corto]--> FASE_DIAGNOSTICO
```

### 5.3 Secuencia en FASE_CAL
1. **Vertido automático:** al entrar, la bomba se fija a `CAL_PWM` (180) durante
   `CAL_TIEMPO` (10 s). Se cuentan los pulsos del sensor.
   Pantalla: `CALIBRANDO...` / `espera 10 s`.
2. **Fin de vertido:** se apaga la bomba. Línea 1: `Pulsos:NNNN`.
3. **Marcar volumen:** el usuario mide el volumen real en un envase y lo marca
   girando **A0** (en CAL, A0 = VOLUMEN, mapeo `0..1023 → 0..CAL_VOL_MAX` L,
   p.ej. 0..2.0 L). Línea 2: `Vol:0.33 L` en vivo.
4. **Confirmar:** pulsación corta congela el volumen, calcula
   `K = PULSOS / VOLUMEN`, guarda en **EEPROM**, muestra `K:3740 OK`. A los 2 s
   vuelve a DIAGNOSTICO.

### 5.4 Persistencia (EEPROM)
- `#include <EEPROM.h>`. K (`float`, 4 bytes) en `CAL_EEPROM_ADDR` (0).
- En `setup()`: leer K; si fuera de rango plausible (`<1000`, `>200000`, o `0xFF`
  virgen) → usar 41689 y marcar `CALIB:0` en serial.
- Al calibrar: escribir K y marcar `CALIB:1`.
- Sobrevive a reinicios.

### 5.5 Fórmula
`Q = (pulsos_ventana × 60) / (K × TS)` — misma estructura que hoy, con K real.

---

## 6. Archivos a modificar (al construir)

| Archivo | Acción |
|---|---|
| `src/firmware/config.h` | `FASE_CAL` (enum en .ino), `CAL_PWM`, `CAL_TIEMPO`, `CAL_VOL_MAX`, `CAL_EEPROM_ADDR`, `CAL_HOLD_MS` (2 s), `UNIT` (`"L/min"`), rango de K válido; cabecera v4.2 |
| `src/firmware/control-caudal.ino` | Pantalla 0 limpia (§4.1); pantalla 1 = litros dedicada; `verificar_boton()`: larga 2 s en DIAG → CAL, corta en CAL → confirmar/volver; `loop_cal()`; carga K en `setup()`; serial `CALIB:` + unidad |
| `src/firmware/PIController.*` | Sin cambios |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado (regla dual-source) |
| `test/unit/test_pi_controller.cpp` | Sin cambios esperados (PID no cambia) |
| `src/versions/v4.2/*` | Snapshot al cerrar versión |
| `ArduinoIDEcontrol-caudal/v4.2/control-caudal/*` | Copia plana v4.2 |
| `sesiones/sesiones.md` | Sesión de implementación |
| `docs/manual-demo.md` | Ya creado (manual de demostración) |
| `README.md` | Actualizar a v4.2 (hoy describe firmware viejo PI/3 mensajes) |
| `assets/diagrama-bloques.md` | Ajustar flujo (Ts=0.5, L/min, K por EEPROM) |

---

## 7. Procedimiento de demostración (resumen para el compañero)

Ver `docs/manual-demo.md` (documento completo). Puntos clave:

- **SetPoint recomendado para demo: 0.40 L/min** (A0 a la mitad, ADC ≈ 511).
  Rango útil de la bomba ~0.2–0.6 L/min.
- Pasos: diagnóstico (confirmar `Puls>0`) → control → SP 0.40 → mostrar PV
  persiguiendo SP → prueba de escalón 0.40→0.60 → efecto de ganancias (subir KI,
  bajar KP, subir KD) desde pantalla 3 → (opcional) calibración.
- Qué debe verse: SP/PV cerca en L/min, litros subiendo, error pequeño y PWM
  estable en régimen, ganancias cambiando al girar pots.

---

## 8. Criterios de aceptación (solo firmware)

- [ ] Pantalla principal muestra SOLO SP y PV, cada uno con `L/min`.
- [ ] Litros en pantalla DEDICADA (no en la principal).
- [ ] `E` y `Litros` no saturan la pantalla principal (viven en pantallas 1/2).
- [ ] Unidad L/min en LCD y serial.
- [ ] Mantener botón 2 s en DIAGNOSTICO → FASE_CAL (sin PC).
- [ ] En CAL: vertido solo 10 s, contar pulsos, marcar volumen en A0, corto
      calcula `K=P/V` y guarda en EEPROM.
- [ ] Tras reinicio usa K calibrado (`CALIB:1`); sin calibrar usa 41689 (`CALIB:0`).
- [ ] Ninguna función requiere comandos por puerto serie.
- [ ] `src/firmware` y `ArduinoIDEcontrol-caudal` idénticos tras los cambios.

---

## 9. Riesgos y notas

- **A0 reutilizado en CAL:** válido porque SetPoint no se usa durante calibración;
  la etiqueta en pantalla aclara que es volumen.
- **Ambigüedad de botón:** resuelta separando estados (larga solo en DIAGNOSTICO
  entra a CAL; en CONTROL la corta solo alterna pantallas).
- **K por defecto:** hasta calibrar, el sistema funciona con 41689 (puede estar
  desviado). La demo de control funciona igual; la calibración mejora la exactitud
  del valor de PV.
- **Debounce de sensor:** no se incluye en v4.2 (quedó fuera de alcance; el factor
  K por EEPROM ya corrige el escalado). Si el sensor sigue sin contar, es problema
  de hardware (Sesión 024), no de firmware.

---

*Documento de importancia del proyecto. Plan maestro v4.2. En modo plan — la
construcción no arranca hasta aprobación explícita.*
