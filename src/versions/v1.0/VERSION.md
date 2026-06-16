# Versión 1.0

- **Fecha:** Junio 2026
- **Estado:** Cerrada — probada en prototipo real
- **Sesiones:** 001 – 005

## Descripción

Primera versión funcional del firmware. Implementa el lazo PI completo con
anti-windup por clamping, ciclo LCD de 3 mensajes, reset del integrador por
cambio de setpoint y corrección de la fórmula de caudal del sensor GFS401.

## Parámetros clave

| Parámetro | Valor |
|-----------|-------|
| TS | 0.1 s |
| KP | 2.0 |
| KI | 0.5 |
| Límites PI | 0.0 – 6.0 L/min |
| Escalado PWM | lineal: (pi_out / SP_MAX) × 255 |
| Zona muerta | no compensada |
| Filtro de caudal | no implementado |

## Problema detectado en prueba real

Las fluctuaciones bruscas del caudal (bomba enciende y apaga sin control
suave) apuntan a dos causas que se combinan:

1. **Zona muerta de la bomba:** el mapa 0–255 ignora el umbral mínimo de
   arranque del motor. El integrador acumula hasta que la bomba arranca
   de golpe.
2. **TS demasiado corto:** a 0.3 L/min solo se cuentan ~3 pulsos en 0.1 s.
   Un pulso de diferencia equivale a un 33 % de error en la lectura.

Ambas causas se corrigen en **v2.0**.
