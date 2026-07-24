<style>
img { max-width: 100%; page-break-inside: avoid; }
h3 { page-break-inside: avoid; }
table { page-break-inside: avoid; }
</style>

# Diagrama Eléctrico y Electrónico — Control de Caudal (v4.2)

**Proyecto:** Sistema Inteligente de Control de Caudal (PI/PID) — Arduino Uno
**Asignatura:** Teoría Moderna de Control — Universidad Santiago Mariño
**Autores:** Neil Edickson Suarez Arevalo / Jose Fabian Salas García
**Documento para:** respuesta a la observación del profesor sobre el diagrama eléctrico/electrónico (Semana 13)

---

## 1. Propósito de este documento

El profesor observó que debía **realizarse correctamente el diagrama eléctrico y electrónico del
sistema, con simbología y nomenclatura correcta**. El diagrama previo del proyecto
(`hardware/schematics/wiring-diagram.md`) usa cajas de texto y arte ASCII, sin símbolos reales de
componentes ni designadores de referencia.

Este documento presenta el esquemático construido con **símbolos electrónicos estándar**
(resistencia variable con cursor para los potenciómetros, símbolo de motor, tierra, fuente,
cajas de circuito integrado con pines rotulados) y **designadores de referencia** (`U1`, `U2`,
`M1`, `S1`, `RV1`–`RV4`, `SW1`, `LCD1`), consistentes con los datos ya verificados contra
`src/firmware/config.h`.

**Convención de dibujo:** por la cantidad de pines del Arduino, el esquema se presenta en
**bloques con nombres de red** (net labels: p. ej. `→ U2.IN1`) en vez de un único plano con
decenas de cables cruzados — la misma técnica que usan los esquemáticos multi-hoja. La
correspondencia exacta entre cada nombre de red y el pin físico está en la tabla de conexiones
(§4).

---

## 2. Lista de designadores de referencia

| Designador | Componente | Descripción |
|---|---|---|
| **U1** | Arduino Uno (ATmega328P) | Controlador principal |
| **U2** | L298N | Puente H, driver de la bomba |
| **M1** | Bomba DC 12V | Actuador (~300–800 mA) |
| **S1** | GFS401 | Sensor de flujo Hall (0.3–6 L/min, 5880 pulsos/L) |
| **RV1** | Potenciómetro 10 kΩ | SetPoint (caudal deseado) → A0 |
| **RV2** | Potenciómetro 10 kΩ | Ganancia KP → A1 |
| **RV3** | Potenciómetro 10 kΩ | Ganancia KI → A2 |
| **RV4** | Potenciómetro 10 kΩ | Ganancia KD → A3 |
| **SW1** | Pulsador | Navegación de fases y pantallas (D3, `INPUT_PULLUP`) |
| **LCD1** | LCD 16×2 + módulo I2C | Interfaz de usuario (dirección 0x27) |

---

## 3. Esquemático por bloques

### 3.1 U1 — Arduino Uno (pinout central)

![U1 Arduino Uno](../assets/diagramas/elec-u1-arduino.svg)

### 3.2 RV1–RV4 — Potenciómetros (SetPoint, KP, KI, KD)

![Potenciómetros](../assets/diagramas/elec-potenciometros.svg)

### 3.3 S1 — Sensor de flujo GFS401

![Sensor GFS401](../assets/diagramas/elec-sensor-gfs401.svg)

### 3.4 SW1 — Pulsador de navegación

![Pulsador](../assets/diagramas/elec-pulsador.svg)

No se necesita resistencia externa: el firmware usa `INPUT_PULLUP` (resistencia interna
~30 kΩ) sobre el pin D3.

### 3.5 LCD1 — Pantalla LCD 16×2 con módulo I2C

![LCD I2C](../assets/diagramas/elec-lcd-i2c.svg)

### 3.6 U2 — Puente H L298N y M1 — Bomba DC

![L298N y bomba](../assets/diagramas/elec-l298n-bomba.svg)

`IN1=HIGH, IN2=LOW` fijos en firmware (un solo sentido de giro); la velocidad se controla
exclusivamente con PWM en `ENA`.

---

## 4. Tabla de conexiones (verificada contra `config.h`)

| Pin Arduino (U1) | Conectado a | Modo | Nota |
|---|---|---|---|
| **D2** | S1.OUT (amarillo) | INPUT, interrupción RISING | Cuenta de pulsos del sensor |
| **D3** | SW1 | INPUT_PULLUP | Antirrebote 50 ms (`DEBOUNCE_MS`) en firmware |
| **D7** | U2.IN1 | OUTPUT | Fijo en HIGH |
| **D8** | U2.IN2 | OUTPUT | Fijo en LOW |
| **D9** | U2.ENA | OUTPUT PWM | Velocidad de la bomba (0–255) |
| **A0** | RV1.tap (SetPoint) | INPUT ANALOG | 0.0–0.8 L/min (`SP_MAX`) |
| **A1** | RV2.tap (KP) | INPUT ANALOG | 0.1–10.0 |
| **A2** | RV3.tap (KI) | INPUT ANALOG | 0.0–5.0 |
| **A3** | RV4.tap (KD) | INPUT ANALOG | 0.0–2.0 |
| **A4 (SDA)** | LCD1.SDA | I2C | Bus I2C compartido |
| **A5 (SCL)** | LCD1.SCL | I2C | Bus I2C compartido |
| **5V** | S1.VCC, LCD1.VCC, RV1–RV4 (extremo +) | — | Alimentación lógica |
| **GND** | S1.GND, LCD1.GND, RV1–RV4 (extremo −), SW1, U2.GND | — | Tierra común |
| **Vin** | Fuente 12V (+) | — | Alimentación del Arduino (7–12V) |

### U2 (L298N) → M1 (Bomba)

| L298N | Conexión |
|---|---|
| **+12V (Vs)** | Fuente 12V (+) |
| **GND** | Tierra común |
| **ENA** | U1.D9 (PWM) |
| **IN1** | U1.D7 |
| **IN2** | U1.D8 |
| **OUT1** | M1 (+) |
| **OUT2** | M1 (−) |

---

## 5. Alimentación

| Componente | Voltaje | Corriente estimada |
|---|---|---|
| U1 Arduino Uno | 5V (vía Vin 7–12V) | ~50 mA |
| S1 GFS401 | 5V | ~10 mA |
| LCD1 (16×2 + I2C) | 5V | ~100 mA (con backlight) |
| RV1–RV4 (c/u) | 5V | ~0.5 mA |
| M1 Bomba DC | 12V | 300–1000 mA |
| U2 L298N (lógica) | 12V | ~20 mA |

**Total 5V:** ~163 mA (dentro del límite del regulador del Arduino).
**Total 12V:** 300–1000 mA (fuente externa dedicada).

---

## 6. Recomendaciones de montaje

1. Usar **fuente 12V dedicada** para la bomba — no alimentarla desde el 5V del Arduino.
2. Mantener **tierra común** entre fuente, U1 y U2.
3. **Diodo flyback 1N4007** en paralelo a M1 si el módulo U2 no lo incluye.
4. **Capacitor 100 µF** entre +12V y GND cerca de U2 para filtrar picos.
5. Etiquetar físicamente RV1–RV4 (SP, KP, KI, KD) para evitar confusión durante la demo.

---

## 7. Relación con documentación previa

Este documento es el esquemático formal que responde a la observación del profesor. Los datos
de conexión provienen de `hardware/schematics/wiring-diagram.md` y `hardware/schematics/l298n-module.md`
(verificados contra `src/firmware/config.h`, sin cambios de pines). `wiring-diagram.md` se
mantiene como referencia de datos/tabla; este documento agrega la representación gráfica formal
con simbología y designadores.

---

*Documento generado como respuesta directa a la observación del profesor sobre simbología y
nomenclatura correcta del diagrama eléctrico/electrónico.*
