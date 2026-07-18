# Sistema Inteligente de Control de Caudal

Controlador **PID digital en lazo cerrado** para regular el flujo de agua mediante una bomba DC y sensor **GFS401**, implementado en **Arduino Uno**. Unidad de trabajo: **L/min**.

## Diagrama de bloques

```
SetPoint ──▶ [PID Discreto] ──▶ PWM ──▶ [L298N] ──▶ [Bomba 12V] ──▶ Flujo
   ▲                                                                  │
   └────────────────────── [GFS401] ◄─────────────────────────────────┘
```

## Hardware

| Componente | Especificación |
|---|---|
| Arduino Uno R3 | ATmega328P |
| Sensor GFS401 | 0.3–6 L/min, Hall, 5880 pulsos/L |
| Bomba DC | 12V, ~300–800 mA |
| Puente H L298N | Driver PWM, 2A por canal |
| LCD 16×2 + I2C | Dirección 0x27 |
| Potenciómetro | 10 kΩ, SetPoint (A0), KP (A1), KI (A2), KD (A3) |

## Pinout rápido

| Arduino | Conexión |
|---|---|
| Pin 2 | GFS401 señal (interrupción RISING) |
| Pin 9 | L298N ENA (PWM) |
| Pin 7 | L298N IN1 |
| Pin 8 | L298N IN2 |
| A0 | Potenciómetro (SetPoint / Volumen en calibración) |
| A1 | Potenciómetro KP |
| A2 | Potenciómetro KI |
| A3 | Potenciómetro KD |
| A4 (SDA) | LCD I2C |
| A5 (SCL) | LCD I2C |

## Comportamiento del LCD (v4.2)

En `FASE_CONTROL` hay 4 pantallas que alternan con una pulsación corta del
pulsador:

| Pantalla | Contenido |
|---|---|
| 0 — Principal | `SP:0.40 L/min` / `PV:0.38 L/min` |
| 1 — Litros | `Litros totales` / `LT:1.24 L` |
| 2 — Estado | `E:0.02` / `PWM:142` |
| 3 — Ganancias | `KP:2.00 KI:0.50` / `KD:0.00 PWM:142` (en vivo) |

En `FASE_DIAGNOSTICO` la bomba cicla ON/OFF y rotan 4 pantallas de chequeo;
**manteniendo el pulsador 2 s** se entra a `FASE_CAL` (calibración volumétrica:
la bomba vierte 10 s, se marca el volumen en A0, una pulsación corta calcula
`K = pulsos/volumen` y lo guarda en EEPROM).

## Instalación (PlatformIO / arduino-cli)

1. Abrir `src/firmware/control-caudal.ino` desde tu editor.
2. Instalar librerías: `LiquidCrystal I2C`.
3. Conectar hardware según `hardware/schematics/wiring-diagram.md`.
4. Seleccionar placa **Arduino Uno** y puerto COM.
5. Compilar y cargar.

## Programación con Arduino IDE

El proyecto mantiene los archivos fuente en `src/firmware/` como
estructura principal. Si prefieres usar **Arduino IDE** (que requiere
que el folder tenga el mismo nombre que el sketch), usa la carpeta
`ArduinoIDEcontrol-caudal/`:

1. Abre `ArduinoIDEcontrol-caudal/control-caudal.ino` desde Arduino IDE.
2. Verifica que `config.h`, `PIController.h` y `PIController.cpp` estén
   en la misma carpeta (ya están).
3. Instala la librería `LiquidCrystal_I2C` desde el Gestor de librerías.
4. Selecciona **Arduino Uno** como placa.
5. Haz clic en **Subir**.

> **Nota:** Ambas carpetas (`src/firmware/` y `ArduinoIDEcontrol-caudal/`) deben
> estar sincronizadas. Si modificas una, replica los cambios en la otra.

## Estructura del repositorio

```
├── ArduinoIDEcontrol-caudal/   Copia plana para Arduino IDE
├── src/firmware/               Código fuente principal (v4.2 activo)
├── src/versions/               Snapshots congelados (v1.0 … v4.2)
├── hardware/                   Esquemáticos, BOM, datasheets
├── scripts/                    MATLAB, Python, Simulink
├── test/                       Pruebas unitarias y de validación
├── docs/                       Documentación técnica y manuales
├── sesiones/                   Bitácora de desarrollo
├── assets/                     Diagramas, fotos, gráficos
└── .github/                    CI y templates
```

## Autores
- Neil Edickson Suarez Arevalo
- Jose Fabian Salas García

**Universidad Santiago Mariño** — Teoría Moderna de Control — Julio 2026

**Universidad Santiago Mariño** — Teoría Moderna de Control — Junio 2026
