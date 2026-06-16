# Versión 2.0

- **Fecha:** Junio 2026
- **Estado:** Lista para prueba en prototipo
- **Sesión:** 006
- **Basada en:** v1.0

## Mejoras implementadas

### 1. TS aumentado: 0.1 s → 0.5 s
Mayor ventana de conteo de pulsos → lectura de caudal más estable.

| Caudal | Pulsos en v1.0 (0.1 s) | Pulsos en v2.0 (0.5 s) |
|--------|------------------------|------------------------|
| 0.3 L/min | ~3 | ~15 |
| 1.0 L/min | ~10 | ~49 |
| 3.0 L/min | ~29 | ~147 |

### 2. Compensación de zona muerta (PWM_ARRANQUE = 60)
Evita que el PI opere en la zona donde la bomba no responde.
Mapa: `[0, SP_MAX] → [PWM_ARRANQUE, 255]` con corte a 0 cuando pi_out ≤ 0.

> Ajustar `PWM_ARRANQUE` empíricamente: es el PWM mínimo donde la bomba
> real arranca. Valor inicial conservador: 60. Rango típico: 50–100.

### 3. Filtro paso bajo exponencial (ALPHA = 0.3)
Suaviza la lectura del sensor antes de que llegue al PI.
`caudal = 0.3 × caudal_raw + 0.7 × caudal_anterior`

La variable `caudal_raw` se reporta en serial como `PVR:` para diagnóstico.

## Parámetros clave

| Parámetro | Valor | Cambio vs v1.0 |
|-----------|-------|----------------|
| TS | 0.5 s | +400 ms |
| KP | 2.0 | sin cambio |
| KI | 0.5 | sin cambio |
| PWM_ARRANQUE | 60 | nuevo |
| ALPHA_FILTRO | 0.3 | nuevo |
| Límites PI | 0.0 – 6.0 L/min | sin cambio |

## Formato serial (actualizado)

```
SP:3.00,PV:2.85,PVR:3.20,E:0.15,PWM:142
```

- `PV` = caudal filtrado (el que usa el PI)
- `PVR` = caudal raw del sensor (para diagnóstico del filtro)

## Pendientes tras prueba real

- [ ] Verificar `PWM_ARRANQUE` empíricamente con la bomba real
- [ ] Evaluar si `ALPHA_FILTRO = 0.3` es suficiente (subir a 0.5 si lento)
- [ ] Sintonizar `KP` y `KI` con datos de respuesta al escalón (ZN)
- [ ] Registrar resultados en `test/integration/procedimiento-validacion.md`
