# Diagrama de Flujo del Sistema — Control de Caudal (v4.2)

**Proyecto:** Sistema Inteligente de Control de Caudal (PI/PID) — Arduino Uno
**Asignatura:** Teoría Moderna de Control — Universidad Santiago Mariño
**Autores:** Neil Edickson Suarez Arevalo / Jose Fabian Salas García
**Documento para:** respuesta a la observación del profesor sobre el diagrama de flujo (Semana 13)

---

## 1. Propósito de este documento

El profesor observó que debía **revisarse si el diagrama de flujo realmente corresponde al
funcionamiento algorítmico del sistema**. El diagrama previo del proyecto
(`assets/diagrama-bloques.md`) es un **diagrama de bloques/señales** (entradas, controlador,
planta, realimentación), no un diagrama de flujo algorítmico con decisiones — y tampoco incluye
la fase de calibración volumétrica (`FASE_CAL`), agregada en la versión 4.2.

Este documento presenta un **diagrama de flujo real** (terminadores, procesos, decisiones)
construido directamente a partir del firmware activo, con trazabilidad explícita a cada función
y línea de código.

---

## 2. Diagrama de flujo completo

*(Figura 1 — página siguiente. Fuente editable: `assets/diagramas/diagrama-flujo.mmd`)*

El diagrama cubre dos bloques:

1. **Máquina de estados principal** — arranque, confirmación, espera y control en lazo cerrado.
2. **FASE_CAL** — calibración volumétrica del sensor, accesible desde `FASE_DIAGNOSTICO`
   manteniendo el botón presionado 2 segundos.

---

## 3. Correspondencia diagrama ↔ código (verificación de exactitud)

Tabla de trazabilidad entre cada bloque del diagrama y la función/línea real en
`src/firmware/control-caudal.ino` (firmware v4.2, verificado al momento de construir este
diagrama):

| Bloque del diagrama | Función en el código | Línea aprox. | Nota |
|---|---|---|---|
| `setup()` / cargar K | `setup()`, `cargar_k_eeprom()` | 487–517 / 101–113 | Carga el factor K calibrado o el valor por defecto |
| `FASE_DIAGNOSTICO` | `loop_diagnostico()` | 221–289 | Bomba cicla ON/OFF; 4 pantallas de chequeo |
| Detección de pulsación / mantener 2s | `verificar_boton()` | 128–216 | Flanco de bajada = pulsación; mantenido `CAL_HOLD_MS` = entra a CAL |
| `FASE_BTN_OK` | `loop_btn_ok()` | 294–306 | Transición automática a los 3 s (`BTN_OK_MS`) |
| `FASE_CONFIRMAR` | `loop_confirmar()` | 311–322 | Pulsación → `FASE_CONTROL`; timeout 30 s → `FASE_ESPERA` |
| `FASE_ESPERA` | `loop_espera()` | 327–333 | Pulsación → vuelve a `FASE_CONFIRMAR` |
| `FASE_CONTROL` (lazo completo) | `loop_control()` | 385–459 | Ejecuta cada `TS` = 0.5 s |
| Cálculo de caudal (PV) | `calcular_caudal()` | 91–96 | `Q = pulsos·60 / (K·TS)` |
| Cálculo PID y escalado a PWM | `PIController::compute()` + escalado en `loop_control()` | 411–418 | Anti-windup por clamping (sin cambios respecto a versiones previas) |
| Cambio de pantalla en control | `verificar_boton()` (flanco de subida) | 181–200 | Pulsación corta alterna las 4 pantallas |
| `FASE_CAL` — vertido | `loop_cal()`, estado `CAL_VERTIENDO` | 344–358 | Bomba a `CAL_PWM` durante `CAL_TIEMPO` (10 s) |
| `FASE_CAL` — marcar volumen | `loop_cal()`, estado `CAL_VOLUMEN` + `leer_volumen_cal()` | 359–367 / 89 | A0 se reinterpreta como volumen (0–`CAL_VOL_MAX` L) |
| `FASE_CAL` — guardar K | `verificar_boton()` (confirmación) + `guardar_k_eeprom()` | 190–199 / 115–119 | `K = pulsos / volumen`, persistido en EEPROM |
| `FASE_CAL` — cierre | `loop_cal()`, estado `CAL_DONE` | 368–377 | Vuelve a `FASE_DIAGNOSTICO` tras 2 s |

**Conclusión de verificación:** el diagrama corresponde 1:1 con el algoritmo implementado en
v4.2, incluyendo la fase de calibración que no existía en diagramas anteriores del proyecto.

---

## 4. Relación con documentación previa

- Este diagrama **reemplaza como diagrama de flujo formal** al de `assets/diagrama-bloques.md`,
  que se conserva porque documenta otra vista del sistema (bloques de señal: SP, PV, error, PWM,
  K), no el algoritmo paso a paso.
- Es consistente con la descripción funcional de `docs/manual-demo.md` y con el plan de la
  versión en `docs/plan-maestro-v4.2.md`.

---

*Documento generado como respuesta directa a la observación del profesor sobre la
correspondencia entre el diagrama de flujo y el funcionamiento algorítmico real del sistema.*
