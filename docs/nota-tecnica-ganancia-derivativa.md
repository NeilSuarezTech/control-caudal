# Nota Técnica — Ganancia Derivativa (Kd) y su Aplicación al Control de Caudal

**Proyecto:** Sistema de Control de Caudal en Lazo Cerrado
**Asignatura:** Teoría Moderna de Control — Universidad Santiago Mariño
**Fecha:** Julio 2026
**Contexto:** Investigación previa al `plan-mejoras-v4.md` (incorporación de acción derivativa + potenciómetro KD + pantalla de ajuste en vivo)

---

## 1. Por qué el proyecto arrancó sin acción derivativa

En la Sesión 001 (`sesiones/sesiones.md`) se documentó esta decisión:

> Controlador PI sin acción derivativa | El sensor de flujo genera ruido que la acción derivativa amplifica.

Esa decisión sigue siendo técnicamente correcta *en términos generales*: la derivada de una señal ruidosa amplifica el ruido. Lo que cambia ahora no es que el ruido haya dejado de existir, sino que:

1. Ya existe un filtro paso-bajo EMA sobre el caudal (`ALPHA_FILTRO=0.3`, desde v2.0) que no existía en v1.0.
2. Se identificó y corrigió la fuente de ruido más agresiva (pulsos espurios por EMI del L298N inflando el conteo — Sesión 009).
3. El objetivo ahora es **educativo/experimental**: agregar Kd como potenciómetro en vivo para *observar* su efecto, no necesariamente para dejarlo activo en producción con un valor alto.

Esta nota explica los principios de la acción derivativa, por qué es sensible al ruido, y cómo aplicarla en este circuito específico minimizando ese riesgo.

---

## 2. El controlador PID completo

### 2.1 Ecuación continua

```
u(t) = Kp·e(t)  +  Ki·∫e(τ)dτ  +  Kd·de(t)/dt
        │              │              │
        P              I              D
```

- **P** reacciona a *cuánto* error hay ahora.
- **I** reacciona a *cuánto tiempo* lleva habiendo error (lo elimina en régimen permanente).
- **D** reacciona a *qué tan rápido* está cambiando el error — es decir, **anticipa hacia dónde va el error**, no solo dónde está.

### 2.2 Intuición física: D como amortiguador

Un símil útil: P es un resorte (tira hacia el SetPoint proporcional a la distancia), I es alguien empujando constantemente mientras falte terreno por recorrer, y D es un amortiguador — se opone a la *velocidad* del movimiento, no a la posición. Por eso la acción derivativa:

- **Frena la aproximación al SetPoint antes de que llegue**, reduciendo el sobreimpulso (overshoot).
- **Reacciona a perturbaciones bruscas más rápido que I**, porque no necesita que el error se acumule para actuar — actúa en el instante en que el error empieza a cambiar rápido.
- No corrige error estacionario por sí sola (si el error es constante, `de/dt = 0` y D no aporta nada — para eso sigue haciendo falta I).

### 2.3 ¿Por qué "amplifica ruido"?

Matemáticamente, derivar es una operación de **paso-alto**: una señal que cambia rápido (ruido de alta frecuencia) produce una derivada grande, aunque su amplitud sea pequeña. Ejemplo simple: si el caudal real es constante en 0.5 L/min pero el sensor reporta un ruido de ±0.02 L/min entre muestras consecutivas (típico de pulsos irregulares de un sensor Hall + EMI del driver del motor), la derivada discreta de ese ruido puede ser **mayor** que la derivada de la señal útil, porque:

```
d(ruido)/dt = 0.02 / Ts = 0.02 / 0.5 = 0.04 (L/min)/s   ← por muestra a muestra
```

Si Ts fuera más pequeño (muestreo más rápido), este número crecería aún más — la derivada discreta es inversamente proporcional a Ts, así que cuanto más rápido se muestrea una señal ruidosa, peor se pone el problema. Esta es la razón práctica (no solo teórica) por la que ningún PID industrial implementa un diferenciador "puro": todos filtran la derivada de alguna forma.

---

## 3. Discretización: cómo se calcula D en un microcontrolador

### 3.1 Derivada del error vs. derivada de la medición ("derivative kick")

La forma ingenua es derivar el error:

```
D[k] = Kd × (e[k] − e[k-1]) / Ts
```

**Problema:** cuando el SetPoint cambia de golpe (en este circuito, el usuario gira el potenciómetro A0), el error salta instantáneamente, y con él la derivada — un pico enorme y momentáneo llamado **derivative kick**, que se traduce en un salto brusco de PWM sin relación con el estado real de la planta.

**Solución estándar (la que se usa en la práctica en el 99% de los PID industriales):** derivar la **medición** (PV), no el error. Como el SetPoint no aparece en esta derivada, un cambio brusco de SP no genera ningún pico:

```
D[k] = −Kd × (PV[k] − PV[k-1]) / Ts
```

(el signo negativo aparece porque un aumento rápido del error equivale a una caída rápida de PV, y viceversa — con derivada sobre PV el signo se invierte respecto a derivada sobre error).

Esto es directamente relevante para este circuito: `verificar_boton()` ya fuerza `pi.reset()` cuando el SetPoint cambia más de 0.05 L/min (para no arrastrar integral vieja). Si D se calculara sobre el error, cada ajuste del pot de SetPoint generaría un pico derivativo — con D sobre PV, este problema no existe.

### 3.2 Filtrado de la derivada

Incluso derivando sobre PV, el ruido de muestra a muestra sigue produciendo golpes. La práctica estándar (ver Åström & Hägglund, *Advanced PID Control*, cap. 2) es agregar un filtro paso-bajo de primer orden **sobre el término derivativo**, con una constante de tiempo de filtro `Tf`:

```
D_filtrado[k] = D_filtrado[k-1] + (Ts / (Tf + Ts)) × (D_crudo[k] − D_filtrado[k-1])
```

con `Tf = Kd / (N × Kp)`, donde `N` (típicamente 8–20 en controladores industriales) limita la ganancia de alta frecuencia del término D.

**En este circuito ya existe un atajo equivalente y más simple:** el caudal (`caudal`) ya pasa por un filtro EMA (`ALPHA_FILTRO=0.3`) antes de llegar al controlador. Derivar `caudal` (la señal filtrada) en vez de `caudal_raw` (la señal cruda de pulsos) cumple prácticamente la misma función que el filtro `Tf` del PID clásico, sin agregar un segundo filtro ni una constante nueva que sintonizar. Es la opción recomendada para mantener el código simple (ver `plan-mejoras-v4.md`, sección de diseño).

---

## 4. Aplicación específica a este circuito

### 4.1 Dónde entra D en el flujo de datos actual

```
pulsos (ISR) → calcular_caudal() → caudal_raw
                                       │
                              EMA (ALPHA_FILTRO)
                                       │
                                    caudal  ──────┬──► P: Kp × error
                                       │           ├──► I: integral (ya existente)
                                       └──────────►└──► D: −Kd × (caudal[k] − caudal[k-1]) / TS
```

D se calcula **sobre la misma señal filtrada `caudal`** que ya usan P e I — no sobre `caudal_raw`. Esto es la decisión de diseño central de esta nota.

### 4.2 Fórmula final propuesta

```cpp
float d_term = -kd * (caudal_actual - caudal_anterior) / TS;
float pid_out = kp * error + integral + d_term;
```

### 4.3 Impacto en anti-windup

El anti-windup actual (`PIController.cpp`) clampa el integral usando solo el término proporcional:

```cpp
_integral = clamp(_integral, _out_min - _kp * error, _out_max - _kp * error);
```

Con D en la ecuación, el clamp debe considerar también el aporte derivativo para que el back-calculation sea correcto — si no, el integrador se satura en un punto que ya no corresponde a la salida real saturada:

```cpp
_integral = clamp(_integral,
                   _out_min - _kp * error - d_term,
                   _out_max - _kp * error - d_term);
```

Este detalle se documenta acá para que quede explícito en el `plan-mejoras-v4.md` — es fácil pasarlo por alto porque no rompe la compilación, solo degrada sutilmente el anti-windup.

### 4.4 Relación con el bug corregido en la Sesión 010

En v3.4 se corrigió que `pulsos` no se limpiaba al entrar/salir de la pantalla de ajuste KP/KI, generando un pico falso de PV. El mismo patrón aplica a D: si `caudal_anterior` no se resetea en las mismas transiciones (entrada/salida de cualquier pantalla donde el control esté congelado), el primer cálculo de D tras salir de esa pantalla vería un salto de `caudal` acumulado durante todo el tiempo congelado, generando un **pico derivativo falso** — el equivalente exacto del bug de v3.4 pero en el término D en lugar del cálculo de PV. Este es un punto de diseño no-opcional del plan: cualquier reset de `caudal` debe ir acompañado de un reset de `caudal_anterior`.

### 4.5 Consideración sobre la planta

Según `docs/technical-documentation.md` (modelo FOPDT), la planta (bomba + tubería + sensor) es de primer orden con tiempo muerto, con `τ` estimado en 2–5 s. Con `Ts=0.5 s`, la relación `Ts/τ ≈ 0.1–0.25` es razonable para una derivada (no está sobre-muestreando respecto a la dinámica de la planta), pero **sí es rápida respecto al ruido del sensor**, que es esencialmente de banda ancha (cuenta de pulsos discretos + EMI). Esto refuerza la recomendación de derivar sobre `caudal` filtrado, no sobre `caudal_raw`.

Además, la planta ya tiene zona muerta (`PWM_ARRANQUE=60`) y un rango de operación reducido (`SP_MAX=0.8` tras la calibración v3.3) — un sistema con recorrido dinámico pequeño y actuador con umbral de arranque no oscila con la misma facilidad que uno sin zona muerta. Esto sugiere que la ganancia derivativa útil probablemente sea **modesta** (no se espera necesitar valores altos de Kd para amortiguar sobreimpulso); el valor real solo se sabrá con la sintonización experimental.

---

## 5. Sintonización de Kd

`docs/technical-documentation.md` ya documenta las fórmulas de Ziegler-Nichols con Kd (sección 4), que aplican directamente:

| Método | Kp | Ki | Kd |
|---|---|---|---|
| **Lazo cerrado (Ku, Tu)** | 0.6 × Ku | 1.2 × Ku / Tu | 0.075 × Ku × Tu |
| **Curva de reacción (K, τ, θ)** | 1.2/a | Ti = 2θ (→ Ki=Kp/Ti) | Td = 0.5θ (→ Kd=Kp×Td) |

Con el potenciómetro KD propuesto en el plan, la sintonización se hace de forma manual/experimental en tiempo real (igual que ya se hace con KP/KI desde v3.0), observando directamente el efecto en pantalla en vez de calcular Ku/Tu formalmente — más práctico dado que no hay un osciloscopio ni registro automático de picos de oscilación en este montaje. El procedimiento recomendado:

1. Empezar con **Kd = 0** (equivalente al PI actual).
2. Provocar una perturbación (cambio de SetPoint, obstrucción parcial de la tubería) y observar la respuesta en pantalla 0 (SP/PV/E/PWM).
3. Subir Kd gradualmente mientras se repite la perturbación. Se debería notar: menos sobreimpulso, PWM más "adelantado" a los cambios.
4. **Señal de que Kd es demasiado alto:** el valor de PWM en pantalla empieza a saltar de forma nerviosa/errática entre muestras, sin relación con el comportamiento real de la bomba (el motor puede incluso emitir un zumbido/vibración distinto). Ahí hay que bajar Kd.
5. Registrar el valor final encontrado en el `VERSION.md` de la versión correspondiente (mismo criterio que se usa hoy con KP/KI).

### Tabla de efectos esperados

| Valor de Kd | Efecto esperado |
|---|---|
| Kd = 0 | Comportamiento idéntico al PI actual (v3.4) |
| Kd bajo (aporta amortiguamiento visible sin ruido notorio) | Menos sobreimpulso ante cambios de SP o perturbaciones, respuesta más "suave" al asentarse |
| Kd alto | PWM errático/nervioso, posible sobrecalentamiento o desgaste del motor por conmutación rápida, sin mejora adicional de desempeño — síntoma de que el ruido del sensor está dominando el término D |

---

## 6. Resumen para el plan de implementación

Esta nota concluye con las decisiones de diseño que pasan directamente al `plan-mejoras-v4.md`:

1. D se calcula sobre `caudal` (filtrado), **no** sobre `caudal_raw` ni sobre el error.
2. El anti-windup del integrador debe incluir el término D en el clamp.
3. `caudal_anterior` (nueva variable, análoga a `caudal` pero de la muestra previa) debe resetearse en las mismas transiciones donde hoy se resetea `caudal`/`pulsos` — mismo patrón que el fix de la Sesión 010.
4. Rango inicial sugerido para el potenciómetro KD: conservador (a definir en el plan), partiendo de Kd=0.
5. Kd=0 debe ser el valor por defecto al cargar el firmware — el PID se comporta como el PI actual hasta que alguien suba Kd intencionalmente desde el potenciómetro.

---

## Referencias

1. Åström, K. J. & Hägglund, T. (2006). *Advanced PID Control*. ISA Society. — Cap. 2: filtrado del término derivativo, `N` filter coefficient.
2. Ogata, K. (2010). *Modern Control Engineering* (5th ed.). Prentice Hall. — Fundamentos de control PID, anticipación derivativa.
3. Ziegler, J. G. & Nichols, N. B. (1942). Optimum Settings for Automatic Controllers. *ASME Transactions*, 64, 759–768.
4. Visioli, A. (2006). *Practical PID Control*. Springer. — Derivative kick y derivada sobre medición vs. error.
5. `docs/technical-documentation.md` (este proyecto) — Modelo FOPDT y tabla Ziegler-Nichols con Kd ya documentada en la Sesión 003.
6. `sesiones/sesiones.md`, Sesión 001 y Sesión 010 — Decisión original de excluir D y el bug de contador análogo al riesgo de "pico derivativo falso" descrito en la sección 4.4.

---

*Nota técnica generada como parte del proyecto académico de Teoría Moderna de Control — Universidad Santiago Mariño — Julio 2026*
