# Diagrama de Bloques del Sistema

```mermaid
graph LR
    POT[Potenciómetro<br/>A0] -->|SetPoint 0-0.8 L/min| PID[Controlador PID<br/>Discreto]
    SENSOR[Sensor GFS401<br/>Pin 2 - INT0] -->|Pulsos Hall| CALC[Cálculo Caudal<br/>Q = P/K·TS]
    CALC -->|PV L/min| PID
    PID -->|PWM 0-255| L298N[Módulo L298N<br/>Puente H]
    L298N -->|PWM| BOMBA[Bomba DC 12V]
    BOMBA -->|Flujo| TUBERIA[Tubería]
    TUBERIA --> SENSOR
    PID -->|SP, PV, E, Litros, PWM| LCD[LCD 16x2 + I2C]
    PID -->|Datos seriales| PC[PC - Monitor Serial]
```

## Señales del sistema

| Señal | Tipo | Rango | Descripción |
|---|---|---|---|
| SP | Analógica (ADC) | 0.0 – 0.8 L/min | Caudal deseado vía potenciómetro A0 |
| PV | Digital (pulsos) | 0.0 – 0.8 L/min | Caudal real medido por GFS401 |
| Error | Calculada | –0.8 – 0.8 | SP − PV |
| PWM | Salida | 0 – 255 | Señal de control a la bomba |
| K | Calibrada | pulsos/L | Factor del sensor (EEPROM, por defecto 41689) |

## Flujo de control

```
Cada 500 ms (Ts):
  1. Leer ADC(A0) → SP (0–0.8 L/min)
  2. Leer contador pulsos → PV (L/min) usando K de EEPROM
  3. Si |SP - SP_anterior| > 0.05 → reset integral
  4. Calcular error = SP − PV
  5. PID: pi_out = Kp·error + Ki·Ts·Σ(error) − Kd·(PV[k]−PV[k-1])/Ts   [L/min, 0–0.8]
  6. Escalar: PWM = 60 + (pi_out / 0.8) × (255−60)
  7. analogWrite(Pin 9, PWM)
  8. Actualizar LCD (4 pantallas: Principal / Litros / Estado / Ganancias)
```

## Lazo de control

```
SP ──(+)── e(t) ──[Kp]──(+)──[Saturación 0–SP_MAX]──[Escalar]── PWM ──[Planta]── PV
       ▲                  │                                                        │
       │                  │                                                        │
       └──────────────────┴────────────────────────────────────────────────────────┘
                         [-]
                     Integrador Ki·Ts·Σ(e)
                     Derivada −Kd·(PV[k]−PV[k-1])/Ts
```

## Calibración volumétrica (FASE_CAL)

Manteniendo el pulsador 2 s en el diagnóstico se entra a calibración: la bomba
vuelca 10 s, se cuenta `P`; el usuario marca el volumen `V` en A0 y una pulsación
corta guarda `K = P / V` en EEPROM. En adelante el cálculo de PV usa ese K.

> El PID opera internamente en L/min (0–0.8). La salida se escala a PWM
> (0–255) con el factor `(255−60)/0.8` antes de enviarse a la bomba.
