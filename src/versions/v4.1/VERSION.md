# Firmware v4.1

## Estado: lista para cargar (construida, pendiente de prueba en prototipo real)

## Base y contexto

Esta versión se construyó **desde v3.4**, no desde v4.0-v4.4 (esas
cuatro versiones se descartaron en la Sesión 024: el problema real
que motivó su creación era que el sensor GFS401 no genera señal en
absoluto — confirmado con "Puls=0" en el diagnóstico con la bomba en
ON — y ningún cambio de firmware podía resolver eso).

El usuario pidió retomar desde v3.4 con un conjunto específico y
acotado de cambios, descrito a continuación.

## Cambios respecto a v3.4

### 1. Diagnóstico de arranque: se agrega chequeo de A3 y sensor

La fase de diagnóstico (bomba cicla sola ON/OFF, como desde v1.0) se
mantiene igual en sus 3 pantallas existentes. Se agrega una **4ta
pantalla**:

```
A3:512 2.50V
Puls:243/s ON
```

- Línea 1: lectura ADC + voltaje del potenciómetro KD (A3).
- Línea 2: pulsos del sensor GFS401 en la última ventana de 1
  segundo, junto con el estado de la bomba (ON/OFF) — así se puede
  confirmar visualmente cuándo el sensor está midiendo, sin cargar un
  sketch aparte.

### 2. Pantallas de `FASE_CONTROL` simplificadas a solo dos

| # | Pantalla | Contenido |
|---|---|---|
| 0 | Principal | SP, PV, E, litros totales acumulados |
| 1 | Ganancias | KP, KI, KD — ajustables **en vivo** |

Se eliminaron las pantallas "Pot" (ADC/voltaje/SP) y "Potencia"
(PWM/%) que tenía v3.4, y la pantalla dedicada solo a litros (ahora
integrada en la Principal). No fueron pedidas; si hacen falta se
pueden volver a agregar.

**Navegación:** una sola pulsación corta alterna entre pantalla 0 y
1. No hay pulsación larga ni ningún otro gesto — ambas pantallas
corren el control en vivo, así que no existe un "modo de ajuste"
separado del modo normal.

**Pantalla 1 (Ganancias) — comportamiento en vivo:** a diferencia de
como funcionaba el ajuste KP/KI en v3.0–v3.4 (congelaba el PWM,
aplicaba solo al salir), acá la bomba reacciona en tiempo real
mientras se giran los tres potenciómetros (A1=KP, A2=KI, A3=KD). No
hace falta confirmar nada — el valor que se ve en pantalla ya está
aplicado al controlador en ese mismo ciclo.

### 3. Controlador PID (antes PI)

`PIController` incorpora el término derivativo:

- Nuevo miembro `_kd` y `_pv_prev` (memoria de la última medición).
- El término D se calcula sobre `caudal` (ya filtrado con
  `ALPHA_FILTRO`), no sobre `caudal_raw` ni sobre el error — evita
  amplificar ruido y el "derivative kick" ante cambios de SetPoint.
- Anti-windup actualizado: el clamp del integral descuenta también el
  aporte del término D.
- `setKd()` nuevo, análogo a `setGains()`: no resetea nada, pensado
  para llamarse cada ciclo en pantalla 1 (ajuste en vivo).
- `KD` por defecto en `0.0`: con Kd=0 el controlador es
  matemáticamente idéntico al PI de v3.4.

### Archivos modificados

| Archivo | Cambio |
|---|---|
| `PIController.h`/`.cpp` | Término derivativo agregado (ver arriba) |
| `config.h` | `PIN_POT_KD` (A3), `KD`/`KD_MIN`/`KD_MAX`, `DIAG_PULSOS_WINDOW_MS`; se quita `LONG_PRESS_MS` (ya no hay pulsación larga); cabecera actualizada a v4.1 con nota de que la base es v3.4 |
| `control-caudal.ino` | `leer_kd()`; `verificar_boton()` simplificada (una pulsación corta alterna 0/1, sin lógica de duración); `loop_diagnostico()` con pantalla 3 nueva (A3 + pulsos/seg); `loop_control()` unificado sin pantalla congelada, pantalla 1 con lectura y aplicación en vivo de KP/KI/KD; `loop_serial()` con campo `KD:`; splash a "v4.1 Iniciando" |
| `ArduinoIDEcontrol-caudal/control-caudal/*` | Sincronizado |

## Parámetros activos

| Parámetro | Valor |
|---|---|
| PULSOS_POR_LITRO | 41689.0 (sin revalidar, ver Sesión 023/024) |
| SP_MAX | 0.8 L/min |
| KP inicial | 2.0 |
| KI inicial | 0.5 |
| KD inicial | 0.0 |
| KD_MIN – KD_MAX | 0.0 – 2.0 (provisional) |
| TS | 0.5 s |
| PWM_ARRANQUE | 60 |
| ALPHA_FILTRO | 0.3 |
| DIAG_PULSOS_WINDOW_MS | 1000 ms |

## Verificación realizada

- Revisión manual línea por línea (no se pudo compilar con
  `arduino-cli`/Arduino IDE en este entorno).
- Confirmado que `config.h` y `control-caudal.ino` no tienen
  caracteres no-ASCII, y que no quedaron referencias sueltas a
  `LONG_PRESS_MS` ni a la vieja pantalla 4.

## IMPORTANTE — pendiente sin resolver: el sensor

Esta versión **no soluciona** el problema de fondo encontrado en la
Sesión 024 (sensor sin señal). La pantalla 3 del diagnóstico está
pensada justamente para volver a confirmarlo de forma visual antes de
invertir tiempo en sintonizar ganancias que no van a servir de nada
si el sensor sigue sin medir.

## Pendientes

- [ ] Cargar al Arduino y revisar la pantalla 3 del diagnóstico: "Puls" debe subir durante la fase ON de la bomba
- [ ] Si el sensor ya está resuelto (hardware), probar pantalla 1 (Ganancias): girar KP/KI/KD y confirmar que la bomba reacciona en vivo
- [ ] Confirmar que con KD=0 el comportamiento es idéntico al PI de v3.4 (regresión)
- [ ] Recalibrar `PULSOS_POR_LITRO` una vez confirmado que el sensor mide bien (procedimiento: medir 1L real, comparar contra `LT:`, recalcular factor)
- [ ] Sintonizar KP/KI/KD en campo
