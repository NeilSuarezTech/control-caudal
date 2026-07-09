# Firmware v4.0

## Estado: lista para cargar (construida, pendiente de prueba en prototipo real)

## Cambios respecto a v3.4

Salto de versión mayor: el controlador pasa de **PI a PID**, agregando
la ganancia derivativa (KD) con potenciómetro dedicado y pantalla de
ajuste en vivo. Fundamento teórico completo en
`docs/nota-tecnica-ganancia-derivativa.md`; diseño detallado en
`sesiones/plan-mejoras-v4.md`.

### Controlador PID (`PIController.h`/`.cpp`)

- Nuevo miembro `_kd` (ganancia derivativa) y `_pv_prev` (memoria de la
  última medición, para calcular la derivada).
- El término derivativo se calcula sobre la **medición** (`caudal`,
  ya filtrada con `ALPHA_FILTRO`), no sobre el error — evita el
  "derivative kick" al cambiar el SetPoint y no amplifica el ruido
  EMI del L298N (documentado en Sesión 009) más de lo que ya suaviza
  el filtro EMA existente.
- Anti-windup actualizado: el clamp del integral ahora descuenta
  también el aporte del término D (`d_term`), no solo el proporcional.
- `setKd(kd)` nuevo, análogo a `setGains()`: no resetea nada, pensado
  para llamarse cada ciclo mientras el usuario gira el potenciómetro
  KD y así poder observar el efecto en vivo.
- `reset()` ahora también limpia `_pv_prev`, para que el primer cálculo
  de D tras un reset no derive contra una medición vieja.
- `KD` por defecto en `0.0`: con Kd=0 el controlador es matemáticamente
  idéntico al PI de v3.4 (regresión verificada en el test unitario).

### Hardware nuevo

- Potenciómetro **KD en pin A3** (único analógico libre; A4/A5 los usa
  el bus I2C del LCD). Wiring idéntico a los pots KP/KI existentes.

### Pantallas y navegación — cambio de comportamiento importante

Por decisión explícita del usuario (Sesión 013), **tanto la pantalla
KP/KI como la nueva pantalla KD quedan "en vivo"**: el control PID
sigue corriendo (PWM sin congelar) mientras se ajustan las ganancias,
a diferencia de v3.0–v3.4 donde la pantalla KP/KI congelaba el PWM.

| # | Pantalla | Cómo se llega | Modo |
|---|---|---|---|
| 0 | Principal (SP/PV/E/PWM) | — | Vivo |
| 1 | Pot (ADC/V/SP) | Pulsación corta desde 0-3 | Vivo |
| 2 | Potencia (PWM/%) | Pulsación corta desde 0-3 | Vivo |
| 3 | Litros totales | Pulsación corta desde 0-3 | Vivo |
| 4 | Ajuste KP/KI | Pulsación larga (≥3s) desde 0-3 | **Vivo** (cambia respecto a v3.4) |
| 5 | Confirmar KD | Doble pulsación corta desde 0-3 | Vivo (control de fondo) |
| 6 | Ajuste KD | Confirmar desde pantalla 5 | Vivo |

Consecuencias de este cambio:

- Se retiró el `pi.reset()` que se llamaba al salir de pantalla 4 en
  v3.4 — las ganancias KP/KI/KD se aplican de forma continua cada
  ciclo (`pi.setGains()` / `pi.setKd()`), sin resetear el integrador
  (práctica reconocida: "bumpless parameter change").
- El fix de la Sesión 010 (limpiar `pulsos` al entrar/salir de
  pantalla 4) se retiró: ya no existe la ventana "congelada" que
  causaba ese bug, porque `calcular_caudal()` corre en todos los
  ciclos sin excepción, sin importar qué pantalla esté activa.
- Detectar la doble pulsación requiere esperar `DOUBLE_PRESS_MS` antes
  de ejecutar una pulsación simple en pantallas 0-3 (avanzar pantalla),
  introduciendo un retraso de hasta 400 ms — aceptado explícitamente
  en la Sesión 013.

### Serial actualizado

```
FASE:4,SP:0.60,PV:0.58,PVR:0.61,E:0.02,PWM:187,KP:2.00,KI:0.50,KD:0.30,BTN:1,PAN:6,LT:1.23
```
Campo `KD:` agregado.

## Parámetros activos

| Parámetro | Valor |
|---|---|
| PULSOS_POR_LITRO | 41689.0 |
| SP_MAX | 0.8 L/min |
| KP inicial | 2.0 |
| KI inicial | 0.5 |
| **KD inicial** | **0.0** (PID = PI hasta que se ajuste en campo) |
| KD_MIN – KD_MAX | 0.0 – 2.0 (provisional, ajustar empíricamente) |
| TS | 0.5 s |
| PWM_ARRANQUE | 60 |
| ALPHA_FILTRO | 0.3 |
| LONG_PRESS_MS | 3000 ms |
| DOUBLE_PRESS_MS | 400 ms |
| CONFIRM_KD_MS | 10000 ms |

## Verificación realizada

- Revisión manual línea por línea del firmware (no se pudo compilar
  con `arduino-cli` en este entorno).
- `test/unit/test_pi_controller.cpp` ampliado con 5 tests nuevos
  (10–14) para el término D: valor por defecto en 0, ausencia de
  "derivative kick" ante cambio de SetPoint, amortiguamiento ante PV
  en ascenso rápido, `setKd()` sin resetear el integral, y `reset()`
  limpiando la memoria de PV. **Los 14 tests se verificaron a mano
  (aritmética exacta), no se pudieron compilar/ejecutar** — este
  entorno no tiene `g++`/`gcc`/`cl`/`clang++` disponible (misma
  limitación que en la Sesión 011).

## Pendientes

- [ ] Cablear el potenciómetro KD en A3 sobre el prototipo físico
- [ ] Compilar con `arduino-cli` (o Arduino IDE) y cargar al Arduino
- [ ] Compilar y correr `test/unit/test_pi_controller.cpp` en una
      máquina con `g++` para confirmar los 14 tests (pendiente desde
      Sesión 011, ahora con 5 tests adicionales)
- [ ] Verificar en el LCD: pulsación larga → pantalla 4 en vivo (PWM
      no se congela); doble pulsación → pantalla 5 → confirmar →
      pantalla 6 en vivo
- [ ] Con KD=0, confirmar que el comportamiento es idéntico al PI de
      v3.4 (regresión)
- [ ] Sintonizar KD en campo: provocar una perturbación y subir KD
      gradualmente observando sobreimpulso/oscilación (ver
      `docs/nota-tecnica-ganancia-derivativa.md`, sección 5)
- [ ] Registrar KP/KI/KD finales encontrados en campo
- [ ] Pendientes heredados de v3.3 (verificar PV ~0.7 L/min con pot al
      máximo, resintonizar KP/KI) — siguen abiertos, ahora con KD
      disponible para la sintonización conjunta
