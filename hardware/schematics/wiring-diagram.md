# Diagrama de Conexiones — Sistema de Control de Caudal

> **Esquemático formal:** el diagrama con simbología electrónica real y
> designadores de referencia (U1, U2, M1, S1, RV1–RV4, SW1, LCD1) está en
> [`docs/diagrama-electrico-v4.2.md`](../../docs/diagrama-electrico-v4.2.md)
> (respuesta a la observación del profesor, Semana 13). Este archivo se
> conserva como fuente de datos/tabla de conexiones; los pines no cambiaron.

> **v3.0** — Agrega pulsador de ajuste (Pin 3) y dos potenciómetros
> para sintonización de KP (A1) y KI (A2) en campo.
>
> **v4.0** — Agrega un tercer potenciómetro para la ganancia derivativa
> KD (A3), único pin analógico libre que quedaba (A4/A5 los usa el
> bus I2C del LCD). Mismo tipo de conexión que KP/KI.

---

## Conexión general

```
                         ┌─────────────────────────────────────┐
                         │           ARDUINO UNO               │
                         │                                     │
    ┌────────────────────┤  Pin 2  [INT0] ◄── GFS401 amarillo  │
    │                    │                                     │
    │  ┌─────────────┐   │  Pin 3  ◄── [PULSADOR] ── GND       │
    │  │   GFS401    │   │                                     │
    │  │  (Sensor)   │   │  Pin 7  ──► L298N IN1               │
    │  │ Rojo  ─ 5V  │   │  Pin 8  ──► L298N IN2               │
    │  │ Negro ─ GND │   │  Pin 9  ──► L298N ENA (PWM)         │
    │  │ Amarillo ───┼───┤                                     │
    │  └─────────────┘   │  A0  ◄── Pot. SETPOINT (wiper)      │
    │                    │  A1  ◄── Pot. KP       (wiper)      │
    │                    │  A2  ◄── Pot. KI       (wiper)      │
    │                    │  A3  ◄── Pot. KD       (wiper)      │
    │                    │                                     │
    │                    │  A4 (SDA) ──► LCD I2C               │
    │                    │  A5 (SCL) ──► LCD I2C               │
    │                    │                                     │
    │                    │  5V  ──► GFS401, LCD, Pots (4x)     │
    │                    │  GND ──► GFS401, LCD, Pots, Pulsador│
    │                    │  Vin ◄── Fuente 12V (+)             │
    │                    └─────────────────────────────────────┘
    │
    └──────────────────────────────────────────────────┐
                                                       ▼
                                             ┌─────────────────┐
                                             │     L298N       │
                                             │  +12V ─ Fuente  │
                                             │  GND  ─ Común   │
                                             │  ENA  ─ Pin 9   │
                                             │  IN1  ─ Pin 7   │
                                             │  IN2  ─ Pin 8   │
                                             │  OUT1 ─┐        │
                                             │  OUT2 ─┤        │
                                             └────────┼────────┘
                                                      ▼
                                             ┌─────────────────┐
                                             │   Bomba DC 12V  │
                                             └────────┬────────┘
                                                      │
                                                      ▼
                                             ┌─────────────────┐
                                             │    GFS401       │
                                             └─────────────────┘
```

---

## Tabla de conexiones detallada

### Arduino Uno → Periféricos

| Pin Arduino | Conectado a | Modo | Nota |
|---|---|---|---|
| **Pin 2** | GFS401 — Amarillo (OUT) | INPUT | Interrupción RISING, cuenta pulsos |
| **Pin 3** | Pulsador — Terminal A | INPUT_PULLUP | Presionado = LOW; Terminal B a GND |
| **Pin 7** | L298N — IN1 | OUTPUT | Fijo en HIGH (dirección de giro) |
| **Pin 8** | L298N — IN2 | OUTPUT | Fijo en LOW (dirección de giro) |
| **Pin 9** | L298N — ENA | OUTPUT PWM | Velocidad de la bomba (0–255) |
| **A0** | Pot. SetPoint — Wiper | INPUT ANALOG | SetPoint de caudal (0–0.8 L/min, calibrado v3.3) |
| **A1** | Pot. KP — Wiper | INPUT ANALOG | Ganancia proporcional (0.1–10.0) |
| **A2** | Pot. KI — Wiper | INPUT ANALOG | Ganancia integral (0.0–5.0) |
| **A3** | Pot. KD — Wiper | INPUT ANALOG | Ganancia derivativa (0.0–2.0, v4.0) |
| **A4 (SDA)** | LCD I2C — SDA | I2C | Bus I2C |
| **A5 (SCL)** | LCD I2C — SCL | I2C | Bus I2C |
| **5V** | GFS401 VCC, LCD VCC, Pots (4×) | — | Alimentación 5V |
| **GND** | GFS401, LCD, Pots (4×), Pulsador | — | Tierra común |
| **Vin** | Fuente 12V (+) | — | Alimentación del Arduino |

### L298N → Bomba 12V

| L298N | Conexión |
|---|---|
| **+12V (Vs)** | Fuente 12V (+) |
| **GND** | GND común |
| **ENA** | Arduino Pin 9 (PWM) |
| **IN1** | Arduino Pin 7 |
| **IN2** | Arduino Pin 8 |
| **OUT1** | Bomba 12V (+) |
| **OUT2** | Bomba 12V (−) |

---

## Detalle de conexión — Pulsador (Pin 3)

```
Arduino Pin 3 ──┬── [  BTN  ] ── GND
                │
           INPUT_PULLUP
           (resistencia interna ~30 kΩ)

Estado:  Sin presionar → Pin 3 = HIGH (5V por pull-up)
         Presionado    → Pin 3 = LOW  (conectado a GND)
```

No se necesita resistencia externa. El firmware detecta el flanco
descendente (HIGH→LOW) con antirrebote de 50 ms.

---

## Detalle de conexión — Potenciómetros KP, KI y KD

Los cuatro potenciómetros (SetPoint, KP, KI y KD) se conectan de forma
idéntica; solo varía el pin de señal:

```
    5V ──── [extremo derecho]
              │
             ═══  (pista resistiva)
              │
            [wiper] ──── A0 / A1 / A2 / A3
              │
             ═══
              │
    GND ──── [extremo izquierdo]
```

| Potenciómetro | Extremo izquierdo | Wiper (centro) | Extremo derecho | Rango en firmware |
|---------------|-------------------|----------------|-----------------|-------------------|
| SetPoint | GND | A0 | 5V | 0.0 – 0.8 L/min (calibrado v3.3) |
| KP | GND | A1 | 5V | 0.1 – 10.0 |
| KI | GND | A2 | 5V | 0.0 – 5.0 |
| KD | GND | A3 | 5V | 0.0 – 2.0 (provisional, v4.0) |

---

## Fuente de alimentación

| Componente | Voltaje | Corriente estimada |
|---|---|---|
| Arduino Uno | 5V (vía Vin 7-12V) | ~50 mA |
| Sensor GFS401 | 5V | ~10 mA |
| LCD 16×2 + I2C | 5V | ~100 mA (con backlight) |
| Pot. SetPoint | 5V | ~0.5 mA |
| Pot. KP | 5V | ~0.5 mA |
| Pot. KI | 5V | ~0.5 mA |
| Pot. KD | 5V | ~0.5 mA |
| Pulsador | — | despreciable |
| Bomba DC | 12V | 300–1000 mA |
| Driver L298N | 12V | ~20 mA (lógica) |

**Total 5V:** ~163 mA (dentro del límite de Arduino)
**Total 12V:** 300–1000 mA (fuente externa)

---

## Recomendaciones de montaje

1. Usar **fuente 12V dedicada** para la bomba — no alimentarla desde el 5V del Arduino.
2. Mantener **tierra común** entre fuente, Arduino y L298N.
3. **Diodo flyback 1N4007** en paralelo a la bomba si el módulo L298N no lo incluye.
4. **Capacitor 100 µF** entre VCC y GND del L298N para filtrar picos.
5. Etiquetar los cuatro potenciómetros físicamente (SP, KP, KI, KD) para evitar confusión.
6. El pulsador puede montarse directamente en la protoboard sin resistencia.
