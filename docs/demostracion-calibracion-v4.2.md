<style>
img { max-width: 100%; page-break-inside: avoid; }
h3 { page-break-inside: avoid; }
table { page-break-inside: avoid; }
</style>

# Demostración y Evidencia de Calibración Volumétrica (v4.2)

**Proyecto:** Sistema Inteligente de Control de Caudal (PI/PID) — Arduino Uno
**Asignatura:** Teoría Moderna de Control — Universidad Santiago Mariño
**Autores:** Neil Edickson Suarez Arevalo / Jose Fabian Salas García
**Documento para:** respuesta a la observación del profesor — "no se demostró la calibración del
sistema, demostrarlo y documentarlo" (Semana 13)

> **ESTADO: PLANTILLA — pendiente de evidencia real.** Este documento describe el procedimiento
> y deja preparados los espacios para los datos, capturas y fotos que se obtienen al ejecutar la
> calibración en el hardware real. Se completa y se convierte a PDF cuando esa evidencia esté
> disponible.

---

## 1. Por qué este documento

El firmware v4.2 implementa la calibración volumétrica del sensor GFS401 en `FASE_CAL`
(100% por hardware: botón + potenciómetro, sin PC), descrita en `docs/plan-maestro-v4.2.md` §5 y
`docs/manual-demo.md` §5. Según `sesiones/sesiones.md` (Sesión 026), esta versión se **construyó
y verificó por compilación**, pero **nunca se cargó al Arduino ni se ejecutó en vivo** — por eso
el profesor no vio la calibración demostrada. Este documento registra esa demostración con
evidencia real (no solo la descripción teórica del procedimiento).

---

## 2. Procedimiento a ejecutar (checklist)

- [ ] **Paso 1 — Cargar firmware.** Compilar y subir `src/firmware/control-caudal.ino` (v4.2) al
      Arduino Uno (`arduino-cli` o Arduino IDE; ver `CLAUDE.md`/`README.md`).
- [ ] **Paso 2 — Preparar captura de evidencia.** Abrir el monitor serial o correr
      `python scripts/python/log_datos.py COM<N> <segundos>` para registrar la salida serial
      durante todo el proceso (incluye campos `FASE`, `K`, `CALIB`).
- [ ] **Paso 3 — Entrar a calibración.** En `FASE_DIAGNOSTICO`, mantener el pulsador **2 s**
      (`CAL_HOLD_MS`) hasta ver `CALIBRANDO...` en el LCD.
- [ ] **Paso 4 — Vertido automático (10 s).** La bomba vierte sola a `CAL_PWM` durante
      `CAL_TIEMPO`. Colocar un envase graduado bajo la salida **antes** de que empiece el vertido.
      Foto sugerida: envase vacío bajo la salida, justo antes del paso 3.
- [ ] **Paso 5 — Medir el volumen real.** Al terminar el vertido, el LCD muestra `Pulsos:NNNN`.
      Medir el volumen recogido en el envase con la mayor precisión posible.
      Foto sugerida: envase con el agua recogida, regla/graduación visible.
- [ ] **Paso 6 — Marcar el volumen.** Girar A0 (reinterpretado como volumen en `FASE_CAL`) hasta
      que el LCD (`Vol:X.XX L`) coincida con el volumen medido en el paso 5.
- [ ] **Paso 7 — Confirmar y guardar K.** Pulsación corta → el firmware calcula
      `K = pulsos / volumen`, lo guarda en EEPROM y muestra `K:NNNN OK` / `CALIB:1`.
      Foto/captura sugerida: pantalla LCD mostrando `K:... OK`.
- [ ] **Paso 8 — Verificar persistencia.** Apagar y reencender el Arduino; confirmar que el
      serial reporta `CALIB:1` y el mismo valor de `K` (no vuelve al valor por defecto 41689).

---

## 3. Resultados (completar con datos reales)

| Variable | Valor |
|---|---|
| Fecha de la calibración | *(pendiente)* |
| Pulsos contados (`cal_pulsos`) | *(pendiente)* |
| Volumen real medido (envase) | *(pendiente)* L |
| Volumen marcado en A0 (LCD) | *(pendiente)* L |
| **K calculado** (`pulsos / volumen`) | *(pendiente)* pulsos/L |
| K por defecto (`PULSOS_POR_LITRO_DEF`) | 41689 pulsos/L |
| Diferencia vs. valor por defecto | *(pendiente)* % |
| `CALIB` tras reinicio | *(pendiente)* (0 = no calibrado, 1 = calibrado) |

*(Espacio para imagen: captura de pantalla LCD `K:NNNN OK` o foto del montaje)*

*(Espacio para imagen: envase con el volumen medido)*

*(Espacio para: extracto del log serial capturado con `log_datos.py`, mostrando la transición
`FASE:0` → `FASE:5` (CAL) → `FASE:0`, y el campo `CALIB` cambiando de 0 a 1)*

---

## 4. Conclusión

*(Completar tras la ejecución: si K obtenido es consistente con el rango plausible
`CAL_K_MIN`–`CAL_K_MAX` (1000–200000), si difiere significativamente de 41689 — el valor
sospechoso de la Sesión 023/024 — y qué implica para la exactitud de PV reportado en
`FASE_CONTROL`.)*

---

## 5. Relación con documentación previa

Este documento complementa (no reemplaza) `docs/manual-demo.md` §5, que explica el
procedimiento para quien presenta la demo, y `docs/plan-maestro-v4.2.md` §5, que documenta el
diseño de `FASE_CAL`. Este documento aporta específicamente la **evidencia de ejecución real**
que el profesor pidió explícitamente.

---

*Documento generado como respuesta directa a la observación del profesor: "no se demostró la
calibración del sistema, demostrarlo y documentarlo". Pendiente de completar con evidencia real
antes de exportar a PDF.*
