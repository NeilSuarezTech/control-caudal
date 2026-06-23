# Firmware v3.2

## Estado: lista para cargar

## Cambios respecto a v3.1

### Navegacion LCD manual con pulsador
- La rotacion automatica de pantallas fue reemplazada por navegacion manual.
- Pulsacion corta (< 3 s): avanza a la siguiente pantalla.
- Pulsacion larga (>= 3 s): accede a la pantalla de ajuste KP/KI.

### Pantallas disponibles en FASE_CONTROL

| Pantalla | Contenido |
|---|---|
| 0 - Principal | SP, PV, Error, PWM |
| 1 - Pot | ADC, voltaje, SP en L/min |
| 2 - Potencia | PWM/255, porcentaje |
| 3 - Litros | Litros totales acumulados |
| 4 - Ajuste | KP y KI en tiempo real (pulsacion larga) |

### Contador de litros totales
- `total_pulsos` acumula los pulsos del GFS401 sin resetear durante el ciclo de control.
- `litros_total = total_pulsos / PULSOS_POR_LITRO`
- Se reinicia al iniciar FASE_CONTROL (transicion desde FASE_CONFIRMAR).
- Visible en pantalla 3 y en el serial como campo `LT:`.

### Serial actualizado
```
FASE:4,SP:3.00,PV:2.85,PVR:3.20,E:0.15,PWM:142,KP:2.00,KI:0.50,BTN:1,PAN:0,LT:1.23
```
- Campo `MOD:` reemplazado por `PAN:` (pantalla activa, 0-4).
- Campo `LT:` agregado (litros totales).

## Parametros activos

| Parametro | Valor |
|---|---|
| KP inicial | 2.0 |
| KI inicial | 0.5 |
| TS | 0.5 s |
| PWM_ARRANQUE | 60 |
| ALPHA_FILTRO | 0.3 |
| LONG_PRESS_MS | 3000 ms |

## Pendientes
- [ ] Cargar al Arduino y verificar navegacion de pantallas
- [ ] Verificar contador de litros con caudal conocido
- [ ] Sintonizar KP/KI en campo y registrar valores optimos
