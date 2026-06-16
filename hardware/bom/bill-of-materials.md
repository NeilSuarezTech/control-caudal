# Bill of Materials (BOM) — Lista de Componentes

## Sistema de Control de Caudal PI

> **v3.0** — Agrega pulsador de ajuste y dos potenciómetros para
> sintonización de KP y KI en campo sin reprogramar el Arduino.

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
| 9 | **Pulsador momentáneo** | 1 | N.O., 12×12 mm | SW1 | Alterna MODO_NORMAL/AJUSTE — **nuevo v3.0** |
| 10 | **Fuente de alimentación** | 1 | 12V DC, ≥1A | PS1 | Bomba + Arduino |
| 11 | **Protoboard** | 1 | 830 puntos | — | Prototipado |
| 12 | **Cables jumper** | 25 | M-M y M-H | — | +5 cables respecto a v2.0 |

---

### Componentes pasivos y misceláneos

| # | Componente | Cant. | Especificación | Notas |
|---|---|---|---|---|
| 13 | Capacitor electrolítico | 1 | 100 µF, 25V | Filtro fuente driver L298N |
| 14 | Diodo 1N4007 | 1 | 1A, 1000V | Flyback protección bomba |
| 15 | Cable USB A-B | 1 | — | Programación Arduino |
| 16 | Manguera 7 mm | 1 m | Silicona o PVC | Conexión hidráulica |
| 17 | Conectores rápidos | 4 | — | Uniones manguera |

---

### Herramientas

| Herramienta | Uso |
|---|---|
| Multímetro digital | Verificar continuidad y voltajes |
| Fuente de laboratorio (opcional) | Medir PWM_ARRANQUE de la bomba |
| Cautín + estaño | Soldar conexiones críticas |
| Pelacables | Preparar cables |

---

## Resumen de pines utilizados (v3.0)

| Pin | Componente | Función |
|-----|------------|---------|
| Pin 2 | GFS401 | Sensor de flujo (interrupción) |
| Pin 3 | Pulsador SW1 | Modo ajuste — **nuevo** |
| Pin 7 | L298N IN1 | Dirección bomba |
| Pin 8 | L298N IN2 | Dirección bomba |
| Pin 9 | L298N ENA | Velocidad bomba (PWM) |
| A0 | Pot. R1 | SetPoint (0–6 L/min) |
| A1 | Pot. R2 | KP en tiempo real — **nuevo** |
| A2 | Pot. R3 | KI en tiempo real — **nuevo** |
| A3 | — | Libre |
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
| Potenciómetro × 3 | $1.50 |
| Pulsador momentáneo | $0.20 |
| Fuente 12V | $5 – $10 |
| Protoboard + cables | $3 – $5 |
| Pasivos | $1 – $2 |
| **Total estimado** | **$36 – $65 USD** |

> Los componentes nuevos de v3.0 (2 potenciómetros + pulsador) agregan
> menos de $2 USD al costo total del prototipo.
