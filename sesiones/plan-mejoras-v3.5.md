# Plan de Mejoras v3.5 — Deuda técnica y sintonización de campo

**Proyecto:** Control de Caudal PI — Arduino Uno
**Autores:** Neil Edickson Suarez Arevalo / Jose Fabian Salas García
**Base:** v3.4 (fix de contador de pulsos en ajuste KP/KI)
**Origen:** Revisión general del proyecto realizada en la Sesión 010.

---

## Resumen

La Sesión 010 corrigió el bug de mayor impacto encontrado en la revisión
(pico falso de PV al salir del ajuste KP/KI) y el CI roto. Quedaron
pendientes tres frentes que no se resolvieron en esa sesión porque no
son un fix de una línea o requieren datos de campo que solo se
obtienen con el prototipo en marcha. Este documento los deja
planificados para la próxima sesión de trabajo.

No todos los ítems implican tocar `src/firmware/` — se separan por tipo
para decidir cuáles ameritan una nueva versión de firmware (v3.5) y
cuáles son mantenimiento de repositorio.

---

## A. Deuda de versionado (no requiere cambios de firmware)

### A.1 — Reconstruir `src/versions/v3.2/config.h` sin contaminar

**Problema:** `src/versions/v3.2/config.h` tiene `PULSOS_POR_LITRO=41689.0`
y `SP_MAX=0.8` — los valores calibrados que, según su propio
`VERSION.md` y `sesiones.md` (Sesión 009), debían introducirse recién
en v3.3. Se verificó con `git log --oneline -- src/versions/v3.2/config.h`
que el archivo se creó **ya contaminado** en el mismo commit que v3.3
(`c232243`); no hay una versión previa "limpia" que recuperar del
historial de git.

**Solución propuesta:** reconstruir manualmente `src/versions/v3.2/config.h`
(y su espejo `ArduinoIDEcontrol-caudal/v3.2/control-caudal/config.h`)
con `PULSOS_POR_LITRO=5880.0` y `SP_MAX=6.0` — los mismos valores que
`src/versions/v3.1/config.h` — ya que v3.2 solo introdujo navegación LCD
y contador de litros, no calibración.

**Nota de proceso:** esto es una excepción puntual a la regla "nunca
sobreescribir una versión cerrada" del `CLAUDE.md`. Se justifica porque
el archivo actual no representa fielmente lo que corrió como v3.2 —
corregirlo no es reescribir historia, es arreglar un error de
snapshot. Documentar el motivo en el commit y en `sesiones.md` al
hacerlo.

**Archivos:**
| Archivo | Acción |
|---|---|
| `src/versions/v3.2/config.h` | `PULSOS_POR_LITRO` → `5880.0`, `SP_MAX` → `6.0` |
| `ArduinoIDEcontrol-caudal/v3.2/control-caudal/config.h` | Mismo cambio |

### A.2 — Actualizar límites en `test/unit/test_pi_controller.cpp`

**Problema:** los tests instancian `PIController` con límites `[0, 6.0]`
(línea 33 y 94), heredados de antes de la calibración v3.3. No rompen
la lógica probada (el PI es agnóstico a las unidades), pero ya no
reflejan `SP_MAX=0.8` vigente desde v3.3, lo que puede confundir a
quien lea los tests como referencia del comportamiento real.

**Solución propuesta:** cambiar los límites superiores de `6.0` a
`SP_MAX` (0.8) en los tests 1, 4, 5, 6 y 9, y ajustar los valores de
entrada que asumen un rango 0–6 (p. ej. `pi.compute(6.0, 0.0)` en el
test de saturación) a valores dentro de 0–0.8.

**Archivos:**
| Archivo | Acción |
|---|---|
| `test/unit/test_pi_controller.cpp` | Límites y valores de prueba alineados a `SP_MAX=0.8` |

---

## B. Candidatos a firmware v3.5 (requieren datos de campo)

Estos dos ítems ya estaban pendientes desde v3.3 (Sesión 009) y siguen
abiertos:

### B.1 — Verificar estabilización de PV cerca de 0.7 L/min

Con el pot de SetPoint al máximo (SP=0.8), confirmar que PV converge
cerca de la capacidad real medida de la bomba (0.706 L/min). Registrar
el resultado con `scripts/python/log_datos.py` y graficar con
`graficar_respuesta.py`.

### B.2 — Resintonizar KP/KI con los valores calibrados

Los valores actuales (KP=2.0, KI=0.5) se definieron antes de la
calibración de `PULSOS_POR_LITRO` y `SP_MAX`. Con el sensor y la bomba
ya calibrados, repetir la sintonización (manual con los pots A1/A2 en
pantalla 4, u observando la respuesta al escalón) y registrar los
valores óptimos encontrados en un nuevo `VERSION.md`.

**Nota:** si de esta sintonización salen valores de KP/KI distintos a
los actuales, y se decide fijarlos como default en `config.h` (no solo
dejarlos como ajuste en campo vía pots), eso sí ameritaría promover a
v3.5 formalmente con su propio snapshot, siguiendo la política de
versionado del `CLAUDE.md`.

---

## Archivos a crear / modificar (resumen)

| Archivo | Acción |
|---|---|
| `src/versions/v3.2/config.h` | Reconstruir valores pre-calibración (A.1) |
| `ArduinoIDEcontrol-caudal/v3.2/control-caudal/config.h` | Ídem (A.1) |
| `test/unit/test_pi_controller.cpp` | Alinear límites a `SP_MAX=0.8` (A.2) |
| `src/firmware/config.h` | KP/KI resintonizados, si aplica (B.2) |
| `src/versions/v3.5/` | Copia congelada, solo si B.2 cambia defaults |
| `sesiones/sesiones.md` | Registrar sesión de ejecución de este plan |

---

## Criterios de aceptación

- [x] `src/versions/v3.2/config.h` y su espejo tienen `PULSOS_POR_LITRO=5880.0` / `SP_MAX=6.0` — hecho en Sesión 011
- [x] `test/unit/test_pi_controller.cpp` actualizado con límites `SP_MAX=0.8` — hecho en Sesión 011. Verificado a mano (los 9 tests dan el resultado esperado); no se pudo compilar/ejecutar en este entorno por falta de `g++`. **Pendiente: compilar y correr en una máquina con toolchain de C++ para confirmar.**
- [ ] PV medido en campo con SP al máximo se estabiliza en el rango 0.65–0.75 L/min
- [ ] KP/KI óptimos encontrados y registrados en un `VERSION.md`

---

*Plan creado: Sesión 010 — pendiente de ejecución.*
