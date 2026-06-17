# Plan de Mejoras v3.1 — Diagnóstico Integrado al Arranque

**Proyecto:** Control de Caudal PI — Arduino Uno  
**Autores:** Neil Edickson Suarez Arevalo / Jose Fabian Salas García  
**Base:** v3.0 (confirmada funcionando)  
**Objetivo:** Integrar una fase de diagnóstico de hardware al inicio del firmware, con una secuencia de confirmación antes de iniciar el control de flujo.

---

## Problema que resuelve

En v3.0 el sistema arranca directamente en control de flujo sin verificar el hardware. Si hay un pot desconectado, el sensor sin señal o el pulsador sin respuesta, el usuario no lo sabe hasta que el sistema falla. v3.1 agrega una fase de diagnóstico guiada al inicio.

---

## Máquina de Estados v3.1

```
[ARRANQUE]
    |
    v
[FASE_DIAGNOSTICO] ──── pulsador presionado ────> [FASE_BTN_OK]
  Muestra en LCD:                                   Muestra: "PULSADOR OK"
  - Pot A0, A1, A2                                  Se queda 3 segundos
  - Estado pulsador                                      |
  - Pulsos sensor                                        | 3 s automático
  - Bomba: ON/OFF cada 5 s                               v
                                               [FASE_CONFIRMAR]
                                                 "Iniciar control?"
                                                 "[Presionar pulsador]"
                                                      |          |
                                           pulsador   |          | sin pulsar
                                           presionado |          | (espera indefinida)
                                                      v          v
                                               [FASE_CONTROL]  [FASE_ESPERA]
                                               Control PI       Bomba OFF
                                               normal v3.0      "En espera..."
                                                                    |
                                                           pulsador presionado
                                                                    |
                                                                    v
                                                           [FASE_CONFIRMAR]
```

---

## Descripción de cada fase

### FASE_DIAGNOSTICO
- **Duración:** indefinida hasta que el usuario presione el pulsador
- **LCD rota 3 pantallas** cada 3 segundos:
  - Pantalla 0: `A0:XXXX V.VVV` / `A1:XXXX V.VVV`
  - Pantalla 1: `A2:XXXX V.VVV` / `BTN:libre` o `BTN:PRESIONADO`
  - Pantalla 2: `BOMBA:ON t:Xs` / `PWM:150/255`
- **Bomba:** alterna ON (PWM=150) / OFF cada 5 s para probar la salida
- **Pulsador:** al detectar flanco descendente → avanza a FASE_BTN_OK

### FASE_BTN_OK
- **Duración:** 3 segundos exactos (temporizador automático)
- **Bomba:** se detiene (PWM=0) — fin del test de salida
- **LCD fija:**
  ```
  *** PULSADOR  ***
       O K !!      
  ```
- Sin interacción del usuario en esta fase
- Al cumplir 3 s → avanza automáticamente a FASE_CONFIRMAR

### FASE_CONFIRMAR
- **Duración:** indefinida hasta acción del usuario
- **LCD fija:**
  ```
  Iniciar control?
  [Pulsar para si]
  ```
- **Bomba:** apagada
- Si el usuario presiona el pulsador → avanza a FASE_CONTROL
- Si no hace nada → permanece en esta pantalla indefinidamente
  - Nota: si no actúa en 30 s → pasa automáticamente a FASE_ESPERA (opcional, ver notas)

### FASE_ESPERA
- **Duración:** indefinida
- **LCD fija:**
  ```
  Sistema en espera
  [Pulsar p/iniciar]
  ```
- **Bomba:** apagada (PWM=0)
- **Control PI:** suspendido
- Al presionar el pulsador → regresa a FASE_CONFIRMAR

### FASE_CONTROL
- Comportamiento idéntico a v3.0 completo:
  - Control PI activo
  - LCD ciclo 20s + 2s + 2s
  - Pulsador abre MODO_AJUSTE (KP/KI)
  - Serial report cada 1 s

---

## Cambios en el código

### 1. Nuevo enum de estados (reemplaza `bool modo_ajuste`)

```cpp
typedef enum {
    FASE_DIAGNOSTICO,
    FASE_BTN_OK,
    FASE_CONFIRMAR,
    FASE_ESPERA,
    FASE_CONTROL
} EstadoSistema;

EstadoSistema estado = FASE_DIAGNOSTICO;
```

### 2. Variables nuevas necesarias

```cpp
unsigned long fase_timer     = 0;  // temporizador para FASE_BTN_OK (3 s)
// Reutilizar variables del diagnostico.ino:
//   pump_timer, lcd_screen, lcd_screen_prev, lcd_screen_timer, lcd_draw_timer
```

### 3. Lógica del pulsador — adaptar `verificar_boton()`

La función debe actuar diferente según el estado actual:

| Estado actual | Al presionar pulsador |
|---|---|
| FASE_DIAGNOSTICO | → FASE_BTN_OK, parar bomba, guardar timestamp |
| FASE_BTN_OK | ignorar (transición automática) |
| FASE_CONFIRMAR | → FASE_CONTROL |
| FASE_ESPERA | → FASE_CONFIRMAR |
| FASE_CONTROL (modo normal) | → MODO_AJUSTE (comportamiento v3.0) |
| FASE_CONTROL (modo ajuste) | → aplicar ganancias, volver a modo normal |

### 4. Estructura del loop()

```cpp
void loop() {
    verificar_boton();

    switch (estado) {
        case FASE_DIAGNOSTICO: loop_diagnostico(); break;
        case FASE_BTN_OK:      loop_btn_ok();      break;
        case FASE_CONFIRMAR:   loop_confirmar();   break;
        case FASE_ESPERA:      loop_espera();      break;
        case FASE_CONTROL:     loop_control();     break;
    }

    loop_serial();  // reporte serial siempre activo
}
```

### 5. config.h — constantes nuevas

```cpp
#define DIAG_PUMP_CYCLE_MS   5000UL  // ciclo bomba en diagnostico
#define DIAG_PUMP_PWM        150     // PWM fijo durante diagnostico
#define DIAG_SCREEN_MS       3000UL  // rotacion pantallas diagnostico
#define DIAG_DRAW_MS          300UL  // refresco LCD diagnostico
#define BTN_OK_MS            3000UL  // duracion pantalla "PULSADOR OK"
```

---

## Archivos a crear / modificar

| Archivo | Acción |
|---|---|
| `src/firmware/config.h` | Agregar constantes DIAG_* y BTN_OK_MS |
| `src/firmware/control-caudal.ino` | Refactorizar con enum + switch/case |
| `src/firmware/PIController.h/.cpp` | Sin cambios |
| `src/versions/v3.1/` | Copia congelada al terminar |
| `ArduinoIDEcontrol-caudal/v3.1/control-caudal/` | Copia plana para Arduino IDE |
| `sesiones/sesiones.md` | Agregar sesión de implementación |

---

## Criterios de aceptación

- [ ] Al encender: aparece "DIAGNOSTICO v3.1" y las 3 pantallas rotan
- [ ] La bomba arranca y para sola cada 5 s durante el diagnóstico
- [ ] Al presionar el pulsador: aparece "PULSADOR OK!!" y la bomba se detiene
- [ ] A los 3 s: aparece "Iniciar control? / [Pulsar para si]"
- [ ] Al presionar: arranca el control PI (pantalla `SP:X.X PV:X.X`)
- [ ] Sin presionar: pasa a "Sistema en espera"
- [ ] Desde espera, presionar vuelve a la pantalla de confirmación
- [ ] El MODO_AJUSTE (KP/KI) sigue funcionando dentro de FASE_CONTROL

---

## Notas técnicas

- La `bool modo_ajuste` de v3.0 se absorbe dentro del enum — cuando `estado == FASE_CONTROL` el pulsador activa el sub-estado de ajuste
- El diagnóstico reutiliza la lógica del sketch `diagnostico.ino` ya probado
- Se puede agregar un timeout de 30 s en FASE_CONFIRMAR para auto-pasar a FASE_ESPERA (opcional, decidir al implementar)
- El `caudal`, `pulsos` y el PI se resetean al entrar a FASE_CONTROL

---

*Plan creado: sesión 008 — pendiente de ejecución*
