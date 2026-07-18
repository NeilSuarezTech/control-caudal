# Manual de Demostración — Sistema de Control de Caudal (v4.2)

**Proyecto:** Control de Caudal PI/PID — Arduino Uno
**Asignatura:** Teoría Moderna de Control — Universidad Santiago Mariño
**Autores:** Neil Edickson Suarez Arevalo / Jose Fabian Salas García
**Documento para:** presentación de la demostración al profesor (Semana 13)

> Este manual explica cómo funciona el equipo y cómo hacer la demostración en
> vivo. Está pensado para que lo lea/presente el compañero encargado de la
> exposición. Todo lo descrito corresponde al firmware **v4.2** (basado en v4.1,
> con pantalla principal limpia y calibración volumétrica por hardware).

---

## 1. De qué trata el sistema (resumen)

Es un **controlador en lazo cerrado** que mantiene un caudal de agua constante.
El usuario define el caudal deseado (SetPoint) con un potenciómetro; el Arduino
ajusta la velocidad de una bomba DC para que el caudal real (medido por un sensor
de flujo) se quede igual al deseado, aunque haya perturbaciones.

Unidad de trabajo: **L/min** (litros por minuto).

Componentes: Arduino Uno, sensor GFS401 (Hall, 5880 pulsos/L), bomba DC 12V,
driver L298N, LCD 16×2 I2C, 4 potenciómetros (A0 SetPoint, A1 KP, A2 KI, A3 KD).

---

## 2. Cómo arranca el equipo (máquina de estados)

Al encender, el programa recorre 5 estados. El único botón físico mueve el
programa de un estado a otro; los potenciómetros solo ajustan valores.

```
ENCENDIDO
   │
   ▼
FASE_DIAGNOSTICO  →(pulsar)→  FASE_BTN_OK  →(3 s solo)→  FASE_CONFIRMAR
                                                      │
                                            (pulsar "si")│
                                                      ▼
                                                 FASE_CONTROL
                                                      │
                                         (si no pulsás en 30 s)
                                                      ▼
                                                 FASE_ESPERA →(pulsar)→ CONFIRMAR
```

### 2.1 FASE_DIAGNOSTICO (arranque / chequeo del sensor)
- La bomba cicla sola ENCENDIDA/APAGADA cada 5 s (PWM 150) para mover el agua.
- Rotan 4 pantallas cada 3 s:
  - Pantalla 0: pot A0 (SetPoint) → ADC y voltaje.
  - Pantalla 1: pot A1 (KP) → ADC y voltaje.
  - Pantalla 2: estado de la bomba (ON/OFF), tiempo restante, PWM.
  - **Pantalla 3: pot A3 (KD) + `Puls:NNN/s`** = pulsos del sensor en el último
    segundo.
- **Para qué sirve:** confirmar que el sensor MIDE. Si `Puls` sube mientras la
  bomba está ON, el sensor funciona. Si sale 0, el sensor no señaliza (revisar
  cableado/dirección de flujo).
- Para salir: **pulsar el botón** (también apaga la bomba y limpia el contador).

> CALIBRACIÓN: manteniendo el botón 2 s en esta fase se entra a `FASE_CAL`
> (vertido automático de 10 s + marcar volumen en A0 + guardar K en EEPROM).
> Ver sección 5.

### 2.2 FASE_BTN_OK
Muestra "*** PULSADOR **" / "    O K !!". A los 3 s pasa solo a CONFIRMAR.

### 2.3 FASE_CONFIRMAR
Muestra "Iniciar control?" / "[Pulsar para si]".
- **Pulsar** → entra a FASE_CONTROL (resetea pulsos, caudal, litros y el PID).
- Si pasan 30 s sin pulsar → FASE_ESPERA (standby).

### 2.4 FASE_ESPERA
"En espera..." / "[Pulsar p/inic]". Pulsar vuelve a CONFIRMAR.

---

## 3. FASE_CONTROL y el SetPoint (el "set")

Aquí el sistema regula de verdad. Cada 0.5 s (`TS`) hace:

1. **Lee el SET:** `SP = (ADC de A0 / 1023) × SP_MAX`. Girar A0 = definir el
   caudal deseado (0 a 0.8 L/min). Eso es el SetPoint.
2. Si el SP cambió > 0.05 respecto al anterior → resetea el PID (borra memoria
   acumulada para no arrastrar error viejo).
3. **Lee el sensor:** cuenta pulsos, calcula
   `Q = (pulsos × 60) / (PULSOS_POR_LITRO × TS)` → esto es el PV (caudal real).
4. Filtra el PV (promedio móvil) para suavizar ruido.
5. `error = SP − PV`.
6. El PID decide la salida; se escala a PWM:
   `pwm = 60 + (pid_out / 0.8) × (255 − 60)` (si pid_out > 0; si no, 0).
7. `analogWrite` mueve la bomba.

### 3.1 Pantallas en FASE_CONTROL (navegación con pulsación corta)

| # | Pantalla | Contenido |
|---|---|---|
| 0 | Principal (limpia) | `SP:0.40 L/min` / `PV:0.38 L/min` |
| 1 | **Litros (dedicada)** | `Litros totales` / `LT:1.24 L` |
| 2 | Estado | `E:0.02 PWM:142  ` |
| 3 | Ganancias (en vivo) | `KP:2.00 KI:0.50` / `KD:0.00 PWM:142` |

- Una **pulsación corta** del botón alterna entre estas 4 pantallas. Todas
  siguen regulando en vivo; no hay modo "congelado".
- Pantalla 1 es el **contador de litros totales** acumulados desde que entraste
  a control (se pone en 0 al pulsar "Iniciar control?").

---

## 4. Cómo ajustar las ganancias (KP, KI, KD)

En la **pantalla de Ganancias** (pantalla 3 de control), girás los potenciómetros
físicos:

- **A1 → KP** (acción proporcional): reacción al error actual.
- **A2 → KI** (acción integral): corrige error que persiste en el tiempo.
- **A3 → KD** (acción derivativa): amortigua la aproximación al SetPoint.

El firmware aplica los valores **en el instante** (no hay que confirmar). Lo que
ves en pantalla ya está aplicado y la bomba reacciona mientras girás.

Valores por defecto (config.h): KP=2.0, KI=0.5, KD=0.0. Rangos:
KP 0.1–10.0, KI 0.0–5.0, KD 0.0–2.0.

> OJO: el pot A0 es el **SetPoint**, NO una ganancia. No los confundas.

Si querés que arranque con otras ganancias siempre, se edita `config.h` y se
recarga el firmware. El ajuste por potes es temporal (al reiniciar vuelve a los
valores de config.h).

---

## 5. Calibración volumétrica (modo CAL, por hardware)

El factor del sensor viene de fábrica; aquí se obtiene uno real por método
volumétrico, operado solo con botón y potenciómetros (sin PC).

1. En `FASE_DIAGNOSTICO`, **mantener el botón 2 s** → entra a `FASE_CAL`.
2. El firmware vierte la bomba sola 10 s (`CAL_TIEMPO`) y cuenta pulsos.
   Pantalla: `CALIBRANDO...` / `espera 10 s`.
3. Se apaga la bomba y muestra `Pulsos:NNNN`.
4. Vos medís el volumen real en un envase con regla y lo **marcás girando A0**
   (en este modo A0 = volumen, no SetPoint). Pantalla: `Vol:0.33 L`.
5. **Pulsar (corto)** → calcula `K = pulsos / volumen`, lo guarda en EEPROM y
   muestra `K:3740 OK`. A los 2 s vuelve a diagnóstico.
6. En reinicios siguientes usa el K calibrado (`CALIB:1` en serial). Si no se
   calibra, usa el valor por defecto (`CALIB:0`).

---

## 6. Procedimiento de DEMOSTRACIÓN al profesor

### 6.1 SetPoint recomendado
**SP = 0.40 L/min** (A0 a la mitad de su vuelta, ADC ≈ 511).
- Está lejos de la zona muerta (bomba arranca seguro).
- Está lejos de la saturación (margen para que el PID suba/baje PWM).
- Rango útil de la bomba: ~0.2 a ~0.6 L/min (físicamente llega a ~0.71).

### 6.2 Paso a paso
1. Encender. En diagnóstico, confirmar que la **pantalla 3** muestra `Puls` > 0
   mientras la bomba está ON (el sensor mide). Esto prueba la medición.
2. Pulsar → BTN_OK → a los 3 s CONFIRMAR → pulsar "Iniciar control?".
3. Dejar **A0 a la mitad** → SP ≈ 0.40 L/min.
4. Con KP=2.0, KI=0.5, KD=0 (por defecto), mostrar que **PV persigue a SP y se
   estabiliza** cerca de 0.40 (error pequeño en pantalla 2, litros subiendo en
   pantalla 1). Eso demuestra el lazo cerrado funcionando.
5. **Prueba de escalón:** subir A0 de 0.40 a 0.60. Mostrar cómo PV persigue al
   nuevo SP y se reestabiliza. (Prueba clásica de control.)
6. **Efecto de ganancias** (ir a pantalla 3 y girar pots):
   - Subir **KI** (A2): el error estacionario baja / se elimina más rápido.
   - Bajar **KP** (A1) casi al mínimo: respuesta lenta; se ve que falta acción
     proporcional.
   - Subir **KD** (A3) un poco: aproximación más suave (menos sobreimpulso).
     Cuidado: KD alto hace el PWM nervioso por ruido del sensor.
7. (Opcional) Mostrar calibración: mantener botón 2 s en diagnóstico, dejar verter
   10 s, marcar el volumen medido en A0, pulsar para guardar K.

### 6.3 Qué debe verse en pantalla para "aprobar"
- Pantalla 0: SP y PV cerca uno del otro, ambos en L/min.
- Pantalla 1: litros totales subiendo de forma continua.
- Pantalla 2: error pequeño y PWM estable cuando está en régimen.
- Pantalla 3: KP/KI/KD cambiando al girar los pots y la bomba reaccionando.

---

## 7. Glosario rápido para la exposición

- **SP (SetPoint):** caudal deseado, lo fija A0.
- **PV (Process Variable):** caudal real medido por el sensor.
- **Error (E):** SP − PV.
- **PWM:** señal de velocidad a la bomba (0–255).
- **KP/KI/KD:** ganancias del controlador PID (proporcional / integral / derivativa).
- **Lazo cerrado:** el sensor realimenta el caudal al Arduino, que corrige la
  bomba para mantener el SP.

---

*Manual de demostración para la Semana 13. Basado en el firmware v4.2 y en las
sesiones de desarrollo del proyecto.*
