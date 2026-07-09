# Firmware v3.4

## Estado: lista para cargar

## Cambios respecto a v3.3

### Fix: contador de pulsos no se limpiaba en la pantalla de ajuste KP/KI

**Problema detectado (revisión de código, Julio 2026):** mientras el
usuario permanece en la pantalla 4 (ajuste de KP/KI con pulsación larga),
el lazo de control no llama a `calcular_caudal()` — esa función solo se
ejecuta en la rama normal de `loop_control()`. Sin embargo, la ISR
`contar_pulso()` sigue acumulando pulsos del GFS401 durante todo ese
tiempo, sin que nada los limpie.

Al salir del ajuste (pulsación corta desde pantalla 4), el código
reseteaba `pi`, `caudal` y `setpoint_anterior`, pero no `pulsos`. El
primer `calcular_caudal()` tras volver a control dividía **todos los
pulsos acumulados durante el ajuste** entre un `TS` fijo de 0.5 s,
generando una lectura de PV artificialmente alta (pico falso) justo
después de cada sintonización en campo — el mismo patrón de bug que
el escalado de `TS` corregido en v2.0.

**Solución aplicada** (`control-caudal.ino`, función `verificar_boton()`):

```cpp
// Al entrar a pantalla 4 (pulsación larga):
noInterrupts(); pulsos = 0; interrupts();
lcd_pantalla = 4;

// Al salir de pantalla 4 (pulsación corta):
noInterrupts(); pulsos = 0; interrupts();
pi.setGains(kp_nuevo, ki_nuevo);
pi.reset();
caudal     = 0.0;
caudal_raw = 0.0;   // tambien se limpia, antes solo se reseteaba caudal
setpoint_anterior = -1.0;
```

Se limpia el contador tanto al entrar como al salir, de modo que ningún
pulso acumulado durante el ajuste se filtre al cálculo de PV posterior.
El efecto es visible en pantalla (0 y 1) y en el campo `PV`/`PVR` del
serial: ya no debe verse un salto brusco de caudal justo después de
aplicar nuevas ganancias.

### Fix de infraestructura: CI no se ejecutaba

`.github/workflows/arduino-compile.yml` disparaba solo en push/PR a la
rama `main`, pero el repositorio usa `master`. El workflow de
compilación (`arduino-cli compile`) llevaba desde el inicio del
proyecto sin ejecutarse nunca. Corregido a `branches: [master]`.

## Parámetros activos

Sin cambios respecto a v3.3:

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
- [ ] Cargar v3.4 al Arduino y verificar que no hay pico de PV al salir de la pantalla de ajuste KP/KI
- [ ] Verificar que PV se estabilice cerca de 0.7 L/min con pot al máximo (pendiente desde v3.3)
- [ ] Resintonizar KP/KI en campo con los valores calibrados (pendiente desde v3.3)
- [ ] Corregir contaminación de v3.2 congelada (ver nota en sesiones.md, Sesión 010)
