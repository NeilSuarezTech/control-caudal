# Firmware v3.3

## Estado: lista para cargar

## Cambios respecto a v3.2

### Calibración empírica del sensor y bomba

Solo se modificó `config.h`. El código de `control-caudal.ino` es idéntico a v3.2.

#### PULSOS_POR_LITRO calibrado

El valor del datasheet (5880) no correspondía al sensor real. Calibración realizada:

| Medición | Valor |
|---|---|
| Litros mostrados por contador (sensor) | 7.09 L |
| Litros físicos reales recolectados | 1.0 L |
| Factor de corrección | 7.09 |
| **PULSOS_POR_LITRO nuevo** | **5880 × 7.09 = 41689** |

#### SP_MAX reducido a 0.8 L/min

La capacidad real de la bomba fue medida empíricamente:
- A setpoint máximo (SP=6 con config anterior): 1 litro físico en 85 segundos
- Caudal real máximo: 60/85 = **0.706 L/min**
- SP_MAX reducido a **0.8 L/min** (margen sobre el máximo real)

El potenciómetro A0 ahora abarca 0–0.8 L/min con resolución útil en todo el rango.

## Parámetros activos

| Parámetro | Valor |
|---|---|
| PULSOS_POR_LITRO | 41689.0 |
| SP_MAX | 0.8 L/min |
| KP inicial | 2.0 |
| KI inicial | 0.5 |
| TS | 0.5 s |
| PWM_ARRANQUE | 60 |
| ALPHA_FILTRO | 0.3 |
| LONG_PRESS_MS | 3000 ms |

## Pendientes
- [ ] Verificar que PV se estabilice cerca de 0.7 L/min con pot al máximo
- [ ] Resintonizar KP/KI en campo con los nuevos valores calibrados
- [ ] Registrar KP/KI óptimos tras prueba
