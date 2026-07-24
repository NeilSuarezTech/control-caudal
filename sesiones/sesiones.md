# Protocolo de Sesiones

## Sistema de Control de Caudal PI — Memoria de Recuperación

---

## Índice de sesiones

| Sesión | Fecha | Descripción |
|---|---|---|
| [Sesión 001](#sesión-001) | Junio 2026 | Creación del proyecto, estructura, marco teórico |
| [Sesión 002](#sesión-002) | Junio 2026 | Documentación de hardware, BOM, wiring |
| [Sesión 003](#sesión-003) | Junio 2026 | Código fuente, scripts, tests, archivos raíz, GitHub, assets, manuales |
| [Sesión 004](#sesión-004) | Junio 2026 | Nota técnica: corrección de escalado PI en prototipo real |
| [Sesión 005](#sesión-005) | Junio 2026 | Implementación de mejoras y corrección de bugs |
| [Sesión 006](#sesión-006) | Junio 2026 | Sistema de versiones + firmware v2.0 (zona muerta, filtro, TS=0.5) |
| [Sesión 007](#sesión-007) | Junio 2026 | v3.0: pulsador + 2 potenciómetros para ajuste de KP/KI en campo |
| [Sesión 008](#sesión-008) | Junio 2026 | v3.1: diagnóstico integrado al arranque (máquina de estados completa) |
| [Sesión 009](#sesión-009) | Junio 2026 | v3.2 + v3.3: navegación LCD, contador litros, calibración empírica |
| [Sesión 010](#sesión-010) | 09/07/2026 | v3.4: fix contador de pulsos en ajuste KP/KI, CI corregido, hallazgos de revisión |
| [Sesión 011](#sesión-011) | 09/07/2026 | Deuda técnica: corrección de contaminación en v3.2, tests alineados a SP_MAX=0.8 |
| [Sesión 012](#sesión-012) | 09/07/2026 | Investigación de ganancia derivativa (Kd) + plan v4.0 (PID con pot KD y ajuste en vivo) |
| [Sesión 013](#sesión-013) | 09/07/2026 | Decisiones del plan v4.0 confirmadas: pin A3, timings, KD_MAX, y KP/KI también en vivo |
| [Sesión 014](#sesión-014) | 09/07/2026 | Construcción de v4.0: controlador PID, pot KD (A3), doble pulsación, pantallas 4/5/6 en vivo |
| [Sesión 015](#sesión-015) | 10/07/2026 | v4.1: confirmación también para el ajuste KP/KI (5s + pantalla 7) |
| [Sesión 016](#sesión-016) | 10/07/2026 | v4.2: LONG_PRESS_MS bajado de 5s a 2s |
| [Sesión 017](#sesión-017) | 10/07/2026 | Sketch de diagnóstico aislado para el sensor GFS401 (no lee) |
| [Sesión 018](#sesión-018) | 10/07/2026 | Rollback: se eliminan v4.1 y v4.2 (corruptos al cargar en Arduino IDE), queda v4.0 activo |
| [Sesión 019](#sesión-019) | 10/07/2026 | v4.1 (nueva): pantalla de diagnóstico para pot KD (A3) y pulsos del sensor con bomba activa |
| [Sesión 020](#sesión-020) | 10/07/2026 | v4.2: pantalla principal con SP/PV/E/Litros, pantalla nueva de solo lectura para KP/KI/KD/E |
| [Sesión 021](#sesión-021) | 10/07/2026 | Plan v4.3: pantalla única de Setup para KP/KI/KD (decisiones confirmadas) |
| [Sesión 022](#sesión-022) | 10/07/2026 | v4.3: construcción de la pantalla única de Setup, se elimina el sistema de doble pulsación |
| [Sesión 023](#sesión-023) | 10/07/2026 | v4.4: diagnóstico de campo (PWM al máximo, PV sin moverse) — debounce en el ISR del sensor |
| [Sesión 024](#sesión-024) | 10/07/2026 | Causa raíz confirmada: sensor sin señal (Puls=0 con bomba ON). Rollback v4.1-v4.4, vuelve v4.0 |
| [Sesión 025](#sesión-025) | 10/07/2026 | v4.1 (nueva, base v3.4): pantallas simplificadas (Principal + Ganancias en vivo), PID, chequeo de A3/sensor en diagnóstico |
| [Sesión 026](#sesión-026) | 18/07/2026 | v4.2: pantalla limpia (SP/PV con L/min) + litros en pantalla dedicada + calibración volumétrica por hardware (FASE_CAL, EEPROM) |

---

## Protocolo general

### Formato de registro

Cada sesión debe documentar:

```
## Sesión XXX — Fecha: DD/MM/AAAA

### Objetivo
¿Qué se buscaba lograr?

### Participantes
- Nombre del integrante 1
- Nombre del integrante 2

### Archivos creados
Lista de archivos generados en la sesión.

### Archivos modificados
Lista de archivos editados.

### Decisiones técnicas
Decisiones importantes tomadas durante la sesión.

### Problemas encontrados
Problemas y cómo se resolvieron.

### Pendientes
Tareas que quedan para la próxima sesión.

### Commits (si aplica)
- hash: mensaje
```

### Convenciones

- **Idioma:** Español (consistente con el resto del proyecto).
- **Numeración:** Sesiones correlativas (001, 002, 003...).
- **Archivos:** Cada sesión se registra en este mismo documento, agregando al índice y al contenido.
- **Estados:** Cada sesión puede tener estado `Completada`, `En progreso` o `Pendiente`.

---

## Sesión 001

- **Fecha:** Junio 2026
- **Estado:** Completada

### Objetivo
Iniciar el proyecto y establecer la estructura base del repositorio siguiendo estándares profesionales de presentación en GitHub.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---|---|
| `docs/proyecto002.md` | Documento original del proyecto (planteamiento, objetivos, arquitectura, metodología) |
| `docs/structure.md` | Árbol de directorios del proyecto con descripción de cada carpeta |
| `docs/technical-documentation.md` | Marco teórico completo: sensor GFS401, FOPDT, PI discreto, anti-windup, Ziegler-Nichols, criterios de evaluación, 12 referencias |

### Archivos modificados
Ninguno (proyecto nuevo).

### Decisiones técnicas

| Decisión | Justificación |
|---|---|
| Sensor GFS401 en lugar de YF-S201 | Definido por el usuario. Rango 0.3–6 L/min, 5880 pulsos/L. |
| Controlador PI sin acción derivativa | El sensor de flujo genera ruido que la acción derivativa amplifica. |
| Modelo FOPDT para la planta | La bomba DC + tubería + sensor se comporta como un sistema de primer orden con tiempo muerto. |
| Anti-windup por clamping | Técnica simple de implementar en Arduino, efectiva para evitar saturación del integrador. |
| Sintonización Ziegler-Nichols | Método heurístico estándar para obtener valores iniciales de Kp y Ki. |

### Problemas encontrados
Ninguno.

### Pendientes
- [x] Estructura de carpetas (`src/`, `hardware/`, `scripts/`, `test/`, `.github/`)
- [x] Documentación de hardware (GFS401, L298N, bomba, LCD, potenciómetro, wiring, BOM)
- [ ] Código fuente del firmware
- [ ] Scripts de simulación
- [ ] Tests y validación
- [ ] Archivos raíz (README, LICENSE, .gitignore)
- [ ] CI/CD y templates de GitHub
- [ ] Assets (diagramas, fotos)

---

## Sesión 002

- **Fecha:** Junio 2026
- **Estado:** Completada

### Objetivo
Completar la documentación de hardware y establecer la lista de materiales definitiva.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---|---|
| `hardware/schematics/gfs401-datasheet.md` | Datasheet del sensor: especificaciones, pinout, fórmula de caudal, instalación |
| `hardware/schematics/l298n-module.md` | Documentación del L298N: pines, control de dirección y velocidad, conexiones |
| `hardware/schematics/bomba-12v.md` | Especificaciones de la bomba DC 12V, protecciones (flyback, capacitor) |
| `hardware/schematics/lcd-i2c.md` | Documentación del LCD 16×2 + I2C: dirección, librerías, layout de pantalla |
| `hardware/schematics/potenciometro-setpoint.md` | Potenciómetro de SetPoint: rango 0–6 L/min, tabla de valores |
| `hardware/schematics/wiring-diagram.md` | Diagrama de conexiones ASCII completo con tabla de pines y alimentación |
| `hardware/bom/bill-of-materials.md` | BOM con 15 componentes, cantidades, especificaciones y costo estimado ($35–65 USD) |

### Archivos modificados
- `hardware/schematics/wiring-diagram.md` — Agregadas conexiones específicas del L298N (ENA, IN1, IN2), removido pulsador de modo manual
- `hardware/bom/bill-of-materials.md` — Actualizado con bomba 12V y L298N específicos

### Decisiones técnicas

| Decisión | Justificación |
|---|---|
| Potenciómetro de función única (SetPoint) | El usuario descartó la doble función Auto/Manual. El potenciómetro solo define el caudal deseado. |
| Pines IN1=HIGH, IN2=LOW fijos | La bomba de agua solo gira en un sentido. No se necesita control de dirección. |
| ENA desde pin 9 (PWM) | El pin 9 del Arduino Uno es compatible con `analogWrite()` para generar PWM. |

### Problemas encontrados
- El BOM tenía numeración incorrecta en los componentes pasivos (salto de #9 a #12). Corregido a secuencia #10–#15.
- La configuración inicial del proyecto usaba el sensor YF-S201. Reemplazado por GFS401 con sus parámetros reales (5880 pulsos/L, 0.3–6 L/min).

### Pendientes
- [x] Código fuente del firmware y librerías
- [x] Scripts de simulación
- [x] Tests y validación
- [x] Archivos raíz (README, LICENSE, .gitignore)
- [x] CI/CD y templates de GitHub
- [x] Assets (diagramas, fotos)
- [ ] Manuales de montaje y usuario

---

## Sesión 003

- **Fecha:** Junio 2026
- **Estado:** Completada

### Objetivo
Completar la totalidad del proyecto: código fuente funcional, scripts de simulación, tests, archivos raíz, integración continua, assets visuales y manuales de usuario.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados (17 archivos)

#### Código fuente (src/)

| Archivo | Descripción |
|---|---|
| `src/firmware/control-caudal.ino` | Sketch principal de Arduino. `setup()`: init LCD, pines, interrupción. `loop()`: lectura SP/PV, PI → PWM, LCD, serial cada 1s. |
| `src/firmware/PIController.h` | Clase `PIController` con métodos: `compute()`, `reset()`, `setGains()`, `getIntegral()`. |
| `src/firmware/PIController.cpp` | Implementación: PI discreto por Backward Euler, anti-windup por clamping con saturación condicional del integrador. |
| `src/firmware/config.h` | Constantes del sistema: pines (2, 7, 8, 9, A0), Kp=2.0, Ki=0.5, Ts=0.1s, 5880 pulsos/L, LCD 0x27. |

#### Scripts (scripts/)

| Archivo | Descripción |
|---|---|
| `scripts/matlab/identificar_fopdt.m` | Identificación de planta FOPDT a partir de respuesta al escalón. Calcula K, τ, θ gráficamente. |
| `scripts/matlab/sintonizar_ZN.m` | Cálculo de Kp y Ki por Ziegler-Nichols (lazo abierto) a partir de parámetros FOPDT. Simula lazo cerrado. |
| `scripts/python/log_datos.py` | Captura datos seriales desde Arduino y guarda en CSV. Uso: `python log_datos.py COM3 30`. |
| `scripts/python/graficar_respuesta.py` | Lee CSV y grafica SP, PV y PWM en dos paneles. |
| `scripts/simulink/modelo_lazo_control.md` | Documentación del modelo Simulink con descripción de bloques y parámetros. |

#### Tests (test/)

| Archivo | Descripción |
|---|---|
| `test/unit/test_pi_controller.cpp` | 8 tests unitarios: inicialización, error cero, error positivo, saturación superior/inferior, anti-windup, cambio de ganancias, reset. |
| `test/integration/procedimiento-validacion.md` | 4 pruebas de validación: escalón, perturbación, rango completo, anti-windup. Con tabla de registro y criterios de aceptación. |

#### Archivos raíz

| Archivo | Descripción |
|---|---|
| `README.md` | Descripción, diagrama de bloques, pinout rápido, instalación, autores. |
| `LICENSE` | Licencia MIT. |
| `.gitignore` | Reglas para Arduino (.o, .elf, build/), Python (__pycache__), MATLAB (.asv), Simulink (.slxc), VS Code, Windows. |

#### GitHub (.github/)

| Archivo | Descripción |
|---|---|
| `.github/workflows/arduino-compile.yml` | CI que compila `control-caudal.ino` con `arduino-cli` en pushes y PRs a main. |
| `.github/ISSUE_TEMPLATE/bug_report.md` | Template con secciones: descripción, pasos, comportamiento esperado/actual, hardware, datos seriales. |
| `.github/ISSUE_TEMPLATE/feature_request.md` | Template con: problema relacionado, solución propuesta, alternativas consideradas. |

#### Assets (assets/)

| Archivo | Descripción |
|---|---|
| `assets/diagrama-bloques.md` | Diagrama de bloques en sintaxis Mermaid con señales del sistema y flujo de control. |

#### Manuales (docs/)

| Archivo | Descripción |
|---|---|
| `docs/manual-montaje.md` | 13 secciones: lista de materiales, herramientas, 9 pasos detallados de montaje, diagrama ASCII, solución de problemas (6 casos). |
| `docs/manual-usuario.md` | 11 secciones: inicio, interfaz LCD, operación normal, perturbaciones, mantenimiento, solución rápida, especificaciones. |

### Archivos modificados

| Archivo | Cambio |
|---|---|
| `hardware/bom/bill-of-materials.md` | Numeración de componentes pasivos corregida (#12→#17 → #10→#15). |
| `src/firmware/config.h` | Eliminadas macros no utilizadas (`CAUDAL_MAXIMO`, `PIN_LCD_SDA`, `PIN_LCD_SCL`). |
| `test/unit/test_pi_controller.cpp` | Ruta de includes corregida. |
| `docs/structure.md` | Actualizado el árbol de directorios para reflejar el estado final del proyecto. |

### Decisiones técnicas

| Decisión | Justificación |
|---|---|
| PI con anti-windup por clamping | El integrador se satura condicionalmente usando los límites de salida menos Kp*error. Previene windup sin complejidad adicional. |
| Ts = 100 ms | La dinámica del flujo (τ ~2–5 s) permite un período de muestreo de 100 ms. Suficiente para lazo cerrado estable. |
| Serial cada 1000 ms, control cada 100 ms | Separar la salida serial del lazo de control evita que la impresión serial afecte el tiempo de muestreo. |
| Kp = 2.0, Ki = 0.5 como valores iniciales | Valores de partida conservadores. Deberán sintonizarse experimentalmente con Ziegler-Nichols. |
| LCD con librería LiquidCrystal I2C | Reduce el uso de pines a solo 2 (SDA/SCL) y simplifica el cableado. |

### Problemas encontrados

| Problema | Solución |
|---|---|
| Número de archivos del proyecto desactualizado en structure.md | Se reescribió `structure.md` con el estado final (30 archivos, tabla resumen). |
| BOM con numeración saltada | Los componentes pasivos comenzaban en #12 pero la tabla principal terminaba en #9. Corregido a secuencia continua. |
| Config redundante | `config.h` tenía macros definidas pero no referenciadas en ningún lado. Limpiadas para mantener el archivo mínimo. |
| Ruta de include en test | El test C++ hacía referencia a directorios que no existían en la estructura. Corregido a `-I../src/lib`. |

### Pendientes
- [ ] Sintonización fina de Kp y Ki tras pruebas reales.
- [ ] Capturar fotos del prototipo armado y guardarlas en `assets/fotos/`.
- [ ] Ejecutar pruebas de validación y registrar resultados en `test/integration/procedimiento-validacion.md`.
- [ ] Generar gráficos de respuesta con `graficar_respuesta.py` y guardarlos en `assets/graficos/`.
- [ ] Ajustar dirección I2C del LCD si es distinta a 0x27.

---

## Sesión 004 — Nota técnica: Corrección de escalado PI

- **Fecha:** Junio 2026
- **Estado:** Pendiente (cambios sin aplicar)

### Objetivo
Documentar el problema de escalado detectado durante la prueba del prototipo real y la solución propuesta para su implementación en el próximo montaje.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Problema detectado en prototipo real
Durante la prueba del prototipo, la bomba se activó mostrando:

| Variable | Valor | Comentario |
|---|---|---|
| SP | 0.6 L/min | SetPoint desde el potenciómetro |
| PV | ~0.04 L/min | Caudal real (0.2 con 1 decimal en LCD) |
| Error | 0.56 L/min | SP - PV |
| PWM | 150 | Salida al motor |

**Causa raíz:** El controlador PI opera en L/min pero su salida se usa directamente como PWM (0-255) sin escalar. Con KP=2.0, un error de 0.56 L/min produce solo ~1 PWM de corrección:

```
P term = KP × error = 2.0 × 0.56 ≈ 1.12 PWM
```

La bomba no se mueve con PWM 1 → el error persiste → la integral acumula durante minutos → cuando finalmente el PWM supera el umbral de arranque de la bomba, el integrador ya acumuló un valor desproporcionado (PWM 150 para un SP de 0.6 L/min).

### Solución propuesta: Escalado de salida del PI

El PI debe trabajar internamente en L/min (0 a SP_MAX) y escalar su salida a PWM al final.

| Archivo | Cambio |
|---|---|
| `src/firmware/control-caudal.ino:7` | `PIController pi(KP, KI, TS, 0.0, SP_MAX)` — límites en L/min |
| `src/firmware/control-caudal.ino:77` | `float pi_out = pi.compute(sp, pv); pwm_out = (int)((pi_out / SP_MAX) * PWM_MAX);` |
| `src/firmware/control-caudal.ino` | Añadir detección de cambio de setpoint → `pi.reset()` |
| `test/unit/test_pi_controller.cpp` | Actualizar límites de saturación de 0-255 a 0-SP_MAX |

### Verificación con Ziegler-Nichols

El script `scripts/matlab/sintonizar_ZN.m` modela la planta con ganancia K=0.02 (L/min)/PWM. Con el escalado (×42.5), la ganancia efectiva desde la perspectiva del PI es:

```
K_efectiva = 0.02 × (255/6) ≈ 0.85 (L/min) / (L/min)
```

Aplicando Ziegler-Nichols con K_efectiva:

| Parámetro | ZN teórico | Efectivo con KP=2.0, KI=0.5 |
|---|---|---|
| KP efectivo | ~2.26 | 2.0 |
| KI efectivo | ~0.50 | 0.5 |

Los valores actuales (KP=2.0, KI=0.5) están muy cerca del óptimo ZN una vez aplicado el escalado.

### Pendientes
- [x] Aplicar cambios en `src/firmware/control-caudal.ino` ← completado en Sesión 005
- [x] Actualizar `test/unit/test_pi_controller.cpp` ← completado en Sesión 005
- [ ] Probar en prototipo real y verificar respuesta
- [ ] Ajustar KP/KI finamente si es necesario

---

## Sesión 005 — Implementación de mejoras y corrección de bugs

- **Fecha:** Junio 2026
- **Estado:** Completada

### Objetivo
Implementar todas las mejoras documentadas en `sesiones/plan-mejoras.md` (Sesión 004), realizar una revisión completa del proyecto y corregir los bugs detectados durante la revisión.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos modificados

#### Firmware

| Archivo | Cambios |
|---|---|
| `src/firmware/control-caudal.ino` | 4 correcciones (ver detalle abajo) |
| `ArduinoIDEcontrol-caudal/control-caudal.ino` | Mismas 4 correcciones (copia sincronizada) |
| `test/unit/test_pi_controller.cpp` | Límites de saturación actualizados de 255 a 6.0 |

#### Documentación

| Archivo | Cambios |
|---|---|
| `docs/manual-usuario.md` | Sección 4.1 reescrita con ciclo de 3 mensajes LCD; sección 5.2 con nota del reset de integral |
| `docs/technical-documentation.md` | Fórmula del sensor corregida (F/7.5→F/98); pseudocódigo actualizado con límites en L/min y paso de escalado; diagrama LCD actualizado |
| `assets/diagrama-bloques.md` | Flujo de control actualizado (paso de escalado, reset de SP, ciclo LCD); lazo de control actualizado |
| `docs/structure.md` | Árbol de directorios actualizado con carpetas `ArduinoIDEcontrol-caudal/` y `sesiones/`; conteo corregido a 36 archivos |
| `README.md` | Nueva sección "Comportamiento del LCD" con tabla de los 3 mensajes |

#### Documentación nueva

| Archivo | Descripción |
|---|---|
| `docs/nota-tecnica-ganancias-pi.md` | Nota técnica explicando KP y KI con valores reales del sistema |

---

### Cambios en el firmware — detalle

#### 1. Corrección de escalado del PI (de plan-mejoras.md)

**Problema:** El PI usaba límites 0–255 (PWM) en lugar de 0–SP_MAX (L/min), produciendo correcciones de ~1 PWM para errores pequeños. La integral acumulaba por minutos antes de que la bomba respondiera.

**Solución aplicada:**
```cpp
// Antes:
PIController pi(KP, KI, TS, PWM_MIN, PWM_MAX);
pwm_out = (int)pi.compute(setpoint, caudal);

// Después:
PIController pi(KP, KI, TS, 0.0, SP_MAX);
float pi_out = pi.compute(setpoint, caudal);
pwm_out = (int)((pi_out / SP_MAX) * (float)PWM_MAX);
```

#### 2. Reset del integrador por cambio de setpoint (de plan-mejoras.md)

Cuando el usuario gira el potenciómetro más de 0.05 L/min, el integrador se reinicia para evitar que la acción acumulada del setpoint anterior afecte la respuesta al nuevo valor.

```cpp
if (fabs(setpoint - setpoint_anterior) > 0.05) {
    pi.reset();
    setpoint_anterior = setpoint;
}
```

#### 3. Ciclo de 3 mensajes en el LCD (de plan-mejoras.md)

El LCD 16×2 rota su contenido entre 3 mensajes cada 10 segundos usando `millis()`, sin bloquear el lazo de control:

| Tiempo | Contenido |
|---|---|
| 0–6 s | SP, PV, Error, PWM |
| 6–8 s | ADC, voltaje del potenciómetro, SP |
| 8–10 s | PWM absoluto (0-255) y porcentaje |

#### 4. Corrección del cálculo de caudal (bug detectado en revisión)

**Problema:** `calcular_caudal()` se llama cada TS=0.1 s y resetea el contador de pulsos. La fórmula original `(p * 60) / PULSOS_POR_LITRO` asume `p` = pulsos por segundo, pero `p` son pulsos en 100 ms. El caudal se leía **10 veces menor al real**.

```cpp
// Antes:
return (p * 60.0) / PULSOS_POR_LITRO;

// Después:
return (p * 60.0) / (PULSOS_POR_LITRO * TS);
```

Este bug explica parcialmente la lectura PV ≈ 0.04 L/min observada en el prototipo (debería haber sido ~0.4 L/min).

---

### Decisiones técnicas

| Decisión | Justificación |
|---|---|
| No cambiar la clase `PIController` | El bug de caudal está en la capa de lectura del sensor, no en el controlador. El PI en sí es correcto. |
| Usar `PULSOS_POR_LITRO * TS` en la fórmula | Hace explícita la dependencia del período de muestreo, facilitando ajustes futuros de TS. |
| Redacción "3 mensajes" en lugar de "3 pantallas" | Corrección semántica: es una sola pantalla LCD física que rota su contenido. |

---

### Problemas encontrados

| Problema | Causa | Solución |
|---|---|---|
| PV leía 10× por debajo del valor real | `calcular_caudal()` no dividía por TS | Corregido: `(p * 60) / (PULSOS_POR_LITRO * TS)` |
| Fórmula `Q = F/7.5` en documentación técnica | Copiada de sensor YF-S201 (sensor diferente) | Corregida a `Q = F/98` (GFS401 real) |
| Pseudocódigo con `pwm_min/max = 0/255` | No actualizado tras corrección de escalado | Actualizado a `out_min=0.0`, `out_max=SP_MAX` |

---

### Pendientes

- [ ] Probar en prototipo real con todos los bugs corregidos
- [ ] Verificar que el caudal se lee correctamente (PV debe mostrar valores entre 0.3 y 6 L/min)
- [ ] Sintonizar KP y KI experimentalmente con Ziegler-Nichols tras la prueba de escalón
- [ ] Capturar datos con `scripts/python/log_datos.py` y graficar con `graficar_respuesta.py`
- [ ] Registrar resultados en `test/integration/procedimiento-validacion.md`

---

## Sesión 006 — Sistema de versiones + firmware v2.0

- **Fecha:** Junio 2026
- **Estado:** Completada

### Objetivo
Diagnosticar las fluctuaciones bruscas observadas en la primera prueba real,
implementar las correcciones como v2.0 y establecer un sistema de versiones
que preserve el historial de firmware sin eliminar versiones anteriores.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Diagnóstico del problema (prototipo real)

| Causa | Descripción |
|-------|-------------|
| Zona muerta de la bomba | El motor no responde por debajo de un umbral de PWM. El integrador acumula hasta que la bomba arranca de golpe. |
| TS demasiado corto | Con TS=0.1 s solo se cuentan 3–10 pulsos. Un pulso de diferencia equivale a un 10–33 % de error en la lectura. |

### Archivos creados

#### Sistema de versiones (nuevo)

| Archivo | Descripción |
|---------|-------------|
| `src/versions/v1.0/control-caudal.ino` | Copia congelada del firmware original |
| `src/versions/v1.0/config.h` | Configuración original (TS=0.1, sin filtro, sin zona muerta) |
| `src/versions/v1.0/PIController.{h,cpp}` | Controlador PI original |
| `src/versions/v1.0/VERSION.md` | Descripción, estado y problema detectado de v1.0 |
| `src/versions/v2.0/control-caudal.ino` | Firmware con las 3 mejoras aplicadas |
| `src/versions/v2.0/config.h` | TS=0.5, PWM_ARRANQUE=60, ALPHA_FILTRO=0.3 |
| `src/versions/v2.0/PIController.{h,cpp}` | Sin cambios (lógica correcta) |
| `src/versions/v2.0/VERSION.md` | Descripción de mejoras y pendientes |
| `ArduinoIDEcontrol-caudal/v1.0/control-caudal/*` | Copia plana v1.0 para Arduino IDE |
| `ArduinoIDEcontrol-caudal/v2.0/control-caudal/*` | Copia plana v2.0 para Arduino IDE |

#### Documentación

| Archivo | Descripción |
|---------|-------------|
| `sesiones/plan-mejoras-v2.md` | Diagnóstico, soluciones, sistema de versiones y orden de implementación |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/config.h` | Actualizado a v2.0 (TS, PWM_ARRANQUE, ALPHA_FILTRO) |
| `src/firmware/control-caudal.ino` | Actualizado a v2.0 (filtro, zona muerta, serial con PVR) |
| `test/unit/test_pi_controller.cpp` | TS actualizado de 0.1 a 0.5; agregado Test 9 de acumulación integral |

### Mejoras implementadas en v2.0

#### 1. TS: 0.1 s → 0.5 s
```cpp
#define TS  0.5
```
La dinámica del sistema (τ ≈ 2–5 s) tolera TS = 0.5 s.
A 1 L/min: 10 pulsos (v1.0) → 49 pulsos (v2.0).

#### 2. Compensación de zona muerta
```cpp
#define PWM_ARRANQUE  60  // ajustar empíricamente

if (pi_out <= 0.0) { pwm_out = 0; }
else { pwm_out = PWM_ARRANQUE + (int)((pi_out / SP_MAX) * (PWM_MAX - PWM_ARRANQUE)); }
```

#### 3. Filtro paso bajo exponencial
```cpp
#define ALPHA_FILTRO  0.3

caudal_raw = calcular_caudal();
caudal = ALPHA_FILTRO * caudal_raw + (1.0 - ALPHA_FILTRO) * caudal;
```

### Sistema de versiones adoptado

| Regla | Descripción |
|-------|-------------|
| No se elimina ninguna versión | Las versiones son punto de rollback y referencia histórica |
| `src/firmware/` = versión activa | Siempre refleja el firmware cargado en el Arduino |
| Cada versión tiene `VERSION.md` | Describe cambios, parámetros y estado |
| Nueva versión = nuevo directorio | Nunca se sobreescribe el contenido de una versión cerrada |

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| PIController sin cambios | El bug estaba en la capa de lectura del sensor y en el escalado, no en la lógica PI |
| ALPHA_FILTRO = 0.3 como valor inicial | Conservador — suaviza sin introducir retraso excesivo |
| PWM_ARRANQUE = 60 como valor inicial | Valor típico para bombas DC de pequeño formato |
| Serial con campo PVR | Permite ver simultáneamente el caudal raw y filtrado para diagnosticar el filtro |

### Pendientes

- [ ] Medir PWM_ARRANQUE empíricamente con la bomba real
- [ ] Probar v2.0 en prototipo: verificar que el caudal es continuo y estable
- [ ] Evaluar ALPHA_FILTRO: subir a 0.5 si la respuesta se siente lenta
- [ ] Sintonizar KP y KI con datos de respuesta al escalón (Ziegler-Nichols)
- [ ] Registrar resultados en `test/integration/procedimiento-validacion.md`
- [ ] Si los resultados son buenos, cerrar v2.0 y definir si se requiere v3.0

---

## Resumen del proyecto

### Total de archivos: 49

| Categoría | Archivos | Última sesión |
|---|---|---|
| **Código fuente activo** (`src/firmware/`) | 4 | 007 |
| **Versión v1.0** (`src/versions/v1.0/`) | 5 | 006 |
| **Versión v2.0** (`src/versions/v2.0/`) | 5 | 006 |
| **Versión v3.0** (`src/versions/v3.0/`) | 5 | 007 |
| **Arduino IDE v1.0** (`ArduinoIDEcontrol-caudal/v1.0/`) | 4 | 006 |
| **Arduino IDE v2.0** (`ArduinoIDEcontrol-caudal/v2.0/`) | 4 | 006 |
| **Arduino IDE v3.0** (`ArduinoIDEcontrol-caudal/v3.0/`) | 4 | 007 |
| **Hardware** (`hardware/`) | 6 | 007 |
| **Scripts** (`scripts/`) | 5 | 003 |
| **Tests** (`test/`) | 2 | 006 |
| **Documentación** (`docs/`) | 6 | 005 |
| **Assets** (`assets/`) | 1 | 005 |
| **GitHub** (`.github/`) | 3 | 003 |
| **Raíz** | 3 | 003 |
| **Sesiones** | 4 | 007 |
| **Total** | **60** | |

### Estado del proyecto: v3.3 LISTA PARA CARGAR AL ARDUINO

v3.3 implementada con navegación manual de pantallas LCD, contador de litros
calibrado empíricamente y rango de setpoint ajustado a la capacidad real
de la bomba (0.8 L/min máximo).

---

## Sesión 007 — Firmware v3.0: sintonización de ganancias en campo

- **Fecha:** Junio 2026
- **Estado:** Completada

### Objetivo
Implementar la sintonización de KP y KI en tiempo real mediante un pulsador
y dos potenciómetros físicos, sin necesidad de reprogramar el Arduino.
Ampliar la pantalla principal del LCD a 20 segundos.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `src/versions/v3.0/config.h` | PIN_BOTON, PIN_POT_KP/KI, rangos KP/KI, DEBOUNCE_MS, LCD_T_NORMAL=20 s |
| `src/versions/v3.0/control-caudal.ino` | Máquina de estados MODO_NORMAL/AJUSTE, antirrebote, pantalla SET |
| `src/versions/v3.0/PIController.{h,cpp}` | Sin cambios respecto a v2.0 |
| `src/versions/v3.0/VERSION.md` | Descripción de mejoras de v3.0 |
| `ArduinoIDEcontrol-caudal/v3.0/control-caudal/*` | Copia plana v3.0 para Arduino IDE |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/config.h` | Actualizado a v3.0 |
| `src/firmware/control-caudal.ino` | Actualizado a v3.0 |
| `hardware/schematics/wiring-diagram.md` | Pines 3, A1, A2; diagrama ASCII actualizado; tabla detallada de pulsador y pots |
| `hardware/bom/bill-of-materials.md` | Pulsador SW1 y potenciómetros R2/R3 agregados; tabla de pines v3.0 |
| `sesiones/sesiones.md` | Sesión 007 registrada; índice y resumen actualizados |

### Hardware nuevo en v3.0

| Componente | Pin | Función |
|------------|-----|---------|
| Pulsador N.O. | Pin 3 (INPUT_PULLUP) | Alterna MODO_NORMAL ↔ MODO_AJUSTE |
| Potenciómetro KP 10 kΩ | A1 | Ajusta KP en rango 0.1–10.0 |
| Potenciómetro KI 10 kΩ | A2 | Ajusta KI en rango 0.0–5.0 |

### Mejoras de software en v3.0

#### 1. Máquina de estados (MODO_NORMAL / MODO_AJUSTE)

```
MODO_NORMAL  --[boton]-->  MODO_AJUSTE
  PI activo                  PI suspendido
  LCD: 3 pantallas (24 s)    LCD: [SET] KP / KI
  PWM actualizado            PWM congelado

             <--[boton]--   pi.setGains() + pi.reset()
```

#### 2. Antirrebote por flanco descendente

```cpp
if (estado == LOW && boton_prev == HIGH
    && (millis() - boton_t) > DEBOUNCE_MS) { ... }
```

#### 3. Pantalla principal ampliada a 20 s

```cpp
#define LCD_T_NORMAL  20000UL   // era 6000 ms en v2.0
#define LCD_T_POT      2000UL
#define LCD_T_PWM      2000UL
// Ciclo total: 24 s
```

Los tiempos son configurables directamente en `config.h`.

#### 4. Serial ampliado con KP y KI activos

```
SP:3.00,PV:2.85,PVR:3.20,E:0.15,PWM:142,KP:2.00,KI:0.50
```

Permite registrar exactamente qué ganancias se usaron en cada prueba.

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| PWM congelado en MODO_AJUSTE | La bomba mantiene el flujo mientras se ajustan ganancias, facilitando la sintonización visual |
| lcd.clear() al cambiar de modo | Evita artefactos visuales entre pantallas |
| setpoint_anterior = -1.0 al salir del ajuste | Fuerza reset del integrador en el primer ciclo tras aplicar nuevas ganancias |
| lcd_cycle_start = millis() al salir | El usuario siempre ve la pantalla principal al volver al modo normal |
| KP_MIN = 0.1 (no 0.0) | Evitar KP = 0 que desactivaría la parte proporcional completamente |

### Pendientes

- [ ] Cargar v3.0 al Arduino y verificar comportamiento del pulsador
- [x] Medir PWM_ARRANQUE empíricamente con la bomba real ← completado en Sesión 009
- [ ] Ajustar KP y KI en campo observando respuesta en el LCD
- [ ] Registrar KP/KI optimos en `src/versions/v3.0/VERSION.md` tras prueba
- [ ] Sintonizar con Ziegler-Nichols y comparar con ajuste manual

---

## Sesión 009 — Firmware v3.2 y v3.3: navegación LCD, contador litros, calibración

- **Fecha:** 23 de Junio 2026
- **Estado:** Completada

### Objetivo
Agregar navegación manual de pantallas LCD con el pulsador, implementar un
contador de litros totales y calibrar empíricamente el sensor GFS401 y la
capacidad real de la bomba.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `CLAUDE.md` | Guía del repositorio para Claude Code: comandos, arquitectura, política de versiones |
| `ArduinoIDEcontrol-caudal/diagnostico/calibrar_pwm/calibrar_pwm.ino` | Sketch de calibración: pot A0 controla PWM 0-255, muestra pulsos en LCD y serial |
| `src/versions/v3.2/config.h` | LONG_PRESS_MS=3000, sin LCD_T_*, pantallas 0-4 |
| `src/versions/v3.2/control-caudal.ino` | Navegación LCD manual, contador litros, pulsación larga/corta |
| `src/versions/v3.2/PIController.{h,cpp}` | Sin cambios respecto a v3.1 |
| `src/versions/v3.2/VERSION.md` | Descripción de cambios v3.2 |
| `ArduinoIDEcontrol-caudal/v3.2/control-caudal/*` | Copia plana v3.2 para Arduino IDE |
| `src/versions/v3.3/config.h` | PULSOS_POR_LITRO=41689, SP_MAX=0.8 |
| `src/versions/v3.3/control-caudal.ino` | Idéntico a v3.2 |
| `src/versions/v3.3/PIController.{h,cpp}` | Sin cambios |
| `src/versions/v3.3/VERSION.md` | Calibración empírica documentada |
| `ArduinoIDEcontrol-caudal/v3.3/control-caudal/*` | Copia plana v3.3 para Arduino IDE |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/config.h` | Actualizado a v3.3 (PULSOS_POR_LITRO=41689, SP_MAX=0.8) |
| `src/firmware/control-caudal.ino` | Actualizado a v3.2/v3.3 |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado con src/firmware |
| `sesiones/sesiones.md` | Sesiones 008 y 009 registradas; índice y resumen actualizados |

### Mediciones empíricas realizadas

| Medición | Resultado |
|----------|-----------|
| PWM umbral de arranque de la bomba | PWM = 53 (valor en config queda en 60, correcto) |
| Fuente de alimentación requerida | 12V (9V insuficiente para mover la bomba) |
| Capacidad real máxima de la bomba | 1 litro en 85 s = **0.706 L/min** |
| Litros mostrados por sensor en 85 s | 7.09 L (con K=5880 original) |
| Factor de calibración | 7.09 / 1.0 = 7.09 |
| **PULSOS_POR_LITRO calibrado** | **5880 × 7.09 = 41689** |

### Cambios principales en v3.2

#### Navegación LCD manual con pulsador (FASE_CONTROL)

| Acción | Resultado |
|--------|-----------|
| Pulsación corta (< 3 s) | Avanza pantalla: 0 → 1 → 2 → 3 → 0 |
| Pulsación larga (≥ 3 s) | Va a pantalla 4 (ajuste KP/KI) |
| Pulsación corta desde pantalla 4 | Aplica ganancias y vuelve a pantalla 0 |

Pantallas disponibles:

| # | Contenido |
|---|-----------|
| 0 | SP, PV, Error, PWM (principal) |
| 1 | ADC, voltaje pot, SP en L/min |
| 2 | PWM/255, porcentaje de potencia |
| 3 | Litros totales acumulados |
| 4 | Ajuste KP/KI en tiempo real |

#### Contador de litros (v3.2)

Integra el caudal filtrado en lugar de contar pulsos crudos, evitando
que el ruido eléctrico del L298N infle el conteo:

```cpp
litros_total += caudal * (TS / 60.0f);   // caudal en L/min, TS en s
```

Se reinicia al entrar a FASE_CONTROL. Visible en pantalla 3 y serial (`LT:`).

### Calibración en v3.3

```
PULSOS_POR_LITRO = 41689   // era 5880 (datasheet)
SP_MAX           = 0.8     // era 6.0 (capacidad real bomba: 0.71 L/min)
```

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Integrar caudal filtrado para litros | El ruido EMI del L298N genera pulsos espurios que inflan el conteo crudo |
| Detección pulsación en flanco de subida (FASE_CONTROL) | Permite medir duración del pulso para diferenciar corto/largo |
| LONG_PRESS_MS = 3000 ms | Tiempo suficiente para que el usuario distinga intencionalmente el ajuste |
| SP_MAX = 0.8 en lugar de 6.0 | Da resolución útil al potenciómetro en el rango real de la bomba |
| PULSOS_POR_LITRO = 41689 | Calibrado empíricamente: factor 7.09× respecto al datasheet |

### Pendientes

- [ ] Verificar que PV se estabilice cerca de 0.7 L/min con pot al máximo en v3.3
- [ ] Resintonizar KP/KI con los nuevos valores calibrados
- [ ] Registrar KP/KI óptimos tras prueba de campo

---

## Sesión 010 — Firmware v3.4: fix de contador de pulsos + revisión general

- **Fecha:** 09/07/2026
- **Estado:** Completada

### Objetivo
Revisar el estado general del proyecto (firmware activo, sincronización
dual-source, versiones congeladas, tests, CI) y corregir los problemas
detectados con mayor impacto: un bug funcional en la pantalla de ajuste
KP/KI y un workflow de CI que nunca se ejecutaba.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `src/versions/v3.4/*` | Snapshot congelado de v3.4 (control-caudal.ino, config.h, PIController.{h,cpp}, VERSION.md) |
| `ArduinoIDEcontrol-caudal/v3.4/control-caudal/*` | Copia plana v3.4 para Arduino IDE |
| `sesiones/plan-mejoras-v3.5.md` | Plan de mejoras: deuda de versionado (contaminación de v3.2, tests desactualizados) y pendientes de campo (sintonización, verificación de PV) |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/control-caudal.ino` | `verificar_boton()`: se limpia `pulsos` al entrar y al salir de la pantalla 4 (ajuste KP/KI); se resetea también `caudal_raw` al salir |
| `src/firmware/config.h` | Cabecera actualizada a v3.4 con changelog del fix; corregido el rótulo de versión (decía "v3.2" con contenido ya calibrado de v3.3) |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado con `src/firmware` (regla dual-source) |
| `.github/workflows/arduino-compile.yml` | `branches: [main]` → `branches: [master]` en `push` y `pull_request` |

### Hallazgos de la revisión general (no corregidos en esta sesión)

| Hallazgo | Detalle |
|---|---|
| **`src/versions/v3.2/config.h` contaminado** | Contiene `PULSOS_POR_LITRO=41689.0` y `SP_MAX=0.8` (valores calibrados de v3.3), pero el `VERSION.md` de v3.2 no menciona ninguna calibración — v3.2 debería conservar los valores de v3.1 (`5880.0` / `6.0`). Viola la regla de "nunca sobreescribir una versión cerrada" del `CLAUDE.md`: un rollback a v3.2 hoy entrega en realidad los parámetros de v3.3. |
| **`test/unit/test_pi_controller.cpp` desactualizado** | Usa límites `[0, 6.0]` en vez del `SP_MAX=0.8` vigente desde v3.3. No invalida la lógica de los tests (son autocontenidos), pero ya no refleja el firmware real. |

### Problema corregido: pico falso de PV al salir del ajuste KP/KI

**Causa raíz:** en la pantalla 4 (ajuste KP/KI, acceso por pulsación
larga), `loop_control()` no llama a `calcular_caudal()` — esa llamada
vive en la rama `else` que solo se ejecuta en las pantallas 0–3. Sin
embargo la ISR `contar_pulso()` sigue sumando pulsos del GFS401 durante
todo el tiempo que el usuario pasa ajustando ganancias. Al volver a
control, el reset existente (`pi.reset()`, `caudal = 0.0`,
`setpoint_anterior = -1.0`) no incluía `pulsos = 0`, así que el primer
`calcular_caudal()` dividía los pulsos acumulados durante *todo* el
ajuste entre un `TS` fijo de 0.5 s — el mismo patrón que el bug de
escalado corregido en v2.0 (pulsos de una ventana más larga divididos
por un `TS` que asume una ventana corta).

**Solución:** limpiar `pulsos` con `noInterrupts()/interrupts()` tanto
al entrar a pantalla 4 (pulsación larga) como al salir de ella
(pulsación corta desde pantalla 4). El efecto se refleja directamente
en la pantalla 0/1 del LCD y en los campos `PV`/`PVR` del serial: ya no
debe aparecer un salto de caudal justo después de aplicar nuevas
ganancias.

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Limpiar `pulsos` en ambos extremos (entrada y salida de pantalla 4) | Cubre el caso de ajustes largos sin depender de en qué momento se detecta el problema; es simétrico con el resto de transiciones de fase, que también limpian `pulsos` al cambiar de contexto |
| Promover a v3.4 en vez de editar v3.3 in-place | `src/versions/v3.3` ya estaba congelada como snapshot; editarla habría repetido el problema de contaminación detectado en v3.2 |
| No corregir la contaminación de v3.2 en esta sesión | Requiere decidir si se reescribe el snapshot (excepción a la regla de versiones cerradas) o se documenta como conocido; queda en el plan de mejoras |
| CI a `master` en vez de renombrar la rama del repo | Cambiar el nombre de la rama por defecto es una operación más disruptiva (afecta remotos, PRs abiertos); ajustar el workflow es la corrección mínima |

### Pendientes

- [ ] Cargar v3.4 al Arduino y verificar que no hay pico de PV al salir de la pantalla de ajuste
- [ ] Verificar que el workflow de CI corre correctamente en el próximo push a `master`
- [ ] Resolver la contaminación de `src/versions/v3.2/config.h` (ver plan de mejoras)
- [ ] Actualizar límites de `test/unit/test_pi_controller.cpp` a `SP_MAX` vigente (ver plan de mejoras)
- [ ] Verificar que PV se estabilice cerca de 0.7 L/min con pot al máximo (pendiente desde v3.3)
- [ ] Resintonizar KP/KI en campo con los valores calibrados (pendiente desde v3.3)

---

## Sesión 011 — Deuda técnica: corrección de v3.2 y tests desactualizados

- **Fecha:** 09/07/2026
- **Estado:** Completada (ítems A.1 y A.2 de `plan-mejoras-v3.5.md`; los ítems B quedan pendientes de campo)

### Objetivo
Ejecutar los ítems de deuda técnica del `plan-mejoras-v3.5.md` (Sesión 010) que no requieren el prototipo físico: corregir la contaminación de `src/versions/v3.2/` y actualizar los límites del test unitario del PI al `SP_MAX` vigente.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/versions/v3.2/config.h` | `PULSOS_POR_LITRO` `41689.0`→`5880.0`, `SP_MAX` `0.8`→`6.0` (valores de v3.1, pre-calibración); cabecera de comentarios corregida |
| `ArduinoIDEcontrol-caudal/v3.2/control-caudal/config.h` | Mismo cambio (espejo) |
| `src/versions/v3.2/VERSION.md` | Nota de corrección agregada explicando el error de snapshot y el arreglo |
| `test/unit/test_pi_controller.cpp` | Límites de salida `[0,6.0]`→`[0,0.8]` en los 9 tests; valores de SP/PV de entrada ajustados a rango 0–0.8 L/min; comentarios y cálculo del Test 9 recalculados |
| `sesiones/plan-mejoras-v3.5.md` | Checklist de A.1 y A.2 marcado como hecho, con nota sobre verificación manual de los tests |

### A.1 — Corrección de `src/versions/v3.2/config.h`

Se confirmó en la Sesión 010 (vía `git log`) que el archivo nació ya
contaminado con los valores calibrados de v3.3 en el mismo commit que
creó ambas versiones — no había un snapshot limpio que recuperar del
historial. Se reconstruyó manualmente con los valores de v3.1
(`PULSOS_POR_LITRO=5880.0`, `SP_MAX=6.0`), consistentes con lo que
describe el `VERSION.md` de v3.2 (que no menciona ninguna calibración).
Se documentó el motivo del cambio directamente en el `VERSION.md` de
v3.2 para que quede trazable para cualquiera que consulte ese snapshot
en el futuro.

### A.2 — Actualización de `test/unit/test_pi_controller.cpp`

Los 9 tests usaban límites `[0, 6.0]` y valores de SP/PV en ese rango,
heredados de antes de la calibración v3.3. Se cambiaron a `[0, 0.8]`
(el `SP_MAX` vigente desde v3.3) y se recalcularon a mano los valores
de entrada y las aserciones (en particular el Test 9, que verifica la
acumulación exacta del integral).

**Limitación:** este entorno no tiene un compilador de C++ disponible
(`g++`, `gcc`, `cl`, `clang++` — ninguno encontrado en `PATH`), por lo
que no se pudo compilar ni ejecutar `test_pi_controller.cpp` para
confirmar el resultado. Se verificó el resultado esperado de los 9
tests trazando a mano la lógica de `PIController::compute()` con los
nuevos valores; todos dan el resultado esperado. Queda pendiente
compilar y correr el binario en una máquina con toolchain de C++
(`g++ -o test_pi test_pi_controller.cpp ../../src/firmware/PIController.cpp -I../../src/firmware`)
para confirmarlo de forma automática.

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Corregir v3.2 in-place en vez de crear v3.2.1 | El snapshot no representa lo que corrió como v3.2; es un arreglo de un error de creación, no una nueva versión de firmware (no se tocó ningún `.ino`) |
| Documentar la corrección en el propio `VERSION.md` de v3.2 | Deja trazabilidad para quien use ese snapshot como referencia de rollback, sin depender de que consulte `sesiones.md` |
| Ajustar valores de entrada de los tests, no solo los límites del constructor | Con `SP_MAX=0.8`, dejar setpoints como `3.0` o `6.0` haría que los tests operen fuera del rango físico real, aunque el clamp los siga acotando — se prefirió que los tests reflejen escenarios realistas |

### Pendientes

- [ ] Compilar y ejecutar `test_pi_controller.cpp` en una máquina con `g++` para confirmar los 9 tests
- [ ] Verificar que PV se estabilice cerca de 0.7 L/min con pot al máximo (ítem B.1 de `plan-mejoras-v3.5.md`)
- [ ] Resintonizar KP/KI en campo con los valores calibrados (ítem B.2 de `plan-mejoras-v3.5.md`)
- [ ] Cargar v3.4 al Arduino y verificar que no hay pico de PV al salir de la pantalla de ajuste (pendiente desde Sesión 010)

---

## Sesión 012 — Investigación de ganancia derivativa (Kd) + plan v4.0

- **Fecha:** 09/07/2026
- **Estado:** Completada (investigación y plan). Construcción pendiente de aprobación.

### Objetivo
Investigar en profundidad los principios de la ganancia derivativa (Kd) y su aplicación específica a este circuito, y diseñar un plan para incorporarla como PID con un potenciómetro dedicado (pin A3) y una pantalla de ajuste en vivo, accesible mediante un gesto de doble pulsación + confirmación en el pulsador existente. Sin escribir código todavía — queda pendiente de aprobación antes de construir.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `docs/nota-tecnica-ganancia-derivativa.md` | Investigación: PID continuo, derivada sobre medición vs. error (derivative kick), filtrado de la derivada, aplicación al ruido EMI ya documentado del L298N, impacto en anti-windup, sintonización con las fórmulas Ziegler-Nichols ya presentes en `docs/technical-documentation.md` |
| `sesiones/plan-mejoras-v4.md` | Plan de diseño (no código): hardware (pot KD en A3), máquina de estados (pantallas 5 y 6, doble pulsación con ventana de 400 ms, confirmación con timeout de 10 s), cambios propuestos en `PIController` (Kd y memoria de medición previa encapsulados en la clase, anti-windup con D), decisiones abiertas para aprobación |

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Derivar sobre `caudal` (filtrado), no sobre `caudal_raw` ni sobre el error | Evita amplificar el ruido EMI ya documentado (Sesión 009) y evita el "derivative kick" al cambiar el SetPoint; ver nota técnica §3–4 |
| Pantalla de ajuste KD en vivo (PWM no se congela), a diferencia de la pantalla de KP/KI | El objetivo explícito del pedido es observar el efecto de Kd sobre la dinámica en tiempo real; además resulta más simple de implementar porque no requiere resetear nada al entrar/salir |
| `_pv_prev` (memoria para la derivada) encapsulado dentro de `PIController`, no como variable global nueva | Reutiliza automáticamente los mismos puntos donde ya se llama `pi.reset()` (incluido el fix de la Sesión 010), evitando reintroducir un bug análogo al del contador de pulsos |
| No modificar el comportamiento de la pantalla KP/KI existente | Está validado en campo desde v3.0; unificar criterios con KD sería un cambio no solicitado, se deja como posible plan futuro aparte |
| Propuesto como v4.0 (salto mayor), no v3.5 | Pasar de PI a PID es un cambio de la ley de control, coherente con cómo se usaron los saltos mayores anteriores (v1→v2→v3) para cambios estructurales |

### Pendientes

- [ ] Aprobación del usuario sobre `plan-mejoras-v4.md`, en particular los 5 puntos de la sección "Decisiones a confirmar" (retraso de la pulsación simple, `DOUBLE_PRESS_MS`, `KD_MAX` provisional, alcance v4.0 vs v3.5, no tocar KP/KI)
- [ ] Una vez aprobado: implementar cambios de hardware (pot KD en A3) y firmware (`PIController`, `control-caudal.ino`, `config.h`)
- [ ] Compilar y correr `test/unit/test_pi_controller.cpp` en una máquina con `g++` (pendiente también desde Sesión 011)
- [ ] Cargar v3.4 al Arduino y verificar el fix de pico de PV (pendiente desde Sesión 010, no bloquea el plan v4.0 pero sigue abierto)

---

## Sesión 013 — Decisiones del plan v4.0 confirmadas

- **Fecha:** 09/07/2026
- **Estado:** Completada (decisiones de diseño). Construcción sigue pendiente de confirmación de arranque.

### Objetivo
Cerrar los puntos abiertos de `plan-mejoras-v4.md`: confirmar el pin del potenciómetro KD y resolver las 5 decisiones de diseño planteadas en la Sesión 012.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `sesiones/plan-mejoras-v4.md` | Pin A3 confirmado; sección "Decisiones a confirmar" reemplazada por "Decisiones confirmadas"; §3 (máquina de estados) y §4 (controlador) rediseñadas para reflejar que la pantalla KP/KI también queda en vivo; criterios de aceptación actualizados |

### Decisiones confirmadas

1. **Pin del potenciómetro KD: A3** — verificado libre (`hardware/bom/bill-of-materials.md` ya lo marcaba como "Libre"; único analógico disponible además de A0-A2, ya que A4/A5 los usa el bus I2C del LCD).
2. Retraso de ~400 ms para detectar doble pulsación: **aceptado**.
3. `DOUBLE_PRESS_MS = 400`.
4. `KD_MAX` inicial: **2.0** (rango 0.0–2.0).
5. Numeración: **v4.0** (salto mayor).
6. **Unificar también la pantalla KP/KI a modo "en vivo"** (no solo KD, que era la propuesta original de la Sesión 012) — decisión del usuario que amplía el alcance del plan.

### Impacto de la decisión #6 (la más significativa)

Al pedir que KP/KI también quede en vivo, cambia el comportamiento de la pantalla 4 respecto a v3.0–v3.4 (ya no congela el PWM ni aplica ganancias solo al salir). Esto tuvo dos consecuencias de diseño que se documentaron en el plan:

- El reset del integrador al salir de pantalla 4 (`pi.reset()` tras `pi.setGains()`, existente desde v3.0) se retira — las ganancias se aplican de forma continua cada ciclo sin resetear nada, un patrón reconocido en control ("bumpless parameter change").
- El fix de la Sesión 010 (limpiar `pulsos` al entrar/salir de pantalla 4) se vuelve innecesario: esa ventana "congelada" que causaba el bug deja de existir si pantalla 4 corre el cálculo de control en cada ciclo igual que las demás pantallas. Se documentó como redundante (no incorrecto) para retirarlo durante la construcción de v4.0.

### Pendientes

- [x] Confirmar inicio de la construcción de v4.0 (código) ← completado en Sesión 014
- [ ] Compilar y correr `test/unit/test_pi_controller.cpp` en una máquina con `g++` (pendiente desde Sesión 011)
- [x] Cargar v3.4 al Arduino y verificar el fix de pico de PV — superado: se construyó v4.0 directamente sobre v3.4, ese fix quedó reemplazado por el diseño "en vivo" (ver Sesión 014)

---

## Sesión 014 — Construcción de v4.0: controlador PID + potenciómetro KD

- **Fecha:** 09/07/2026
- **Estado:** Completada (código escrito y revisado manualmente). Pendiente: compilar, cargar al Arduino y probar en campo.

### Objetivo
Construir el firmware v4.0 según lo aprobado en `plan-mejoras-v4.md`
(Sesiones 012–013): controlador PID con ganancia derivativa, pantalla
de ajuste KD en vivo accesible por doble pulsación + confirmación, y
la pantalla KP/KI existente convertida también a modo en vivo.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `src/versions/v4.0/*` | Snapshot congelado de v4.0 (control-caudal.ino, config.h, PIController.{h,cpp}, VERSION.md) |
| `ArduinoIDEcontrol-caudal/v4.0/control-caudal/*` | Copia plana v4.0 para Arduino IDE |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/PIController.h` / `.cpp` | Agregado `_kd`, `_pv_prev`, `setKd()`; `compute()` con término D sobre la medición filtrada; anti-windup descuenta `d_term`; `reset()` limpia `_pv_prev`; comentarios actualizados a PID |
| `src/firmware/config.h` | `PIN_POT_KD` (A3), `KD`/`KD_MIN`/`KD_MAX`, `DOUBLE_PRESS_MS`, `CONFIRM_KD_MS`; cabecera actualizada a v4.0 con changelog |
| `src/firmware/control-caudal.ino` | `leer_kd()`; `verificar_boton()` reescrita con detección de doble pulsación y pantallas 4/5/6 "cualquier pulsación sale/confirma"; `loop_control()` unificado (sin rama congelada), pantallas 4 y 6 en vivo con lectura+aplicación continua de ganancias; `loop_serial()` con campo `KD:`; mensaje de arranque del LCD corregido a "v4.0" (decía "v3.2" desde hacía varias versiones) |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado con `src/firmware` (regla dual-source) |
| `test/unit/test_pi_controller.cpp` | 5 tests nuevos (10–14): KD=0 por defecto, derivada sobre medición (sin "derivative kick"), amortiguamiento ante PV en ascenso rápido, `setKd()` sin resetear integral, `reset()` limpia `_pv_prev` |
| `hardware/schematics/wiring-diagram.md` | Pot KD en A3: diagrama, tabla de pines, sección de potenciómetros, tabla de alimentación, recomendaciones |
| `hardware/bom/bill-of-materials.md` | Componente nuevo (pot KD, R4), pines actualizados a v4.0, costo estimado actualizado |
| `docs/technical-documentation.md` | Diagrama de bloques actualizado: rama KD, controlador "PID Discreto", navegación LCD manual con pantallas 0-6 (reemplaza la descripción obsoleta del ciclo automático de 3 mensajes) |

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| `_pv_prev` encapsulado en `PIController`, no variable global en el `.ino` | `reset()` ya se llama donde hace falta (cambio de SP, entrada a FASE_CONTROL); evita reintroducir un bug análogo al de la Sesión 010 |
| `setKd()`/`setGains()` no resetean nada, se llaman cada ciclo en pantallas 4/6 | Necesario para el ajuste en vivo — resetear en cada lectura del pot rompería la observación del régimen establecido |
| Se retiró el fix de pulsos de la Sesión 010 | Quedó sin objeto: pantalla 4 ya no congela el cálculo de control, así que no hay ventana donde los pulsos se acumulen sin consumirse |
| Gesto "cualquier pulsación" (sin distinguir corta/larga) en pantallas 4, 5 y 6 | Simplifica la lógica — esas pantallas solo necesitan una acción de salida/confirmación, no navegación entre múltiples opciones |
| Mensajes LCD de pantallas 4 y 6 muestran ganancia + PV/PWM, no SP/E | Limitación de 16×2: prioriza mostrar lo necesario para "ver cómo se comporta el circuito" (el objetivo del pedido original); SP/E siguen disponibles en pantalla 0 y por serial |

### Problemas encontrados

| Problema | Solución |
|----------|----------|
| Sin compilador de C++ disponible en este entorno (`g++`, `gcc`, `cl`, `clang++` — ninguno en PATH) | Mismo problema que en la Sesión 011. Se verificó a mano, con aritmética exacta, tanto el firmware (revisión línea por línea) como los 14 tests unitarios. Ver `src/versions/v4.0/VERSION.md`, sección "Verificación realizada" |
| Mensaje de arranque del LCD decía "v3.2 Iniciando" desde hacía varias versiones (v3.3/v3.4 nunca lo habían actualizado) | Corregido a "v4.0 Iniciando" de paso, al tocar `setup()` |

### Pendientes

- [ ] Cablear el potenciómetro KD en A3 sobre el prototipo físico
- [ ] Compilar con `arduino-cli`/Arduino IDE y cargar v4.0 al Arduino
- [ ] Compilar y correr `test/unit/test_pi_controller.cpp` (14 tests) en una máquina con `g++`
- [ ] Verificar en el LCD: pulsación larga → pantalla 4 en vivo; doble pulsación → confirmar → pantalla 6 en vivo
- [ ] Confirmar que con KD=0 el comportamiento es idéntico al PI de v3.4 (regresión)
- [ ] Sintonizar KD en campo (ver `docs/nota-tecnica-ganancia-derivativa.md`, sección 5) y registrar valores óptimos
- [ ] Pendientes heredados de v3.3 (verificar PV ~0.7 L/min, resintonizar KP/KI) — siguen abiertos

---

## Sesión 015 — Firmware v4.1: confirmación también para el ajuste KP/KI

- **Fecha:** 10/07/2026
- **Estado:** Completada (construcción). Pendiente de carga/prueba en prototipo real.

### Objetivo
Ajustar el gesto de entrada al ajuste KP/KI: el usuario pidió que la
pulsación larga pase de 3 s a 5 s, y que además pida confirmación
antes de entrar (igual criterio que ya tenía KD), en vez de entrar
directo a la pantalla de ajuste.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `src/versions/v4.1/*` | Snapshot congelado de v4.1 |
| `ArduinoIDEcontrol-caudal/v4.1/control-caudal/*` | Copia plana v4.1 para Arduino IDE |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/config.h` | `LONG_PRESS_MS` 3000→5000; `CONFIRM_KPKI_MS` nuevo (10000); cabecera y comentario de pantallas actualizados (pantalla 7 nueva) |
| `src/firmware/control-caudal.ino` | Variable `confirm_kpki_timer`; `verificar_boton()` enruta la pulsación larga a pantalla 7 (antes iba directo a 4); pantalla 7 confirma hacia 4; `loop_control()` dibuja "Modo manual KP/KI? [Pulsar]" en pantalla 7 y controla su timeout de 10s; splash de arranque a "v4.1 Iniciando" |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado con `src/firmware` |

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Pantalla 7 nueva para el confirm de KP/KI, en vez de reutilizar la 5 (confirm de KD) | Cada confirmación necesita su propio timer y su propio destino al confirmar (4 vs 6); reutilizar la misma pantalla para dos flujos distintos hubiera complicado la lógica sin necesidad |
| Mismo patrón "cualquier pulsación confirma/sale" que ya usan las pantallas 4/5/6 | Consistencia de gestos en todo el firmware — el usuario no tiene que aprender una regla distinta por pantalla |
| No se tocó `PIController` | El cambio es puramente de navegación (cuándo se llega a pantalla 4), no de cómo se aplican las ganancias una vez ahí |

### Pendientes

- [ ] Cargar v4.1 al Arduino y verificar: sostener 5 s → pantalla 7 → confirmar → pantalla 4 en vivo
- [ ] Verificar que 10 s sin pulsar en pantalla 7 vuelve a pantalla 0
- [ ] Resto de pendientes heredados de v4.0 (cablear KD en A3, compilar con `arduino-cli`, correr los 14 tests, sintonizar KD en campo) siguen abiertos

---

## Sesión 016 — Firmware v4.2: LONG_PRESS_MS de 5s a 2s

- **Fecha:** 10/07/2026
- **Estado:** Completada (construcción). Pendiente de carga/prueba en prototipo real.

### Objetivo
El usuario probó (mentalmente/en la explicación) el criterio de 5 s de
la Sesión 015 y lo encontró demasiado largo. Se pidió bajarlo a 2 s.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `src/versions/v4.2/*` | Snapshot congelado de v4.2 |
| `ArduinoIDEcontrol-caudal/v4.2/control-caudal/*` | Copia plana v4.2 para Arduino IDE |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/config.h` | `LONG_PRESS_MS` 5000→2000; cabecera actualizada a v4.2 con nota del cambio |
| `ArduinoIDEcontrol-caudal/control-caudal/config.h` | Sincronizado |

### Pendientes

- [ ] Cargar v4.2 al Arduino y verificar que 2 s de pulsación sostenida activa la pantalla 7 de forma confiable, sin falsos positivos con toques cortos de navegación normal
- [ ] Resto de pendientes heredados de v4.0/v4.1 (cablear KD en A3, compilar con `arduino-cli`, correr los 14 tests, sintonizar KD en campo) siguen abiertos

---

## Sesión 017 — Sketch de diagnóstico aislado para el sensor GFS401

- **Fecha:** 10/07/2026
- **Estado:** Completada (sketch creado). Pendiente de que el usuario lo corra sobre el prototipo real.

### Objetivo
El usuario reportó que el sensor GFS401 no está generando lecturas.
Se creó un sketch de diagnóstico que prueba **solo** el sensor
(pin 2), sin bomba ni L298N de por medio, para aislar si el problema
está en el sensor/cableado o en otra parte del circuito.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `ArduinoIDEcontrol-caudal/diagnostico/test_sensor/test_sensor.ino` | Cuenta pulsos del GFS401 (pin 2, interrupción RISING). Versión inicial: solo lectura, pensada para girar el rotor a mano |

### Revisión (mismo día): la bomba se agrega al sketch

El usuario no puede mover el rotor del sensor a mano (instalación
física no lo permite) y pidió que el propio sketch encienda la bomba
para generar flujo real, mostrando en pantalla los litros por segundo
y el contador de pulsos reseteado cada 1000 ms.

**Cambios sobre `test_sensor.ino`:**
- Enciende la bomba con el mismo patrón que `diagnostico.ino` (ciclo
  5s ON / 5s OFF, PWM fijo 150, pines 7/8/9 igual que el firmware
  principal).
- La ventana de conteo de pulsos se resetea cada 1000 ms (antes ya
  era así internamente vía "Hz"; ahora se expone explícitamente como
  "Puls:" en el LCD, junto con el estado de la bomba).
- Pantalla LCD: línea 1 = pulsos de la última ventana + estado bomba
  (ON/OFF); línea 2 = caudal en **L/s** (litros por segundo, pedido
  explícito) + PWM aplicado.
- Serial ampliado con total acumulado, L/min con ambos factores
  (datasheet 5880 y calibrado 41689), y estado crudo del pin.
- Comentario de cabecera actualizado con una guía de interpretación:
  bomba ON sin pulsos → cableado/instalación; pulsos irreales y
  constantes → ruido EMI del L298N (mismo problema ya documentado en
  la Sesión 009); bomba OFF con pulsos → confirma ruido eléctrico.

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Agregar el ciclo de bomba directo a `test_sensor.ino` en vez de pedir al usuario que use `diagnostico.ino` | El usuario específicamente no puede generar flujo a mano; un sketch dedicado que combine sensor + bomba pero sin el resto de la máquina de estados es más simple de leer que el `diagnostico.ino` completo (que también reporta pots y botón) |
| Mostrar L/s en vez de (o además de) L/min en el LCD | Pedido explícito del usuario; con el caudal reducido de este sistema (~0.7 L/min máx.) L/s da una cifra igual de válida para diagnóstico rápido, aunque el serial sigue reportando L/min para comparar con el resto del proyecto |
| Mantener el ciclo ON/OFF en vez de dejar la bomba siempre encendida | Permite confirmar causalidad: si los pulsos solo aparecen durante la fase ON, el sensor sí está respondiendo al flujo real y no a ruido de fondo constante |
| No se tocó el firmware principal (`src/firmware/`) | Sigue siendo una herramienta de diagnóstico puntual, no un cambio de comportamiento del sistema |

### Pendientes

- [ ] Cargar `test_sensor.ino` al Arduino y observar unos cuantos ciclos ON/OFF completos
- [ ] Confirmar si los pulsos aparecen solo durante la fase ON de la bomba (sensor respondiendo) o también en OFF (ruido eléctrico)
- [ ] Según el resultado, decidir si el problema es de cableado/instalación hidráulica o de ruido EMI del L298N
- [ ] Una vez resuelto, retomar los pendientes de v4.x (cablear KD, compilar, sintonizar)

---

## Sesión 018 — Rollback: se eliminan v4.1 y v4.2

- **Fecha:** 10/07/2026
- **Estado:** Completada.

### Objetivo
El usuario reportó que los códigos de v4.1 y v4.2 "están corruptos"
al cargarlos en el IDE de Arduino, y pidió eliminar las versiones
posteriores a v4.0, dejando v4.0 intacta y activa.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos eliminados

| Archivo/carpeta | Motivo |
|---|---|
| `src/versions/v4.1/` | Corrupta según el usuario al cargar en Arduino IDE |
| `src/versions/v4.2/` | Ídem |
| `ArduinoIDEcontrol-caudal/v4.1/` | Ídem |
| `ArduinoIDEcontrol-caudal/v4.2/` | Ídem |

### Archivos modificados (revertidos a v4.0)

| Archivo | Cambio |
|---|---|
| `src/firmware/control-caudal.ino` | Restaurado byte a byte desde `src/versions/v4.0/control-caudal.ino` (se pierden los cambios de v4.1: pantalla 7, y de v4.2: `LONG_PRESS_MS=2000`) |
| `src/firmware/config.h` | Restaurado byte a byte desde `src/versions/v4.0/config.h` (`LONG_PRESS_MS` vuelve a 3000, sin pantalla 7 ni `CONFIRM_KPKI_MS`) |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado con el `src/firmware` restaurado |

`PIController.h`/`.cpp` no se tocaron: nunca cambiaron entre v4.0,
v4.1 y v4.2 (se verificó con `diff` antes de restaurar), así que no
hacía falta revertirlos.

### Investigación de la causa

No se pudo confirmar con certeza qué causaba la "corrupción" (este
entorno no tiene Arduino IDE ni un compilador para reproducirlo), pero
se encontró un dato relevante: `config.h` tiene caracteres no-ASCII
(el guion largo "—", Unicode U+2014) en los comentarios de cabecera de
las secciones "v4.0" y "v4.1". **Este carácter ya estaba presente en
la propia v4.0** (línea 25, "v4.0 (Julio 2026) — Controlador PID..."),
así que si fuera la causa del problema, también debería afectar a
v4.0 — pero el usuario indicó que v4.0 funciona bien. Por esa
inconsistencia, no se modificó `config.h` para quitar el guion largo;
queda como hipótesis no confirmada, no como causa establecida.

No se detectaron desbalances de llaves/paréntesis ni otra anomalía de
sintaxis obvia en la revisión manual de v4.1/v4.2 (no se pudo verificar
compilando, por la falta de `arduino-cli`/`g++` en este entorno, misma
limitación de sesiones anteriores).

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Restaurar desde el snapshot `src/versions/v4.0/` en vez de revertir manualmente los cambios de v4.1/v4.2 | Más confiable: copia exacta de un estado que el usuario confirma que funciona, en vez de tratar de deshacer cambios a mano con riesgo de dejar algo a medias |
| No modificar el guion largo en `config.h` de v4.0 | El usuario pidió dejar "la 4.0 intacta"; además la evidencia no confirma que ese carácter sea la causa real |
| No se intentó re-crear v4.1/v4.2 corregidas en esta sesión | El usuario no lo pidió — solo pidió eliminar y volver a v4.0. Si se retoma el gesto de confirmación para KP/KI, es un trabajo aparte a planificar de nuevo |

### Pendientes

- [ ] Si vuelve a pasar la "corrupción" al abrir un sketch en Arduino IDE, describir concretamente qué se ve (¿error de compilación? ¿texto ilegible en el editor? ¿el sketch no abre?) para poder diagnosticar con más precisión
- [ ] Si se quiere retomar el gesto de "confirmar antes de entrar a KP/KI" (lo que era v4.1/v4.2), replantear como un plan nuevo partiendo de v4.0
- [ ] Pendientes heredados de v4.0 siguen abiertos: cablear KD en A3, compilar con `arduino-cli`/Arduino IDE, correr los 14 tests de `test_pi_controller.cpp`, sintonizar KD en campo
- [ ] Resolver primero el problema del sensor GFS401 (Sesión 017) antes de retomar la sintonización

---

## Sesión 019 — Firmware v4.1 (nueva): diagnóstico de KD y sensor con bomba activa

- **Fecha:** 10/07/2026
- **Estado:** Completada (construcción). Pendiente de carga/prueba en prototipo real.

### Objetivo
Partiendo de la v4.0 limpia (post-rollback de la Sesión 018), construir
una nueva v4.1 que agregue la capacidad de probar el potenciómetro KD
(A3) y los pulsos del sensor GFS401 mientras la bomba está funcionando
— sin depender de que el usuario pueda mover el rotor del sensor a
mano, y sin necesitar cargar un sketch aparte.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `src/versions/v4.1/*` | Snapshot congelado de la nueva v4.1 |
| `ArduinoIDEcontrol-caudal/v4.1/control-caudal/*` | Copia plana v4.1 para Arduino IDE |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/config.h` | `DIAG_PULSOS_WINDOW_MS` nuevo (1000 ms); cabecera actualizada a v4.1; **revisado a ASCII plano** (se quitó el guion largo Unicode que tenía desde v4.0, como precaución tras el rollback) |
| `src/firmware/control-caudal.ino` | `loop_diagnostico()` amplía a 4 pantallas: la nueva pantalla 3 muestra el pot KD (A3, ADC+voltaje) y los pulsos del sensor en la última ventana de 1s, junto con el estado de la bomba (que ya ciclaba ON/OFF desde v1.0); nuevas variables `diag_pulsos_timer`/`diag_pulsos_anterior`/`diag_pulsos_seg`; splash a "v4.1 Iniciando" |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado con `src/firmware` |

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Integrar el diagnóstico de KD/sensor en `FASE_DIAGNOSTICO` del firmware real, en vez de otro sketch aparte | El pedido fue explícitamente "version 4.1" — parte del firmware versionado, no una herramienta descartable como `test_sensor.ino` (Sesión 017) |
| Calcular pulsos/seg leyendo `pulsos` sin resetearlo (delta contra una copia anterior) | `pulsos` es el contador real que usa el resto del sistema; resetearlo durante el diagnóstico podría interferir si en el futuro se usa antes de `FASE_CONTROL`. El cálculo por diferencia no lo toca |
| Reutilizar el ciclo ON/OFF de la bomba que ya existía en diagnóstico, en vez de crear uno nuevo | Ya cumplía el propósito (generar flujo real para probar el sensor); no había que duplicar lógica |
| Revisar `config.h` a ASCII plano | Precaución tras el hallazgo de la Sesión 018 (guion largo Unicode ya presente en v4.0) — no confirmado como causa, pero de bajo costo eliminarlo igual |

### Pendientes

- [ ] Cargar v4.1 al Arduino y confirmar que **abre sin problemas en Arduino IDE** (el motivo original del rollback)
- [ ] Verificar pantalla 3 de diagnóstico: A3 debe reflejar el pot KD; "Puls" debe subir en la fase ON de la bomba y caer a 0 en la fase OFF
- [ ] Si "Puls" no cae a 0 en OFF, sospechar ruido EMI del L298N (Sesión 009)
- [ ] Resto de pendientes heredados de v4.0 (correr los 14 tests de `test_pi_controller.cpp`, sintonizar KD en campo)

---

## Sesión 020 — Firmware v4.2: pantalla principal con litros + pantalla de ganancias

- **Fecha:** 10/07/2026
- **Estado:** Completada (construcción). Pendiente de carga/prueba en prototipo real.

### Objetivo
El usuario pidió reorganizar las pantallas normales: que la pantalla
principal muestre SP, PV, E y litros totales juntos, y que haya una
pantalla adicional (accesible con la navegación normal) para ver los
valores actuales de KP, KI, KD y el error, sin tener que entrar a los
modos de ajuste en vivo.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `src/versions/v4.2/*` | Snapshot congelado de v4.2 |
| `ArduinoIDEcontrol-caudal/v4.2/control-caudal/*` | Copia plana v4.2 para Arduino IDE |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/config.h` | Cabecera actualizada a v4.2; comentario de pantallas 0 y 3 actualizado |
| `src/firmware/control-caudal.ino` | Pantalla 0: `LT:` (litros) reemplaza a `PWM:` en la segunda línea; Pantalla 3: pasa de mostrar litros a mostrar KP/KI/KD/E (solo lectura); comentario de navegación de pantallas actualizado; splash a "v4.2 Iniciando" |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado |

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Reemplazar la pantalla dedicada de litros (antigua pantalla 3) en vez de agregar una pantalla nueva (pasar a 5 pantallas normales) | Litros ya queda visible en la pantalla principal (pantalla 0); mantener una pantalla aparte solo para eso hubiera sido redundante. Se interpretó "otra adicional" como "un tipo de pantalla más", no necesariamente "una posición más en el ciclo" |
| Mostrar `kp_nuevo`/`ki_nuevo`/`kd_nuevo` en la pantalla de ganancias, no leer los pots de nuevo | Esas variables ya reflejan exactamente lo último aplicado a `PIController` (se actualizan solo dentro de pantallas 4/6); leer los pots otra vez en pantalla 3 mostraría la posición actual del pot, no necesariamente la ganancia realmente aplicada si el usuario no pasó por el modo de ajuste |
| No tocar pantallas 1, 2, 4, 5, 6 ni los gestos del pulsador | Fuera del pedido; el cambio se limitó a las pantallas 0 y 3 |

### Pendientes

- [ ] Cargar al Arduino y confirmar que pantalla 0 muestra SP/PV/E/LT correctamente
- [ ] Confirmar que pantalla 3 (Ganancias) coincide con los campos KP/KI/KD del serial
- [ ] Resto de pendientes heredados (correr los 14 tests, sintonizar KD en campo, verificar diagnóstico de A3/sensor de la Sesión 019)

---

## Sesión 021 — Plan v4.3: pantalla única de Setup para KP/KI/KD

- **Fecha:** 10/07/2026
- **Estado:** Completada (plan + decisiones confirmadas). Construcción registrada en la Sesión 022.

### Objetivo
El usuario probó el sistema de ajuste de v4.0-v4.2 (dos gestos, tres
pantallas, aplicación en vivo) y no le gustó. Pidió diseñar — sin
construir todavía — una sola pantalla de Setup donde meter KP, KI y
KD a mano y aplicarlos juntos recién al confirmar con el botón.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `sesiones/plan-mejoras-v4.3.md` | Plan de diseño: por qué se descarta el sistema actual, diseño de la pantalla única de Setup (layout, gesto de entrada, comportamiento de la bomba, confirmación), qué se elimina (doble pulsación, pantallas 4/5/6), 5 decisiones abiertas para aprobación |

### Decisiones confirmadas por el usuario

| # | Decisión | Resultado |
|---|---|---|
| 1 | Umbral de pulsación larga para entrar a Setup | 2 segundos |
| 2 | Estado de la bomba durante Setup | Apagada (PWM=0) |
| 3 | Timeout en Setup sin confirmar | Sin timeout |
| 4 | Pantalla 3 "Ganancias" (solo lectura, de v4.2) | Se mantiene |
| 5 | Numeración de versión | v4.3 |

### Pendientes

- [ ] Construir v4.3 según el plan aprobado (ver Sesión 022)

---

## Sesión 022 — Firmware v4.3: pantalla única de Setup (construcción)

- **Fecha:** 10/07/2026
- **Estado:** Completada (construcción). Pendiente de carga/prueba en prototipo real.

### Objetivo
Construir v4.3 según `plan-mejoras-v4.3.md` (Sesión 021): reemplazar
el sistema de ajuste de v4.0-v4.2 por una sola pantalla de Setup.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `src/versions/v4.3/*` | Snapshot congelado de v4.3 |
| `ArduinoIDEcontrol-caudal/v4.3/control-caudal/*` | Copia plana v4.3 para Arduino IDE |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/config.h` | Se quitan `DOUBLE_PRESS_MS`, `CONFIRM_KD_MS`; `LONG_PRESS_MS` 3000→2000; cabecera y comentario de pantallas actualizados a v4.3 |
| `src/firmware/control-caudal.ino` | `verificar_boton()` simplificada a un solo gesto (pulsación larga → Setup; cualquier pulsación en Setup confirma); `loop_control()`: pantalla 4 pasa a rama "congelada" que lee los 3 pots y apaga la bomba, sin calcular PID; se eliminan los `case` de pantallas 5 y 6; splash a "v4.3 Iniciando" |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado |

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Limpiar `pulsos` al entrar y salir de Setup, igual que el fix de la Sesión 010 | Al volver a existir una pantalla congelada (Setup no llama a `calcular_caudal()` mientras la bomba está apagada), reaparece el mismo riesgo de pico falso de PV; se aplicó el fix preventivamente en vez de esperar a que se manifestara |
| `pi.reset()` al confirmar Setup | Vuelve al criterio de v3.0-v3.4: evita que el integrador arrastre algo de antes del cambio de ganancias |
| Mantener pantalla 3 "Ganancias" sin cambios | Ya estaba aprobado en el plan — es complementaria a Setup (consulta sin detener la bomba) |
| No tocar `PIController.h`/`.cpp` | El cambio es de navegación/UI, no de la ley de control — el PID (con término D) queda idéntico |

### Pendientes

- [ ] Cargar v4.3 al Arduino y verificar el flujo completo: pulsación larga (2s) → Setup → girar pots → confirmar → control retomado sin picos
- [ ] Confirmar que la navegación normal (clic corto) ya no tiene el retraso de ~400ms que tenía en v4.0-v4.2
- [ ] Resto de pendientes heredados: correr los 14 tests de `test_pi_controller.cpp`, sintonizar KP/KI/KD en campo, verificar diagnóstico de A3/sensor (Sesión 019)

---

## Sesión 023 — Firmware v4.4: debounce en el sensor de pulsos

- **Fecha:** 10/07/2026
- **Estado:** Completada (construcción). Pendiente de carga/prueba y, sobre todo, de recalibración física en el prototipo real.

### Objetivo
El usuario reportó en el prototipo real que, con SetPoint=0.7 L/min,
el PWM llegaba a saturar en el máximo (255) pero el PV se quedaba en
~0.1 L/min sin moverse — "no funciona nada". Se pidió revisar la
lógica del circuito y los valores de calibración en detalle.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Diagnóstico

Se verificó matemáticamente que `PIController::compute()` funciona
correctamente: con KP≈2, KI≈0.5 y error=0.7, la salida satura al
máximo en el primer ciclo — comportamiento esperado, no un bug. El
problema no está en el algoritmo de control, está en la medición.

Revisando `contar_pulso()` (el ISR que cuenta pulsos del GFS401), no
tenía ningún filtro de ruido — cada flanco RISING sumaba un pulso sin
protección. Cruzando esto con la calibración de la Sesión 009
(`PULSOS_POR_LITRO=41689 = 5880 × 7.09`), un factor de corrección de
7.09x es demasiado grande para ser tolerancia de fabricación del
sensor — es mucho más consistente con ruido/rebote inflando el
conteo. Dato que refuerza la sospecha: la frecuencia de PWM en el
pin 9 de un Uno es ~490 Hz (periodo ~2.04 ms), un sospechoso directo
de acoplarse como ruido eléctrico a través del L298N (ya documentado
como riesgo desde la Sesión 009).

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `src/versions/v4.4/*` | Snapshot congelado de v4.4 |
| `ArduinoIDEcontrol-caudal/v4.4/control-caudal/*` | Copia plana v4.4 para Arduino IDE |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/config.h` | `SENSOR_DEBOUNCE_US` nuevo (2000 us); nota de advertencia sobre `PULSOS_POR_LITRO` (sigue en 41689, calibrado sobre conteo ruidoso, pendiente recalibrar); cabecera actualizada a v4.4 |
| `src/firmware/control-caudal.ino` | `contar_pulso()` reescrito con debounce por `micros()`; nueva variable `ultimo_pulso_us` |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado |

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Debounce en microsegundos (`micros()`), no en milisegundos | A caudal máximo se esperan pulsos con periodo de pocos milisegundos; un debounce en `millis()` sería demasiado grosero y perdería pulsos reales |
| `SENSOR_DEBOUNCE_US = 2000` | Cubre con margen el periodo de PWM (~2.04 ms), sospechoso principal de la fuente de ruido |
| No tocar `PULSOS_POR_LITRO` en esta sesión | Corregir el conteo y recalibrar son dos pasos distintos — cambiar el valor sin datos reales nuevos sería inventar un número. Se documentó el procedimiento completo para que el usuario lo haga con el prototipo real |
| No tocar `PIController.h`/`.cpp` | Ya se verificó que el algoritmo de control no tiene ningún problema |

### Pendientes

- [ ] Cargar v4.4 al Arduino
- [ ] Repetir la prueba (SetPoint 0.7) y ver si cambia el comportamiento
- [ ] **Recalibrar `PULSOS_POR_LITRO`** con el procedimiento documentado en `src/versions/v4.4/VERSION.md` (medir 1 litro real a mano, comparar contra `LT:` del sistema, recalcular el factor) — es el paso más importante pendiente
- [ ] Resintonizar KP/KI/KD después de recalibrar (la escala del caudal medido cambia)
- [ ] Resto de pendientes heredados: correr los 14 tests de `test_pi_controller.cpp`

---

## Sesión 024 — Causa raíz confirmada: sensor sin señal. Rollback a v4.0

- **Fecha:** 10/07/2026
- **Estado:** Completada.

### Objetivo
Cerrar el diagnóstico del problema "PWM al máximo, PV sin moverse" que
venía arrastrándose desde la Sesión 023, y eliminar las versiones que
no atacaban la causa real.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Diagnóstico final — CAUSA RAÍZ CONFIRMADA

En la pantalla 3 de `FASE_DIAGNOSTICO` (bomba cicla sola ON/OFF antes
de entrar a control), el campo **"Puls" se queda en 0 (o casi 0) aun
con la bomba en ON**. Esto es concluyente:

> **El sensor GFS401 no está generando señal de pulsos en el pin 2,
> independientemente de la bomba, la calibración, el debounce, o
> cualquier otra cosa del firmware.**

Esto descarta definitivamente que el problema sea de software. Los
intentos de las Sesiones 010-023 (PID, término derivativo, pantallas
de ajuste, debounce en el ISR) fueron todos diagnósticos y
correcciones legítimas sobre el camino de señal *asumiendo* que el
sensor entregaba pulsos — pero el punto de falla real está *antes* de
que cualquier código pueda actuar: no hay señal que contar.

**Es un problema de hardware/instalación del sensor**, no de firmware.
Sospechas a revisar físicamente (no se puede diagnosticar más desde
el código):
- Continuidad de los 3 cables del sensor (rojo=5V, negro=GND,
  amarillo=señal→pin 2) con multímetro.
- Que el sensor esté efectivamente recibiendo 5V.
- Que el rotor gire libre (sin trabarse) cuando pasa agua o al girarlo
  a mano.
- Que el pin 2 del Arduino no esté dañado o mal soldado.
- Descartar el sensor en sí probando con otra unidad si hay disponible.

### Archivos eliminados

| Archivo/carpeta | Motivo |
|---|---|
| `src/versions/v4.1/`, `v4.2/`, `v4.3/`, `v4.4/` | Ninguna atacaba la causa real (hardware del sensor); el usuario pidió volver a v4.0 como base |
| `ArduinoIDEcontrol-caudal/v4.1/` … `v4.4/` | Ídem |

### Archivos modificados (revertidos a v4.0)

| Archivo | Cambio |
|---|---|
| `src/firmware/control-caudal.ino` | Restaurado byte a byte desde `src/versions/v4.0/` |
| `src/firmware/config.h` | Restaurado byte a byte desde `src/versions/v4.0/` |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado con el `src/firmware` restaurado |

`PIController.h`/`.cpp` no se tocaron: se verificó con `diff` que no
cambiaron en ninguna versión entre v4.0 y v4.4.

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Volver a v4.0 completo (no solo deshacer v4.4) | El usuario pidió explícitamente esta vez volver hasta v4.0, no solo el último paso — las pantallas de Setup (v4.1-v4.3) tampoco resuelven nada mientras el sensor no tenga señal, y simplifican el terreno para retomar cuando el hardware esté resuelto |
| No modificar nada relacionado al sensor en el firmware por ahora | Cualquier cambio de software es inútil hasta confirmar que el sensor físicamente entrega señal; seguir iterando en código sin esa confirmación desperdicia sesiones (como pasó en 010-023) |
| Mantener `test_sensor.ino` (Sesión 017) y la nota técnica/plan de KD | No son "versiones" de firmware, son herramientas y documentación que siguen siendo válidas una vez resuelto el sensor |

### Pendientes

- [ ] **Resolver el hardware del sensor primero** — sin esto, ningún cambio de firmware va a arreglar el control de caudal. Ver checklist de arriba (continuidad, alimentación, rotor libre, pin del Arduino, probar otro sensor)
- [ ] Usar `ArduinoIDEcontrol-caudal/diagnostico/test_sensor/test_sensor.ino` (Sesión 017) para aislar aún más el problema si hace falta
- [ ] Una vez confirmado que el sensor entrega pulsos reales, retomar: recalibrar `PULSOS_POR_LITRO` (procedimiento: medir 1L real, comparar contra `LT:`, `nuevo = actual × litros_mostrados/litros_reales`)
- [ ] Recién después de eso tiene sentido retomar el término derivativo (KD) y las pantallas de ajuste, si se quieren reconstruir

---

## Sesión 025 — Firmware v4.1 (nueva): base v3.4, pantallas simplificadas + PID

- **Fecha:** 10/07/2026
- **Estado:** Completada (construcción). Pendiente de carga/prueba — en particular, de confirmar primero que el sensor mide (Sesión 024).

### Objetivo
El usuario pidió retomar desde v3.4 (no desde v4.0-v4.4) con un
conjunto acotado de cambios: mantener el diagnóstico de arranque
igual salvo agregar chequeo del potenciómetro A3 y del sensor de
flujo; simplificar `FASE_CONTROL` a una pantalla principal
(SP/PV/E/Litros) y una pantalla de ganancias (KP/KI/KD) ajustable en
vivo, con la bomba reaccionando en tiempo real. Se numera como v4.1
por el cambio de ley de control (PI→PID), aunque la base sea v3.4.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados

| Archivo | Descripción |
|---------|-------------|
| `src/versions/v4.1/*` | Snapshot congelado de la nueva v4.1 (base v3.4) |
| `ArduinoIDEcontrol-caudal/v4.1/control-caudal/*` | Copia plana v4.1 para Arduino IDE |

### Archivos modificados

| Archivo | Cambio |
|---------|--------|
| `src/firmware/*` | Reemplazado por completo desde `src/versions/v3.4/` como punto de partida, luego modificado (ver detalle abajo) |
| `PIController.h`/`.cpp` | Término derivativo agregado: `_kd`, `_pv_prev`, `setKd()`, `compute()` con `d_term` sobre la medición filtrada, anti-windup actualizado, `reset()` limpia `_pv_prev` |
| `config.h` | `PIN_POT_KD` (A3), `KD`/`KD_MIN`/`KD_MAX`, `DIAG_PULSOS_WINDOW_MS`; se quita `LONG_PRESS_MS` (ya no hay pulsación larga); cabecera v4.1 con nota de base v3.4 y por qué se descartaron v4.0-v4.4 |
| `control-caudal.ino` | `leer_kd()` nueva; `verificar_boton()` simplificada a un solo gesto (pulsación corta alterna pantalla 0/1); `loop_diagnostico()` con pantalla 3 nueva (A3 + pulsos/seg + estado bomba); `loop_control()` sin pantalla congelada — ambas pantallas corren el control en vivo; pantalla 0 = Principal (SP/PV/E/Litros), pantalla 1 = Ganancias en vivo (KP/KI/KD); `loop_serial()` con campo `KD:`; splash a "v4.1 Iniciando" |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado |

### Decisiones técnicas

| Decisión | Justificación |
|----------|---------------|
| Eliminar las pantallas "Pot", "Potencia" y "Litros" separadas de v3.4 | No fueron pedidas; el usuario describió explícitamente solo dos pantallas (Principal con litros incluido, y Ganancias) |
| Pantalla de Ganancias en vivo (bomba reacciona en tiempo real), no congelada como en v3.0-v3.4 | Pedido explícito del usuario esta vez: "que la bomba se ajuste en el propio tiempo real" |
| Un solo gesto (pulsación corta) para toda la navegación, sin pulsación larga | Con solo 2 pantallas y ambas en vivo, no hace falta un "modo de ajuste" separado — cualquier pantalla ya permite ver y tocar las ganancias |
| Reutilizar el patrón de pulsos/seg de la Sesión 019/023 para la pantalla 3 de diagnóstico | Mismo criterio ya probado: leer `pulsos` por diferencia sin resetear el contador real, para no interferir con nada más |
| No tocar `PULSOS_POR_LITRO` ni agregar debounce al sensor en esta sesión | Fuera del pedido puntual del usuario; queda documentada la sospecha (Sesión 023/024) para retomar cuando corresponda |

### Pendientes

- [ ] Cargar v4.1 al Arduino y revisar primero la pantalla 3 de diagnóstico ("Puls" debe subir con la bomba en ON) — sin esto, ningún ajuste de ganancias va a servir
- [ ] Si el sensor está resuelto, probar pantalla 1 (Ganancias): confirmar que la bomba reacciona en vivo al girar KP/KI/KD
- [ ] Confirmar regresión: con KD=0 el comportamiento debe ser idéntico al PI de v3.4
- [ ] Recalibrar `PULSOS_POR_LITRO` una vez confirmado que el sensor mide bien
- [ ] Sintonizar KP/KI/KD en campo

---

## Sesión 026

- **Fecha:** 18/07/2026
- **Estado:** Completada (construcción de v4.2; pendiente de carga en hardware real)

### Objetivo
Atender la retroalimentación del profesor (Semana 13) en su parte de programación:
(1) fijar la unidad de trabajo, (2) ordenar la pantalla principal (solo SP y PV
con unidad) y (3) calibrar volumétricamente el sensor. Alcance: solo firmware;
el informe lo cubre otro compañero.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados
| Archivo | Descripción |
|---|---|
| `docs/plan-maestro-v4.2.md` | Plan maestro de mejoras v4.2 (documento de importancia) |
| `docs/manual-demo.md` | Manual de demostración para el profesor (cómo funciona + rutina de demo) |
| `src/versions/v4.2/*` | Snapshot congelado de la v4.2 |
| `ArduinoIDEcontrol-caudal/v4.2/control-caudal/*` | Copia plana v4.2 para Arduino IDE |

### Archivos modificados
| Archivo | Cambio |
|---|---|
| `src/firmware/config.h` | `UNIT` ("L/min"), `PULSOS_POR_LITRO_DEF`, constantes `CAL_*`; cabecera v4.2 |
| `src/firmware/control-caudal.ino` | `FASE_CAL` + `loop_cal()`; 4 pantallas (litros dedicadas); `factor_k` en `calcular_caudal()`; carga/guardado EEPROM en setup(); serial con `UNIT/K/CALIB` |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado con src/firmware |
| `sesiones/plan-mejoras-v4.2.md` | Plan técnico v4.2 (ya existía como plan, ahora implementado) |
| `sesiones/sesiones.md` | Esta entrada (Sesión 026) |

### Decisiones técnicas
| Decisión | Justificación |
|---|---|
| Unidad L/min | El firmware ya opera en L/min; se hace visible en LCD/serial. El ejemplo del profe en L/s era solo ilustrativo |
| Pantalla 0 solo SP/PV con unidad | El profesor vio "desordenada" la pantalla de v4.1 (SP/PV/E/Litros) |
| Litros en pantalla dedicada (1) | Pedido explícito del usuario: su propia pantalla |
| Calibración por hardware (sin serial) | Regla de usuario: toda interacción por pulsador y potenciómetros, cero comandos serial |
| Mantener 2 s en DIAGNOSTICO -> FASE_CAL | Evita ambigüedad: en CONTROL la corta solo alterna pantallas |
| A0 reutilizado como volumen en CAL | No hay pines libres; en CAL no se usa SetPoint, la etiqueta aclara que es volumen |
| K en EEPROM | Persiste entre reinicios; si no hay calibración usa 41689 (`CALIB:0`) |

### Problemas encontrados
| Problema | Solución |
|---|---|
| g++ no disponible en bash de Windows | Compilado/verificado en WSL (g++ 15.2) |
| No hay arduino-cli en el entorno | Verificación de compilación con stubs de Arduino (g++ -Wall -Wextra, EXIT=0); queda pendiente compilar/subir en hardware real |
| El factor 41689 es sospechoso (Sesión 023/024) | Resuelto parcialmente: ahora se obtiene K real por calibración volumétrica y se guarda en EEPROM |

### Verificación
- Sketch v4.2 compila limpio con g++ 15.2 + stubs Arduino (`-Wall -Wextra`, EXIT=0).
- Tests PID: 14/14 PASS (PIController sin cambios).
- `src/firmware` ≡ `ArduinoIDEcontrol-caudal/control-caudal` (diff -rq OK).
- `src/versions/v4.2` ≡ `ArduinoIDEcontrol-caudal/v4.2/control-caudal` (diff -rq OK).

### Pendientes
- [ ] Cargar v4.2 al Arduino (arduino-cli / Arduino IDE) y verificar en hardware
- [ ] Ejecutar calibración volumétrica y registrar K real
- [ ] Demo al profesor (docs/manual-demo.md): SP 0.40 L/min, PV persiguiendo SP, escalón, efecto de ganancias
- [ ] Actualizar README.md y assets/diagrama-bloques.md a v4.2

---

## Sesión 027 — Entregables para observaciones del profesor: diagrama de flujo, diagrama eléctrico, informe final y paper v2

- **Fecha:** 24/07/2026
- **Estado:** Completada (documentación). Pendiente de evidencia física de calibración y de pruebas de validación.

### Objetivo
Responder a las observaciones puntuales del profesor (Semana 13) que quedaron fuera del
alcance de la Sesión 026 (solo firmware): diagrama de flujo verificado contra el código,
diagrama eléctrico/electrónico con simbología y nomenclatura correcta, y evidencia de
calibración del sistema. Adicionalmente, construir el informe final del proyecto siguiendo
normas académicas y actualizar el paper existente a una versión 2 con los diagramas
corregidos, y preparar mensajes de difusión del repositorio para la clase.

### Participantes
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

### Archivos creados
| Archivo | Descripción |
|---|---|
| `docs/diagrama-flujo-sistema.md` / `.pdf` | Diagrama de flujo verificado línea por línea contra `control-caudal.ino` v4.2, incluida `FASE_CAL` |
| `docs/diagrama-electrico-v4.2.md` / `.pdf` | Esquemático con símbolos electrónicos reales y designadores de referencia (U1, U2, M1, S1, RV1–RV4, SW1, LCD1) |
| `docs/demostracion-calibracion-v4.2.md` | Plantilla del procedimiento de calibración volumétrica, con checklist y tablas para completar con evidencia real |
| `docs/informe-final-proyecto.md` / `.pdf` | Informe completo del proyecto: portada, hoja en blanco, índice, capítulos I–V, referencias, anexos |
| `docs/paper-llenadora-flujo-continuo-v2.md` / `.pdf` | Versión 2 del paper (formato IEEE, 2 columnas) con los diagramas corregidos y sección nueva de calibración |
| `assets/diagramas/diagrama-flujo.mmd` / `.svg` | Fuente Mermaid del diagrama de flujo y su render |
| `assets/diagramas/elec-*.svg` | Figuras del esquemático por bloques (U1, potenciómetros, sensor, pulsador, LCD, L298N+bomba) |
| `scripts/python/generar_diagrama_electrico.py` | Script (schemdraw) que genera las figuras del esquemático |

### Archivos modificados
| Archivo | Cambio |
|---|---|
| `hardware/schematics/wiring-diagram.md` | Nota al inicio con referencia cruzada al esquemático formal (`diagrama-electrico-v4.2.md`) |

### Decisiones técnicas
| Decisión | Justificación |
|---|---|
| `mermaid-cli` para el diagrama de flujo, `schemdraw` para el eléctrico, `md-to-pdf` para exportar | No había `pandoc`/LaTeX instalado; esta ruta evita instalar MiKTeX y usa herramientas ya disponibles (node, python) |
| Diagrama eléctrico por bloques con "nombres de red" en vez de un único plano con cables cruzados | Técnica estándar en esquemáticos con muchos pines (equivalente a conectores de página); más legible que forzar todo en un solo dibujo |
| Diagramas muy altos (el de flujo) se generan como página aparte a medida (`mmdc --pdfFit`) y se empalman con PyMuPDF | Insertados directo como imagen se cortaban entre páginas; como página propia del tamaño exacto del diagrama, no hay corte |
| Numeración de página estampada con PyMuPDF después de fusionar, no generada por Puppeteer antes | Insertar la página del diagrama después de generar el PDF desincronizaba la numeración horneada por Puppeteer |
| Resultados y pruebas de validación documentados como "pendiente" en vez de cifras inventadas | El firmware v4.2 no se ha cargado ni probado en hardware real (Sesión 026); no hay datos reales que reportar todavía |
| Paper v1 se conserva sin modificar; v2 es un documento nuevo | Pedido explícito del usuario: no tocar el original, crear una versión aparte |
| No incluir `Co-Authored-By: Claude` en los commits de este ni de otros proyectos del usuario | El usuario no quiere que la herramienta aparezca como coautor visible en GitHub (ver memoria de sesión) |

### Problemas encontrados
| Problema | Solución |
|---|---|
| El diagrama de flujo (imagen muy alta) se cortaba entre páginas al incrustarlo directo | Generado como página propia a medida (`mmdc --pdfFit`) y empalmado con PyMuPDF en la página correcta |
| Footer de página de Puppeteer quedaba desincronizado tras insertar la página del diagrama | Se generó el PDF sin `displayHeaderFooter`, se fusionó, y se estampó la numeración final con PyMuPDF sobre el documento ya completo |
| Margen superior de la portada del paper v2 ~0.5 cm mayor que el resto de páginas | El `<style>` quedaba como primer hijo de `<body>`; se resetearon márgenes explícitamente sobre el bloque de portada (`.titlewrap`) con `!important` |
| Un commit incluyó `Co-Authored-By: Claude`, mostrando a Claude como coautor en GitHub | Confirmado con el usuario que no debe volver a pasar; registrado en memoria persistente para todos sus proyectos |

### Verificación
- Cada PDF se renderizó página por página (PyMuPDF → PNG) y se revisó visualmente antes de darlo por bueno (sin cortes, sin texto superpuesto).
- El diagrama de flujo se contrastó línea por línea contra `src/firmware/control-caudal.ino` v4.2.
- El diagrama eléctrico se contrastó contra los pines de `config.h`.
- Se midieron los márgenes reales en píxeles del paper v2 (izq/der/abajo consistentes; arriba corregido de 70 pt a ~56–61 pt).
- `git status` limpio tras el commit; `git push` confirmado contra `origin/master`.

### Pendientes
- [ ] Cargar v4.2 al Arduino y ejecutar la calibración volumétrica real; completar `docs/demostracion-calibracion-v4.2.md` con evidencia (fotos + log serial) y exportarlo a PDF
- [ ] Ejecutar el procedimiento de validación (`test/integration/procedimiento-validacion.md`) y completar la tabla de resultados con datos reales
- [ ] Decidir si se reescribe el commit `b79e092` (quitar `Co-Authored-By: Claude`) con `amend` + `push --force`, o se deja como registro histórico
- [ ] Enviar a la clase y al profesor los mensajes de difusión del repositorio ya redactados

