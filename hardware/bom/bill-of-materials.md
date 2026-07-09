# Bill of Materials (BOM) — Lista de Componentes

## Sistema de Control de Caudal PI

> **v3.0** — Agrega pulsador de ajuste y dos potenciómetros para
> sintonización de KP y KI en campo sin reprogramar el Arduino.
>
> **v4.0** — Agrega un tercer potenciómetro para la ganancia derivativa
> KD (controlador pasa de PI a PID), usando el pin A3 (único analógico
> libre que quedaba).

---

### Componentes principales

| # | Componente | Cant. | Especificación | Ref. | Notas |
|---|---|---|---|---|---|
| 1 | **Arduino Uno R3** | 1 | ATmega328P | U1 | Microcontrolador principal |
| 2 | **Sensor de flujo GFS401** | 1 | 0.3–6 L/min, Hall, 5V, 5880 p/L | S1 | Equivalente YF-S401 |
| 3 | **Bomba DC 12V** | 1 | 12V, ~300–800 mA | M1 | Sumergible o diafragma |
| 4 | **Módulo Puente H L298N** | 1 | 2A por canal | U2 | Control PWM bomba |
| 5 | **LCD 16×2 + I2C** | 1 | HD44780 + PCF8574, dir. 0x27 | LCD1 | Mostrar SP, PV, KP, KI |
| 6 | **Potenciómetro SetPoint** | 1 | 10 kΩ lineal | R1 | Caudal deseado (A0) |
| 7 | **Potenciómetro KP** | 1 | 10 kΩ lineal | R2 | Ganancia proporcional (A1) — **nuevo v3.0** |
| 8 | **Potenciómetro KI** | 1 | 10 kΩ lineal | R3 | Ganancia integral (A2) — **nuevo v3.0** |
| 9 | **Potenciómetro KD** | 1 | 10 kΩ lineal | R4 | Ganancia derivativa (A3) — **nuevo v4.0** |
| 10 | **Pulsador momentáneo** | 1 | N.O., 12×12 mm | SW1 | Navegación LCD / doble pulsación ajuste KD | 
| 11 | **Fuente de alimentación** | 1 | 12V DC, ≥1A | PS1 | Bomba + Arduino |
| 12 | **Protoboard** | 1 | 830 puntos | — | Prototipado |
| 13 | **Cables jumper** | 26 | M-M y M-H | — | +1 cable respecto a v3.0 (pot KD) |

---

### Componentes pasivos y misceláneos

| # | Componente | Cant. | Especificación | Notas |
|---|---|---|---|---|
| 14 | Capacitor electrolítico | 1 | 100 µF, 25V | Filtro fuente driver L298N |
| 15 | Diodo 1N4007 | 1 | 1A, 1000V | Flyback protección bomba |
| 16 | Cable USB A-B | 1 | — | Programación Arduino |
| 17 | Manguera 7 mm | 1 m | Silicona o PVC | Conexión hidráulica |
| 18 | Conectores rápidos | 4 | — | Uniones manguera |

---

### Herramientas

| Herramienta | Uso |
|---|---|
| Multímetro digital | Verificar continuidad y voltajes |
| Fuente de laboratorio (opcional) | Medir PWM_ARRANQUE de la bomba |
| Cautín + estaño | Soldar conexiones críticas |
| Pelacables | Preparar cables |

---

## Resumen de pines utilizados (v4.0)

| Pin | Componente | Función |
|-----|------------|---------|
| Pin 2 | GFS401 | Sensor de flujo (interrupción) |
| Pin 3 | Pulsador SW1 | Navegación LCD / ajuste KP,KI,KD |
| Pin 7 | L298N IN1 | Dirección bomba |
| Pin 8 | L298N IN2 | Dirección bomba |
| Pin 9 | L298N ENA | Velocidad bomba (PWM) |
| A0 | Pot. R1 | SetPoint (0–0.8 L/min, calibrado v3.3) |
| A1 | Pot. R2 | KP en tiempo real |
| A2 | Pot. R3 | KI en tiempo real |
| A3 | Pot. R4 | KD en tiempo real — **nuevo v4.0** |
| A4 | LCD SDA | Bus I2C |
| A5 | LCD SCL | Bus I2C |

---

## Costo estimado

| Componente | Precio (USD) |
|---|---|
| Arduino Uno R3 | $8 – $12 |
| Sensor GFS401 | $3 – $6 |
| Bomba DC 12V | $5 – $15 |
| Driver L298N | $3 – $5 |
| LCD 16×2 + I2C | $5 – $8 |
| Potenciómetro × 4 | $2.00 |
| Pulsador momentáneo | $0.20 |
| Fuente 12V | $5 – $10 |
| Protoboard + cables | $3 – $5 |
| Pasivos | $1 – $2 |
| **Total estimado** | **$36.50 – $65.50 USD** |

> Los componentes nuevos de v3.0 (2 potenciómetros + pulsador) agregan
> menos de $2 USD al costo total del prototipo. El potenciómetro KD de
> v4.0 agrega ~$0.50 USD adicionales.
