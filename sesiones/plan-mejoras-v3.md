# Plan de Mejoras — v3.0

> Sintonización en tiempo real de KP y KI mediante pulsador y dos
> potenciómetros físicos, sin necesidad de reprogramar el Arduino.
> Esta sesión abarca cambios de hardware y software.

---

## 1. Descripción de la mejora

El usuario podrá ajustar las ganancias del controlador PI directamente
desde el hardware del prototipo, sin conectar el PC:

1. **Presiona el pulsador** → el sistema entra a `MODO_AJUSTE`.
2. En `MODO_AJUSTE` el LCD muestra KP y KI en tiempo real mientras
   el usuario gira los potenciómetros dedicados.
3. **Presiona el pulsador de nuevo** → el sistema sale de `MODO_AJUSTE`,
   aplica los nuevos valores con `pi.setGains()`, reinicia el integrador
   con `pi.reset()` y vuelve al lazo de control normal.

---

## 2. Hardware nuevo requerido

| Componente | Cantidad | Especificación |
|------------|----------|----------------|
| Pulsador (push button) | 1 | N.O., momentáneo, 12×12 mm |
| Potenciómetro KP | 1 | 10 kΩ lineal |
| Potenciómetro KI | 1 | 10 kΩ lineal |
| Resistencia pull-down (opcional) | — | Con `INPUT_PULLUP` no se necesita |

### Asignación de pines

| Pin Arduino | Función | Notas |
|-------------|---------|-------|
| `3` | Pulsador modo ajuste | `INPUT_PULLUP`; presionado = LOW |
| `A1` | POT_KP — ganancia proporcional | 0V → KP_MIN, 5V → KP_MAX |
| `A2` | POT_KI — ganancia integral | 0V → KI_MIN, 5V → KI_MAX |

**Pines ya en uso que no se tocan:**

| Pin | Función actual |
|-----|----------------|
| 2 | GFS401 (interrupción) |
| 9 | L298N ENA (PWM) |
| 7 / 8 | L298N IN1 / IN2 |
| A0 | POT SetPoint |
| A4 / A5 | LCD I2C (SDA / SCL) |

### Conexión del pulsador

```
Arduino Pin 3 ──┬── [PULSADOR] ── GND
                │
               (INPUT_PULLUP interno)
```

No se necesita resistencia externa. El pin lee HIGH en reposo y LOW
cuando se presiona el botón.

---

## 3. Cambios en el software

### 3.1 Nuevas constantes en `config.h`

```cpp
// ---------- PULSADOR DE AJUSTE ----------
#define PIN_BOTON       3       // pulsador modo ajuste (INPUT_PULLUP)
#define DEBOUNCE_MS     50      // antirrebote: ignorar flancos < 50 ms

// ---------- POTENCIOMETROS DE GANANCIA ----------
#define PIN_POT_KP      A1      // potenciometro para KP
#define PIN_POT_KI      A2      // potenciometro para KI

// Rangos ajustables en tiempo real
// Ampliar si la sintonizacion lo requiere
#define KP_MIN          0.1f
#define KP_MAX          10.0f
#define KI_MIN          0.0f
#define KI_MAX          5.0f
```

### 3.2 Nuevas variables globales en `control-caudal.ino`

```cpp
bool  modo_ajuste       = false;
bool  boton_prev        = HIGH;   // HIGH = no presionado (INPUT_PULLUP)
unsigned long boton_t   = 0;      // timestamp para antirrebote

float kp_nuevo          = KP;     // valor leído del pot KP
float ki_nuevo          = KI;     // valor leído del pot KI
```

### 3.3 Lógica del pulsador (antirrebote por flanco descendente)

```cpp
void verificar_boton() {
    bool estado = digitalRead(PIN_BOTON);

    // Solo actuar en flanco descendente (HIGH->LOW) y pasado DEBOUNCE_MS
    if (estado == LOW && boton_prev == HIGH
        && (millis() - boton_t) > DEBOUNCE_MS) {

        boton_t = millis();

        if (!modo_ajuste) {
            // Entrar al modo ajuste
            // Inicializar los pots con los valores actuales del PI
            // (el usuario verá el KP/KI vigente al entrar)
            modo_ajuste = true;
        } else {
            // Salir del modo ajuste: aplicar ganancias y resetear integral
            pi.setGains(kp_nuevo, ki_nuevo);
            pi.reset();
            setpoint_anterior = -1.0;  // forzar reset si SP cambió
            modo_ajuste = false;
        }
    }
    boton_prev = estado;
}
```

### 3.4 Lectura de potenciómetros de ganancia

```cpp
float leer_kp() {
    return KP_MIN + (analogRead(PIN_POT_KP) / 1023.0f) * (KP_MAX - KP_MIN);
}

float leer_ki() {
    return KI_MIN + (analogRead(PIN_POT_KI) / 1023.0f) * (KI_MAX - KI_MIN);
}
```

### 3.5 Comportamiento del lazo en MODO_AJUSTE

Durante el ajuste:
- El lazo PI **no calcula** (no se llama a `pi.compute()`).
- La bomba **mantiene el último PWM** (la llamada a `analogWrite` no se
  ejecuta, Arduino conserva el valor anterior en el pin).
- El LCD muestra la pantalla de ajuste exclusivamente.

> **Alternativa:** apagar la bomba (`analogWrite(PIN_PWM, 0)`) durante el
> ajuste si se prefiere seguridad por encima de continuidad de operación.
> Recomendación: mantener el último PWM para que el sistema siga fluyendo
> mientras el usuario ajusta, facilitando la sintonización visual.

### 3.6 Pantalla LCD en MODO_AJUSTE

El LCD 16×2 muestra:

```
┌────────────────┐
│[SET] KP:  2.50 │
│      KI:  0.75 │
└────────────────┘
```

Código de referencia:
```cpp
// Mostrar en MODO_AJUSTE (dentro del bloque if dt >= TS*1000)
if (modo_ajuste) {
    kp_nuevo = leer_kp();
    ki_nuevo = leer_ki();

    lcd.setCursor(0, 0);
    lcd.print("[SET] KP:");
    lcd.print(kp_nuevo, 2);
    lcd.print("  ");

    lcd.setCursor(0, 1);
    lcd.print("      KI:");
    lcd.print(ki_nuevo, 2);
    lcd.print("  ");
}
```

### 3.7 Modificación del `loop()` — flujo completo

```
loop():
  ├─ leer_setpoint()
  ├─ verificar_boton()          ← nuevo
  │
  └─ if (dt >= TS*1000):
       ├─ if (modo_ajuste):
       │    ├─ leer kp_nuevo y ki_nuevo de los pots
       │    └─ actualizar LCD con pantalla SET
       │
       └─ else (MODO_NORMAL):
            ├─ calcular_caudal() + filtro
            ├─ reset por cambio de SP
            ├─ pi.compute()
            ├─ escalar a PWM con zona muerta
            ├─ analogWrite()
            └─ actualizar LCD ciclo 3 mensajes
```

---

## 4. Diseño de la máquina de estados

```
              presiona botón
 ┌──────────────────────────────────────┐
 │                                      │
 ▼                                      │
MODO_NORMAL ──[botón]──► MODO_AJUSTE ──┘
  · PI activo              · PI suspendido
  · LCD: 3 mensajes        · LCD: pantalla SET
  · PWM actualizado        · PWM congelado
  · SP desde A0            · KP/KI desde A1/A2
```

---

## 5. Archivos a crear / modificar

| Archivo | Acción | Descripción del cambio |
|---------|--------|------------------------|
| `src/versions/v3.0/config.h` | Crear | Agrega PIN_BOTON, PIN_POT_KP, PIN_POT_KI, rangos KP/KI, DEBOUNCE_MS |
| `src/versions/v3.0/control-caudal.ino` | Crear | Máquina de estados + lógica de botón + pantalla SET |
| `src/versions/v3.0/PIController.{h,cpp}` | Crear | Sin cambios respecto a v2.0 |
| `src/versions/v3.0/VERSION.md` | Crear | Descripción de la versión |
| `ArduinoIDEcontrol-caudal/v3.0/control-caudal/*` | Crear | Copia plana para Arduino IDE |
| `src/firmware/config.h` | Modificar | Agregar defines nuevos |
| `src/firmware/control-caudal.ino` | Modificar | Implementar toda la lógica |
| `test/unit/test_pi_controller.cpp` | Sin cambio | El PI en sí no cambia |
| `hardware/bom/bill-of-materials.md` | Modificar | Agregar pulsador y 2 potenciómetros |
| `hardware/schematics/wiring-diagram.md` | Modificar | Agregar pines 3, A1, A2 |
| `docs/manual-usuario.md` | Modificar | Nueva sección: "Ajuste de ganancias en campo" |

---

## 6. Advertencias y consideraciones

| Tema | Consideración |
|------|---------------|
| **Ranuras del ADC** | A1 y A2 son los únicos analógicos disponibles (A0=SP, A3 libre, A4/A5=I2C). Verificar que A3 no se necesita para otra cosa. |
| **Rebote del pulsador** | `DEBOUNCE_MS = 50` funciona para la mayoría de pulsadores mecánicos. Si sigue rebotando, subir a 100. |
| **Rango de KI = 0.0** | Permitir KI = 0 convierte el controlador en P puro — útil para depuración pero puede dejar error estacionario. |
| **Guardar ganancias en EEPROM** | No implementado en v3.0. Si se desconecta el Arduino los valores vuelven a KP/KI de `config.h`. Candidato para v4.0. |
| **Conflicto A1/A2 con display adicional** | Si en el futuro se agrega otro display (no I2C), revisar pines. |

---

## 7. Orden de implementación (Sesión 007)

| Paso | Acción |
|------|--------|
| 1 | Actualizar `hardware/bom/` y `hardware/schematics/wiring-diagram.md` |
| 2 | Crear `src/versions/v3.0/config.h` con los nuevos defines |
| 3 | Crear `src/versions/v3.0/control-caudal.ino` con la máquina de estados |
| 4 | Copiar PIController sin cambios a v3.0 |
| 5 | Crear copia Arduino IDE en `ArduinoIDEcontrol-caudal/v3.0/` |
| 6 | Actualizar `src/firmware/` a v3.0 |
| 7 | Actualizar `docs/manual-usuario.md` con la nueva sección |
| 8 | Registrar Sesión 007 en `sesiones/sesiones.md` |

---

## 8. Criterios de aceptación (prueba en prototipo)

- [ ] Presionar el botón cambia el LCD a la pantalla SET sin cortar el flujo.
- [ ] Los potenciómetros de KP y KI actualizan el valor en pantalla en tiempo real.
- [ ] Al salir del modo ajuste, el PI responde con las nuevas ganancias inmediatamente.
- [ ] El antirrebote evita dobles activaciones con una sola presión del botón.
- [ ] KP = 0.1 (mínimo) produce respuesta proporcional muy lenta pero estable.
- [ ] KI = 0.0 produce un controlador P puro (error estacionario visible).
- [ ] El sistema no pierde referencias del LCD ni del lazo de control durante la transición de modo.
