# Plan de Mejoras — v2.0

> Diagnóstico y soluciones derivadas de la prueba física del prototipo real.
> Las fluctuaciones bruscas del caudal observadas en la primera prueba
> apuntan a dos causas estructurales que se combinan. Este documento
> describe el problema, las tres correcciones y el sistema de versiones
> adoptado para el proyecto.

---

## 1. Diagnóstico del problema observado

### Síntoma
El sensor no lee un flujo continuo; en su lugar se observan activaciones
y desactivaciones bruscas de la bomba, produciendo picos y valles en el
caudal medido.

### Causa raíz 1 — Zona muerta de la bomba

Las bombas DC no responden de forma lineal al PWM. Por debajo de un umbral
(típicamente PWM 50–100 sobre 255) el motor no vence la fricción estática
y no gira. El firmware v1.0 mapea la salida del PI directamente a 0–255
sin considerar este umbral. El ciclo resultante es:

```
PI genera PWM bajo → bomba no arranca (zona muerta)
→ integrador acumula durante segundos
→ PWM supera el umbral → bomba arranca de golpe
→ caudal sube bruscamente → PI baja el PWM
→ bomba vuelve a zona muerta → ciclo se repite
```

### Causa raíz 2 — Ventana de muestreo demasiado corta (TS = 0.1 s)

El GFS401 genera 5880 pulsos por litro. A caudales bajos, la cantidad de
pulsos en 0.1 s es mínima:

| Caudal | Pulsos/s | Pulsos en TS=0.1 s | Pulsos en TS=0.5 s |
|--------|----------|--------------------|---------------------|
| 0.3 L/min | 29 | ~3 | ~15 |
| 1.0 L/min | 98 | ~10 | ~49 |
| 3.0 L/min | 294 | ~29 | ~147 |

Con solo 3–10 pulsos por ventana, la diferencia de **un solo pulso**
representa entre un 10 % y un 33 % de error en la lectura. El PI
interpreta ese ruido como error real y produce correcciones exageradas.

---

## 2. Soluciones implementadas en v2.0

### Solución 1 — Aumentar TS: 0.1 s → 0.5 s

Más tiempo de acumulación de pulsos = lectura de caudal más estable.
La dinámica del sistema (τ ≈ 2–5 s) tolera perfectamente un período de
muestreo de 0.5 s; el criterio de Nyquist para control requiere solo que
TS < τ/2, y 0.5 s cumple con margen.

**Impacto en el código:**
```cpp
// config.h
#define TS  0.5   // era 0.1
```

El ciclo del LCD y el reporte serial usan `millis()` de forma independiente,
por lo que no se ven afectados.

---

### Solución 2 — Compensación de zona muerta (PWM_ARRANQUE)

Cuando la salida del PI es mayor que cero, el PWM físico parte desde el
umbral mínimo real de arranque de la bomba en lugar de desde 0. Cuando la
salida del PI es exactamente 0, la bomba se apaga completamente.

```
Antes (v1.0):  PI [0, SP_MAX]  →  PWM [0,   255]
Después (v2.0): PI [0, SP_MAX]  →  PWM [PWM_ARRANQUE, 255]  si pi_out > 0
                                    PWM = 0                   si pi_out = 0
```

**Impacto en el código:**
```cpp
// config.h — nuevo parámetro
// Medir empíricamente: subir PWM manualmente desde 0 hasta que la bomba
// empiece a girar por primera vez. Ese valor es PWM_ARRANQUE.
#define PWM_ARRANQUE  60   // rango típico: 50–100

// control-caudal.ino — reemplazar la línea de pwm_out
if (pi_out <= 0.0) {
    pwm_out = 0;
} else {
    pwm_out = PWM_ARRANQUE
              + (int)((pi_out / SP_MAX) * (float)(PWM_MAX - PWM_ARRANQUE));
}
```

> **Cómo medir PWM_ARRANQUE:** Con el Arduino conectado, abrir el Monitor
> Serial y enviar PWM manualmente desde un sketch simple. Subir de 10 en 10
> desde 0 hasta que la bomba arranque. Ese valor (minus 5 para margen) es
> `PWM_ARRANQUE`.

---

### Solución 3 — Filtro paso bajo en la medición de caudal

Antes de que el dato del sensor llegue al PI, se aplica un promedio
exponencial (EMA) que suaviza las fluctuaciones pulso a pulso:

```
caudal = α × caudal_raw + (1 − α) × caudal_anterior
```

Con α = 0.3, el 30 % viene del dato nuevo y el 70 % del histórico filtrado.

**Impacto en el código:**
```cpp
// config.h — nuevo parámetro
#define ALPHA_FILTRO  0.3   // 0.0 = congelado | 1.0 = sin filtro

// control-caudal.ino
float caudal_raw = calcular_caudal();
caudal = ALPHA_FILTRO * caudal_raw + (1.0 - ALPHA_FILTRO) * caudal;
```

La variable `caudal_raw` se reporta por serial (`PVR:`) para que puedas
comparar la señal antes y después del filtro durante el diagnóstico.

---

## 3. Sistema de versiones adoptado

A partir de esta sesión el proyecto usa el siguiente esquema de versiones:

```
src/
  firmware/           ← siempre contiene la versión activa (v2.0 ahora)
  versions/
    v1.0/             ← firmware original (Sesiones 001–005)
      control-caudal.ino
      PIController.h
      PIController.cpp
      config.h
      VERSION.md
    v2.0/             ← esta versión (Sesión 006)
      control-caudal.ino
      PIController.h
      PIController.cpp
      config.h
      VERSION.md

ArduinoIDEcontrol-caudal/
  v1.0/
    control-caudal/   ← copia plana de v1.0 para Arduino IDE
  v2.0/
    control-caudal/   ← copia plana de v2.0 para Arduino IDE
```

### Reglas del sistema de versiones

| Regla | Descripción |
|-------|-------------|
| No se elimina ninguna versión anterior | Las versiones antiguas son referencia histórica y punto de rollback |
| `src/firmware/` refleja siempre la versión activa | Es la que se carga al Arduino en uso |
| Cada versión tiene su `VERSION.md` | Describe cambios, parámetros y estado |
| Nueva versión = nuevo directorio | Nunca se sobreescribe el contenido de una versión cerrada |
| Las versiones se cierran tras una sesión de prueba | Una versión no está "cerrada" hasta probarse en el prototipo real |

---

## 4. Orden de implementación

| Paso | Acción |
|------|--------|
| 1 | Crear `src/versions/v1.0/` con copia del firmware actual |
| 2 | Crear `src/versions/v2.0/` con las 3 mejoras aplicadas |
| 3 | Reorganizar `ArduinoIDEcontrol-caudal/` en carpetas v1.0 y v2.0 |
| 4 | Actualizar `src/firmware/` a v2.0 |
| 5 | Actualizar tests unitarios (parámetro TS) |
| 6 | Registrar Sesión 006 en `sesiones/sesiones.md` |

---

## 5. Resumen de archivos a modificar / crear

| Archivo | Acción | Descripción |
|---------|--------|-------------|
| `src/versions/v1.0/*` | Crear | Copia sin cambios del firmware v1.0 |
| `src/versions/v2.0/config.h` | Crear | TS=0.5, PWM_ARRANQUE=60, ALPHA_FILTRO=0.3 |
| `src/versions/v2.0/control-caudal.ino` | Crear | Filtro + zona muerta + TS actualizado |
| `src/versions/v2.0/PIController.{h,cpp}` | Crear | Sin cambios (lógica PI correcta) |
| `src/versions/v2.0/VERSION.md` | Crear | Descripción de la versión |
| `ArduinoIDEcontrol-caudal/v1.0/control-caudal/*` | Crear | Copia plana de v1.0 |
| `ArduinoIDEcontrol-caudal/v2.0/control-caudal/*` | Crear | Copia plana de v2.0 |
| `src/firmware/*` | Actualizar | Reemplazar con v2.0 |
| `test/unit/test_pi_controller.cpp` | Actualizar | TS: 0.1 → 0.5 en instanciación del PI |
| `sesiones/sesiones.md` | Actualizar | Agregar Sesión 006 |

---

## 6. Parámetros a ajustar en prototipo (post-v2.0)

| Parámetro | Valor actual | Cómo ajustar |
|-----------|-------------|--------------|
| `PWM_ARRANQUE` | 60 | Medir empíricamente con la bomba real |
| `ALPHA_FILTRO` | 0.3 | Subir a 0.5 si la respuesta se siente lenta |
| `KP` | 2.0 | Sintonizar con Ziegler-Nichols tras prueba de escalón |
| `KI` | 0.5 | Sintonizar junto a KP |
