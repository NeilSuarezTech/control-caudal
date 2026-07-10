# Plan de Mejoras v4.3 — Pantalla única de Setup para KP/KI/KD

**Proyecto:** Control de Caudal PI — Arduino Uno
**Autores:** Neil Edickson Suarez Arevalo / Jose Fabian Salas García
**Base:** v4.2 (pantalla principal con litros, pantalla de ganancias de solo lectura)
**Objetivo:** Reemplazar el sistema actual de ajuste (dos gestos distintos, tres pantallas, aplicación en vivo) por **una sola pantalla de Setup** donde se fijan KP, KI y KD a mano y se aplican todos juntos recién al confirmar con el pulsador.

> **Este documento es un plan de diseño. No se tocó ningún archivo de firmware al escribirlo.** Se construye solo cuando lo apruebes.

---

## 1. Por qué se descarta el diseño actual (v4.0–v4.2)

Lo que hay hoy:

- **Dos gestos distintos** para entrar a ajustar ganancias: pulsación larga (KP/KI, pantalla 4) y doble pulsación + confirmar (KD, pantallas 5→6).
- **Aplicación en vivo**: mientras se gira cualquier pot, la ganancia correspondiente se aplica al controlador ciclo a ciclo, sin un paso explícito de "confirmar".
- **Efecto secundario no deseado**: para poder distinguir un clic simple de el primer clic de un doble clic, la navegación normal de pantallas quedó con un retraso de hasta 400 ms.
- Tres pantallas (4, 5, 6) para lo que conceptualmente es una sola tarea: "ajustar las ganancias del controlador".

Dijiste explícitamente que este comportamiento no te gustó. El nuevo diseño lo simplifica a un solo concepto: **una pantalla de Setup, un solo gesto de entrada, un solo gesto de confirmación, aplicación atómica de las tres ganancias juntas.**

---

## 2. Diseño nuevo: pantalla única "Setup"

### 2.1 Cómo se llega

Pulsación larga de **2 segundos** desde cualquiera de las pantallas normales (0-3, incluida la pantalla 3 de Ganancias que se mantiene) lleva directo a la pantalla de Setup. **Se elimina el gesto de doble pulsación** — ya no hace falta distinguir clic simple de doble clic, así que **la navegación normal de pantallas vuelve a ser instantánea** (se cae el retraso de 400 ms que tenías hoy). Este es un efecto colateral positivo del cambio, no algo que haya que construir aparte.

### 2.2 Qué se ve y cómo se "mete el valor"

No hay teclado numérico en este hardware — "meter el valor manualmente" significa girar el potenciómetro correspondiente hasta que el número en pantalla sea el que querés, igual que ya funciona hoy. La diferencia es que ahora **los tres pots se leen y muestran a la vez, en una sola pantalla**, en vez de estar repartidos en pantallas separadas:

```
KP:2.00 KI:0.50
KD:0.00 [Pulsar]
```

- Línea 1: KP (pot A1) y KI (pot A2), actualizándose en vivo mientras giras cada pot.
- Línea 2: KD (pot A3), actualizándose igual, más un recordatorio de que cualquier pulsación del botón confirma.

### 2.3 Qué pasa con el circuito mientras estás en Setup

A diferencia del diseño actual (donde el control seguía corriendo en vivo), acá se propone volver al criterio original de v3.x: **mientras estás en la pantalla de Setup, el control se detiene** (no se recalcula PID, no se mueve la bomba) — estás fijando tres valores a la vez y no tiene sentido que la bomba reaccione a medio ajustar. Se retoma recién al confirmar. (Alternativas en §4.)

### 2.4 Confirmar

Cualquier pulsación del botón mientras estás en Setup:

1. Aplica los tres valores leídos en ese momento (`pi.setGains(kp, ki)` + `pi.setKd(kd)`).
2. Resetea el controlador (`pi.reset()`) — mismo criterio que usaba v3.0–v3.4 al aplicar ganancias nuevas: evita que el integrador arrastre algo de antes del cambio.
3. Vuelve a la pantalla principal (0) y el control se retoma con los valores nuevos.

---

## 3. Qué se elimina (simplificación de código)

| Elemento actual | Se elimina porque |
|---|---|
| Pantalla 4 (Ajuste KP/KI en vivo) | Reemplazada por Setup |
| Pantalla 5 (Confirmar KD) | Reemplazada por Setup — ya no hace falta un paso de confirmación previo a *entrar*, solo al *salir* |
| Pantalla 6 (Ajuste KD en vivo) | Reemplazada por Setup |
| Detección de doble pulsación (`esperando_doble`, `ultimo_click_t`, `DOUBLE_PRESS_MS`) | Ya no hay dos gestos que distinguir — un solo gesto (pulsación larga) para entrar a Setup |
| `CONFIRM_KD_MS` / `confirm_kd_timer` | Ya no hay una pantalla de confirmación previa a KD específicamente |
| `pi.setGains()`/`pi.setKd()` llamados cada ciclo sin resetear (patrón "en vivo") | Vuelve el patrón "aplicar una vez + resetear" |

Esto es una reducción neta de código y de casos a probar, no solo un cambio cosmético.

---

## 4. Decisiones — confirmadas por el usuario

| # | Decisión | Resultado |
|---|---|---|
| 1 | Umbral de pulsación larga para entrar a Setup | **2 segundos** |
| 2 | Estado de la bomba mientras se está en Setup | **Apagada (PWM=0)** |
| 3 | Timeout en Setup sin confirmar | **Sin timeout** — se queda ahí indefinidamente hasta que se pulse el botón |
| 4 | Pantalla 3 "Ganancias" (solo lectura, de v4.2) | **Se mantiene** — sirve para chequear las ganancias vigentes sin detener el control, cosa que Setup ya no permite (porque Setup apaga la bomba) |
| 5 | Numeración de versión | **v4.3** (sin objeción) |

No quedan puntos de diseño abiertos. El plan está completo. **Seguimos en modo plan** — la construcción no arranca hasta que se indique explícitamente.

---

## 5. Archivos a modificar (cuando se apruebe)

| Archivo | Acción |
|---|---|
| `src/firmware/config.h` | Quitar `DOUBLE_PRESS_MS`, `CONFIRM_KD_MS`; ajustar comentario de pantallas (0-3 quedan, "Setup" reemplaza 4/5/6); cabecera v4.3 |
| `src/firmware/control-caudal.ino` | `verificar_boton()`: eliminar detección de doble pulsación; pulsación larga lleva directo a Setup; cualquier pulsación en Setup aplica y confirma. `loop_control()`: nueva rama Setup (lee 3 pots, dibuja pantalla, no calcula PID ni mueve la bomba); pantallas 4/5/6 se eliminan del switch |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado |
| `test/unit/test_pi_controller.cpp` | Sin cambios esperados (el cambio es de navegación/UI, no de `PIController`) |
| `src/versions/v4.3/*` | Snapshot al cerrar la versión |
| `ArduinoIDEcontrol-caudal/v4.3/control-caudal/*` | Copia plana v4.3 |
| `sesiones/sesiones.md` | Sesión de implementación |

---

## 6. Criterios de aceptación

- [ ] Pulsación larga (2s) desde pantallas 0-3 lleva a la pantalla única de Setup
- [ ] En Setup, girar los pots A1/A2/A3 actualiza KP/KI/KD en pantalla en tiempo real, sin mover la bomba
- [ ] Cualquier pulsación en Setup aplica los 3 valores, resetea el controlador, y vuelve a pantalla 0
- [ ] Tras confirmar, el control se retoma con las ganancias nuevas sin picos ni saltos raros
- [ ] La navegación normal de pantallas (0-3) vuelve a ser instantánea (sin el retraso de 400 ms de antes)
- [ ] Ya no existe ningún gesto de doble pulsación en el firmware

---

*Plan creado a partir del pedido del usuario tras probar v4.0-v4.2. Decisiones de diseño confirmadas. Pendiente de orden explícita para arrancar la construcción.*
