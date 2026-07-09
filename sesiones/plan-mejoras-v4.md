# Plan de Mejoras v4.0 — Acción Derivativa (Kd) con Ajuste en Vivo

**Proyecto:** Control de Caudal PI — Arduino Uno
**Autores:** Neil Edickson Suarez Arevalo / Jose Fabian Salas García
**Base:** v3.4 (fix de contador de pulsos en ajuste KP/KI)
**Fundamento teórico:** `docs/nota-tecnica-ganancia-derivativa.md`
**Objetivo:** Convertir el controlador PI en PID agregando la ganancia derivativa (Kd), con un potenciómetro dedicado y una pantalla de ajuste en vivo (control activo mientras se gira el pot), accesible mediante un gesto de doble pulsación + confirmación. **Además, por decisión explícita del usuario (ver §6), la pantalla de ajuste KP/KI existente pasa de "PWM congelado" a "en vivo"**, unificando el criterio con la nueva pantalla KD.

> **Este documento es un plan de diseño, no incluye código final.** El pseudocódigo que aparece abajo es ilustrativo, para fijar la lógica antes de escribirla. La construcción empieza solo cuando este plan quede aprobado.

---

## 1. Resumen del cambio

Hoy (v3.4) el sistema es un **PI**: `pi_out = Kp·error + integral`, con KP y KI ajustables en campo desde pantalla 4 (pulsación larga), con el PWM **congelado** mientras se ajustan.

v4.0 agrega el término **D**: `pid_out = Kp·error + integral + D`, con:

- Un **tercer potenciómetro (KD)** en el pin **A3** (libre, confirmado en `hardware/schematics/wiring-diagram.md` y aprobado por el usuario).
- Una **pantalla nueva de ajuste KD**, accesible mediante un gesto de doble pulsación + confirmación (distinto de la pulsación larga que ya usan KP/KI).
- **Cambio adicional aprobado:** tanto la pantalla de KD como la de KP/KI quedan **en vivo** (el control PID sigue corriendo, PWM sin congelar, mientras se gira cualquiera de los tres potenciómetros de ganancia) — el objetivo explícito es *ver* el efecto de cada ganancia sobre la respuesta del sistema en tiempo real, no solo fijar un valor a ciegas. Esto reemplaza el comportamiento "congelado" que tenía la pantalla KP/KI desde v3.0.

---

## 2. Hardware nuevo

| Componente | Pin | Función |
|---|---|---|
| Potenciómetro KD 10 kΩ | A3 | Ajusta Kd en rango `KD_MIN`–`KD_MAX` |

Wiring idéntico a los pots existentes (KP en A1, KI en A2): terminal izquierda a GND, terminal derecha a 5V, wiper (terminal central) a A3.

```
            [wiper] ──── A3
              │
      GND ────┴──── 5V
       (potenciometro KD, 10k)
```

**Archivos de hardware a actualizar durante la construcción** (no en este plan):
- `hardware/schematics/wiring-diagram.md` — agregar fila A3 y diagrama
- `hardware/bom/bill-of-materials.md` — agregar el potenciómetro KD

---

## 3. Máquina de estados — pantallas y gestos

Pantallas actuales en `FASE_CONTROL` (v3.4): `0` Principal, `1` Pot, `2` Potencia, `3` Litros, `4` Ajuste KP/KI (pulsación larga, PWM congelado).

Pantallas en v4.0 (con la decisión de unificar KP/KI a modo vivo):

| # | Pantalla | Cómo se llega | PWM / control |
|---|---|---|---|
| 4 | Ajuste KP/KI | Pulsación larga (≥3s) desde pantallas 0–3 — **gesto sin cambios** | **Vivo** (cambia desde v3.x: antes congelaba el PWM) |
| 5 | Confirmar ajuste KD | Doble pulsación corta desde pantallas 0–3 | Vivo (sigue controlando de fondo) |
| 6 | Ajuste KD | Una pulsación (cualquiera) estando en pantalla 5 | Vivo |

```
Pantallas 0-3 (normal)
   │  pulsacion corta           → avanza 0→1→2→3→0   (accion diferida, ver §3.1)
   │  pulsacion larga (>=3s)    → pantalla 4 (ajuste KP/KI, EN VIVO)      [gesto sin cambios, comportamiento interno si]
   │  doble pulsacion corta     → pantalla 5 (confirmar ajuste KD)
   │
   ▼
Pantalla 4 "Ajuste KP/KI" (EN VIVO)
   │  pots A1/A2 → KP/KI aplicados cada TS, sin resetear integral/derivada
   │  pulsacion corta           → vuelve a pantalla 0 (KP/KI quedan aplicados, no hace falta "confirmar salida")

Pantalla 5 "Activar ajuste KD?"
   │  cualquier pulsacion       → pantalla 6
   │  10 s sin pulsar           → vuelve a pantalla 0 (timeout, igual criterio que FASE_CONFIRMAR)
   ▼
Pantalla 6 "Ajuste KD" (EN VIVO)
   │  pot A3 → Kd aplicado cada TS, sin resetear integral/derivada
   │  pulsacion corta           → vuelve a pantalla 0 (Kd queda aplicado, no hace falta "confirmar salida")
```

### 3.1 Por qué la pulsación corta se retrasa

Para distinguir "una pulsación" de "el primer toque de una doble pulsación", hay que esperar una ventana corta (`DOUBLE_PRESS_MS = 400 ms`, aprobado en §6) antes de ejecutar la acción de pulsación simple (avanzar pantalla). Esto introduce un retraso perceptible pero pequeño al navegar pantallas 0→1→2→3 con toques individuales. Es el mismo mecanismo que usa cualquier UI con "doble clic" (cámaras de celular, mouse).

### 3.2 Por qué las tres pantallas de ganancia quedan "en vivo" (KP/KI + KD)

Decisión del usuario (§6): unificar el criterio para las tres ganancias, no solo KD. Esto cambia el comportamiento de la pantalla KP/KI respecto a v3.0–v3.4 (antes congelaba el PWM y aplicaba los valores recién al salir). Con las tres en vivo:

- Se puede *observar* el efecto de cada ganancia mientras se ajusta, incluida la interacción entre ellas (por ejemplo, ver cómo un Kp más alto exige más o menos Kd para el mismo amortiguamiento) — más útil pedagógicamente que ajustar a ciegas y recién ver el resultado al salir.
- Simplifica el código: ninguna pantalla de ajuste necesita ya un caso especial de "congelado" en `loop_control()`, ni un bloque de "aplicar y resetear al salir" en `verificar_boton()`. Las tres pantallas de ajuste (4, 6) funcionan con el mismo patrón: leer el pot correspondiente, aplicar la ganancia cada ciclo TS sin resetear nada, mostrar SP/PV/E/PWM en pantalla.
- **Implica retirar el reset del integrador al salir de pantalla 4** que existía desde v3.0 (`pi.reset()` tras `pi.setGains(...)` en la salida de pantalla 4). Ya no aplica: al no haber una `congelación` que reiniciar, y al actualizarse las ganancias de forma continua, resetear el integrador en cada lectura del pot rompería la observación en vivo (se vería siempre el arranque del controlador). Ver anti-windup en §4.1 — esto es una práctica reconocida ("bumpless parameter change"): cambiar Kp/Ki en caliente sin resetear el integrador es seguro porque el clamp de anti-windup se recalcula con las ganancias vigentes en cada ciclo.
- **Consecuencia sobre el fix de la Sesión 010:** ese fix limpiaba `pulsos` al entrar/salir de pantalla 4 porque, al estar congelada, `calcular_caudal()` no se llamaba durante el ajuste. Con pantalla 4 en vivo, `calcular_caudal()` se llama en cada ciclo TS igual que en las pantallas 0–3, así que esa ventana "congelada" deja de existir — el fix de la Sesión 010 se vuelve innecesario (no incorrecto, solo redundante). Se puede retirar ese bloque de limpieza al implementar v4.0, documentándolo como tal en el `VERSION.md`.

---

## 4. Cambios de diseño en el controlador (`PIController` → PID)

### 4.1 Nuevo estado interno: memoria de la medición anterior

En vez de una variable global `caudal_anterior` en el `.ino`, la derivada se calcula **dentro de la clase**, agregando `_kd` y `_pv_prev` como miembros privados — mismo patrón que ya usa `_out_prev`. Con las pantallas 4 y 6 en vivo (§3.2), `calcular_caudal()` corre en todos los ciclos sin excepción, así que `_pv_prev` nunca queda "viejo" por una ventana congelada — el escenario que causó el bug de la Sesión 010 directamente no puede volver a ocurrir. `reset()` solo hace falta llamarlo donde ya se llama hoy: transición a `FASE_CONTROL` y cambio de SetPoint (`pi.reset()` cuando `|ΔSP| > 0.05`); agregar `_pv_prev = 0.0` ahí es simplemente por coherencia con `_integral`, no porque haga falta para evitar un pico.

```cpp
// Pseudocodigo ilustrativo — PIController.h
float compute(float setpoint, float measurement);   // firma sin cambios
void  setKd(float kd);                               // NUEVO: actualiza Kd sin resetear integral/derivada
void  reset();                                        // ahora tambien pone _pv_prev = 0.0

private:
    float _kd;
    float _pv_prev;
```

```cpp
// Pseudocodigo ilustrativo — PIController.cpp, dentro de compute()
float d_term = -_kd * (measurement - _pv_prev) / _ts;
_pv_prev = measurement;

float out = _kp * error + _integral + d_term;
out = clamp(out, _out_min, _out_max);

// Anti-windup: el clamp del integral ahora tambien descuenta d_term
_integral = clamp(_integral,
                   _out_min - _kp * error - d_term,
                   _out_max - _kp * error - d_term);
```

`setGains(kp, ki)` (ya existente) **cambia de uso**: antes se llamaba una sola vez al salir de pantalla 4, seguida de `pi.reset()`; ahora se llama **cada ciclo TS mientras se está en pantalla 4**, igual que `setKd()`, sin resetear nada. `setKd(kd)` es la función nueva análoga, llamada cada ciclo TS mientras se está en pantalla 6. Ninguna de las dos resetea integral/derivada — si lo hicieran, no se podría observar el comportamiento en vivo (se vería siempre el "arranque" del controlador y nunca el régimen establecido).

### 4.2 Cambios en `control-caudal.ino` (alto nivel, sin código final)

- `verificar_boton()`: agregar detección de doble pulsación (pseudocódigo en §3.1) y manejo de pantallas 5 y 6. El bloque de salida de pantalla 4 se simplifica: ya no llama `pi.setGains(...)` ni `pi.reset()` ahí (eso ahora pasa cada ciclo dentro de `loop_control()`), solo vuelve a pantalla 0.
- `loop_control()`: se elimina la rama especial `if (lcd_pantalla == 4) { ... } else { ... }` que saltaba el cálculo de control. En v4.0, **todas** las pantallas (0–6) ejecutan `calcular_caudal()` + `pid.compute()` + `analogWrite()` cada ciclo TS; lo único que cambia por pantalla es qué se dibuja en el LCD y qué pot adicional se lee:
  - Pantalla 4: además llama `pi.setGains(leer_kp(), leer_ki())` cada ciclo, y dibuja una vista compacta con las ganancias y la respuesta (ver abajo).
  - Pantalla 5: solo dibuja el prompt de confirmación (el control sigue de fondo con las ganancias vigentes).
  - Pantalla 6: además llama `pi.setKd(leer_kd())` cada ciclo, y dibuja una vista compacta análoga a la de pantalla 4.
- **Diseño de pantalla compacta para 4 y 6** (LCD 16×2, sin espacio para SP+PV+E+PWM+ganancias a la vez):
  ```
  Pantalla 4:              Pantalla 6:
  KP:2.35 KI:0.62          KD:0.40  PV:0.68
  PV:0.68     PWM:187      E:0.02      PWM:187
  ```
  Prioriza mostrar la ganancia que se está tocando junto con PV y PWM (la respuesta), que es lo que hace falta para "ver cómo se comporta el circuito" — se sacrifica mostrar SP y E explícitos en pantalla 4 (siguen disponibles en pantalla 0 y por serial).
- `leer_kd()`: nueva función análoga a `leer_kp()`/`leer_ki()`.
- `loop_serial()`: agregar campo `KD:` (y opcionalmente `D:` con el valor instantáneo del término derivativo, útil para depurar en el log). `SP`, `PV`, `E`, `PWM`, `KP`, `KI` ya se envían siempre, independientemente de la pantalla activa — no se pierde información por consultar el serial en vez del LCD.

### 4.3 Cambios en `config.h`

```cpp
#define PIN_POT_KD        A3

#define KD_MIN             0.0f
#define KD_MAX             2.0f     // provisional — ver §6, se ajusta empiricamente

#define DOUBLE_PRESS_MS     400UL   // ventana para detectar doble pulsacion
#define CONFIRM_KD_MS     10000UL   // timeout en pantalla 5 antes de volver a pantalla 0
```

---

## 5. Archivos a crear / modificar (cuando se apruebe el plan)

| Archivo | Acción |
|---|---|
| `src/firmware/config.h` | Constantes nuevas (§4.3) |
| `src/firmware/control-caudal.ino` | Doble pulsación, pantallas 5/6, `leer_kd()`, serial `KD:` |
| `src/firmware/PIController.h` / `.cpp` | `_kd`, `_pv_prev`, `setKd()`, `compute()` con término D, anti-windup actualizado |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado (regla dual-source) |
| `test/unit/test_pi_controller.cpp` | Tests nuevos para D: derivada sobre medición (no error), anti-windup con D, `setKd()` sin resetear integral |
| `hardware/schematics/wiring-diagram.md` | Pin A3, diagrama actualizado |
| `hardware/bom/bill-of-materials.md` | Potenciómetro KD |
| `docs/technical-documentation.md` | Diagrama de bloques con rama D; ya tiene las fórmulas ZN con Kd (Sesión 003), falta la referencia al circuito real |
| `src/versions/v4.0/*` | Snapshot congelado al cerrar la versión |
| `ArduinoIDEcontrol-caudal/v4.0/control-caudal/*` | Copia plana v4.0 |
| `src/versions/v4.0/VERSION.md` | Parámetros activos, Kd inicial, hallazgos de sintonización |
| `sesiones/sesiones.md` | Sesión de implementación |

---

## 6. Decisiones — confirmadas por el usuario (Sesión 013)

| # | Decisión | Resultado |
|---|---|---|
| 1 | Retraso de ~400 ms en pulsación simple para poder detectar el doble clic (§3.1) | **Aceptado** |
| 2 | `DOUBLE_PRESS_MS` | **400 ms** |
| 3 | `KD_MAX` inicial | **2.0** (rango `0.0–2.0`, conservador, ajustable empíricamente igual que `PWM_ARRANQUE`/`ALPHA_FILTRO`) |
| 4 | Numeración de versión | **v4.0** (salto mayor, cambio de ley de control PI→PID) |
| 5 | ¿Unificar también KP/KI a modo "en vivo"? | **Sí** — la pantalla de ajuste KP/KI deja de congelar el PWM (ver §3.2 para el rediseño resultante) |

Con esto no quedan puntos abiertos de diseño: el plan está listo para pasar a construcción en cuanto se confirme el arranque.

---

## 7. Criterios de aceptación

- [ ] Doble pulsación corta desde pantallas 0–3 lleva a pantalla 5 ("Activar ajuste KD?")
- [ ] Una pulsación en pantalla 5 lleva a pantalla 6; 10 s sin pulsar vuelve a pantalla 0
- [ ] En pantalla 4, girar los pots A1/A2 cambia KP/KI visiblemente en pantalla y el PWM/bomba reaccionan en vivo (sin congelar) — **cambia respecto a v3.4**
- [ ] En pantalla 6, girar el pot A3 cambia Kd visiblemente en pantalla y el PWM/bomba reaccionan en vivo
- [ ] Salir de pantalla 4 o 6 con una pulsación corta vuelve a pantalla 0 sin picos ni saltos de PV (ya no debería hacer falta el fix de la Sesión 010, ver §3.2)
- [ ] Con Kd = 0, el comportamiento es idéntico al PI de v3.4 salvo por el modo en vivo de la pantalla KP/KI (regresión — el control en sí no debe cambiar si Kd está en cero)
- [ ] Al provocar una perturbación (obstrucción parcial) con Kd > 0, se observa menor sobreimpulso/oscilación que con Kd = 0
- [ ] Subir Kd demasiado produce un PWM visiblemente errático (confirma que el término D es sensible al ruido, tal como anticipa la nota técnica) sin que el sistema se vuelva inestable de forma peligrosa
- [ ] Cambiar KP/KI/KD en vivo mientras el sistema controla no genera saltos bruscos de PWM (el anti-windup se recalcula correctamente con las ganancias vigentes en cada ciclo)
- [ ] `test/unit/test_pi_controller.cpp` actualizado y (idealmente) corrido en una máquina con `g++` — pendiente desde la Sesión 011 por falta de compilador en este entorno
- [ ] KP/KI/Kd finales encontrados en pruebas de campo, registrados en `src/versions/v4.0/VERSION.md`

---

## 8. Notas técnicas

- El fundamento matemático completo (por qué D se deriva sobre la medición y no el error, filtrado, anti-windup con D, sintonización Ziegler-Nichols con Kd) está en `docs/nota-tecnica-ganancia-derivativa.md` — este plan solo cubre el "cómo" en hardware/firmware.
- El controlador seguirá derivando sobre `caudal` (ya filtrado con `ALPHA_FILTRO`), no sobre `caudal_raw` — es la decisión de diseño central para no amplificar el ruido EMI ya documentado del L298N (Sesión 009).
- Este plan no incluye persistencia de Kd en EEPROM (se pierde al reiniciar, igual que KP/KI hoy) — el potenciómetro físico mantiene su posición entre encendidos, así que el valor se recupera solo si el usuario entra de nuevo a pantalla 6, igual que ya ocurre con KP/KI.

---

*Plan creado: Sesión 012. Decisiones de diseño confirmadas por el usuario: Sesión 013 (ver §6). La construcción (código) empieza cuando se confirme el arranque.*
