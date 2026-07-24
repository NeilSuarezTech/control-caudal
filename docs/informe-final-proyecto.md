<style>
@page { margin: 0; }
body { font-family: "Times New Roman", Georgia, serif; font-size: 12pt; line-height: 1.5; color: #111; }
h1 { font-size: 14pt; text-align: center; text-transform: uppercase; margin-top: 0; }
h2 { font-size: 13pt; margin-top: 1.4em; }
h3 { font-size: 12pt; font-style: italic; margin-top: 1.2em; page-break-inside: avoid; }
p { text-align: justify; }
img { max-width: 100%; page-break-inside: avoid; display: block; margin: 1em auto; }
table { page-break-inside: avoid; border-collapse: collapse; width: 100%; font-size: 10.5pt; }
th, td { border: 1px solid #333; padding: 4px 8px; }
.pagebreak { page-break-after: always; }
.no-break { page-break-inside: avoid; }
.blank-page { height: 24cm; }
.cover { text-align: center; }
.cover .univ { font-size: 13pt; font-weight: bold; margin-bottom: 0; }
.cover .depto { font-size: 11pt; margin-top: 0.2em; }
.cover .titulo { margin-top: 5.5cm; font-size: 14pt; font-weight: bold; text-transform: uppercase; line-height: 1.4; }
.cover .autores { margin-top: 5.5cm; text-align: right; font-size: 12pt; }
.cover .fecha { margin-top: 3cm; font-size: 12pt; }
.indice-item { display: flex; justify-content: space-between; border-bottom: 1px dotted #999; padding: 2px 0; }
.centrado { text-align: center; }
.leyenda { font-size: 10pt; font-style: italic; text-align: center; margin-top: -0.5em; }
</style>

<div class="blank-page pagebreak"></div>

<div class="cover">
<p class="univ">UNIVERSIDAD SANTIAGO MARIÑO</p>
<p class="depto">Extensión Maracay</p>
<p class="depto">Escuela de Ingeniería Electrónica</p>
<p class="depto">Cátedra: Teoría Moderna de Control</p>

<p class="titulo">Sistema Inteligente de Control de Caudal<br/>mediante Control PI en Lazo Cerrado</p>

<div class="autores">
<p><strong>Autores:</strong><br/>
Neil Edickson Suarez Arevalo<br/>
Jose Fabian Salas García</p>
<p><strong>Profesor:</strong> Jesús Vázquez</p>
</div>

<p class="fecha">Maracay, Estado Aragua — Julio 2026</p>
</div>

<div class="pagebreak"></div>

# Índice General

<div class="indice-item"><span>Introducción</span><span>4</span></div>
<div class="indice-item"><span><strong>CAPÍTULO I. EL PROBLEMA</strong></span><span>5</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;1.1 Planteamiento del Problema</span><span>5</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;1.2 Objetivos de la Investigación</span><span>5</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;1.3 Justificación de la Investigación</span><span>5</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;1.4 Alcance y Delimitación</span><span>6</span></div>
<div class="indice-item"><span><strong>CAPÍTULO II. MARCO TEÓRICO</strong></span><span>7</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;2.1 Antecedentes de la Investigación</span><span>7</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;2.2 Bases Teóricas</span><span>7</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;2.3 Definición de Términos Básicos</span><span>10</span></div>
<div class="indice-item"><span><strong>CAPÍTULO III. MARCO METODOLÓGICO</strong></span><span>11</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;3.1 Tipo y Diseño de la Investigación</span><span>11</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;3.2 Fases de Desarrollo</span><span>11</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;3.3 Materiales y Equipos</span><span>11</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;3.4 Técnicas e Instrumentos de Recolección de Datos</span><span>12</span></div>
<div class="indice-item"><span><strong>CAPÍTULO IV. DESARROLLO Y RESULTADOS</strong></span><span>13</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;4.1 Arquitectura General del Sistema</span><span>13</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;4.2 Diagrama Eléctrico y Electrónico</span><span>14</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;4.3 Diagrama de Flujo del Algoritmo</span><span>17</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;4.4 Calibración Volumétrica del Sensor</span><span>19</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;4.5 Interfaz Hombre-Máquina (HMI)</span><span>19</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;4.6 Procedimiento de Pruebas y Validación</span><span>19</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;4.7 Resultados Obtenidos y Estado Actual</span><span>20</span></div>
<div class="indice-item"><span><strong>CAPÍTULO V. CONCLUSIONES Y RECOMENDACIONES</strong></span><span>21</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;5.1 Conclusiones</span><span>21</span></div>
<div class="indice-item"><span>&nbsp;&nbsp;5.2 Recomendaciones</span><span>21</span></div>
<div class="indice-item"><span><strong>Referencias Bibliográficas</strong></span><span>22</span></div>
<div class="indice-item"><span><strong>Anexos</strong></span><span>23</span></div>

<div class="pagebreak"></div>

# Introducción

El control automático de variables de proceso es uno de los pilares de la ingeniería moderna:
mantener una magnitud física (temperatura, nivel, presión o caudal) en un valor deseado, de forma
estable y precisa, aun frente a perturbaciones externas, es un problema recurrente en la industria
y en la vida cotidiana. El presente trabajo aborda este problema aplicado al **caudal de agua**,
mediante el diseño e implementación de un **sistema embebido de control en lazo cerrado** basado
en un controlador **PI (Proporcional-Integral) digital**, ejecutado sobre una plataforma Arduino
Uno.

El proyecto integra conceptos centrales de la asignatura Teoría Moderna de Control: modelado de
sistemas dinámicos (identificación FOPDT), diseño de controladores en el dominio discreto,
sintonización de ganancias (Ziegler-Nichols), protección Anti-Windup, y evaluación del desempeño
mediante criterios estándar (tiempo de subida, sobreimpulso, tiempo de establecimiento y error
estacionario). A diferencia de un desarrollo puramente teórico, este trabajo lleva el diseño hasta
un **prototipo físico funcional**: un sensor de flujo por efecto Hall (GFS401), una bomba DC
accionada por un puente H (L298N), una interfaz de usuario en LCD, y un controlador que corre en
tiempo real sobre el microcontrolador, con ajuste de ganancias y calibración operables
completamente por hardware (potenciómetros y un único pulsador), sin necesidad de una computadora
conectada.

El informe se organiza en cinco capítulos. El **Capítulo I** plantea el problema, los objetivos y
la justificación del proyecto. El **Capítulo II** desarrolla el marco teórico: el sensor de flujo,
el modelo FOPDT de la planta, el controlador PI discreto, el mecanismo Anti-Windup y los métodos
de sintonización. El **Capítulo III** describe la metodología de desarrollo, sus fases y los
materiales empleados. El **Capítulo IV** presenta el desarrollo del sistema propiamente dicho: su
arquitectura, el diagrama eléctrico/electrónico con simbología formal, el diagrama de flujo del
algoritmo (verificado contra el firmware realmente implementado), el procedimiento de calibración
volumétrica, la interfaz hombre-máquina y el estado de las pruebas de validación. El **Capítulo V**
cierra con las conclusiones y las recomendaciones para las siguientes etapas del proyecto.

<div class="pagebreak"></div>

# Capítulo I. El Problema

## 1.1 Planteamiento del Problema

En aplicaciones hidráulicas es común la necesidad de mantener un caudal constante
independientemente de perturbaciones externas como:

- Variaciones de presión en la línea de suministro.
- Restricciones u obstrucciones parciales en la tubería.
- Cambios en el voltaje de alimentación de la bomba.
- Desgaste mecánico del actuador con el uso.

Los sistemas de regulación manual —donde un operador ajusta una válvula o la potencia de una
bomba a criterio propio— no garantizan precisión ni estabilidad: dependen de la atención continua
del operador y no reaccionan automáticamente ante perturbaciones. Esta limitación motiva el
desarrollo de un sistema de control automático capaz de regular el flujo de agua en tiempo real,
aplicando las herramientas de la Teoría Moderna de Control: retroalimentación negativa, modelado
dinámico de la planta y un algoritmo de control digital ejecutado sobre un microcontrolador.

El problema técnico concreto que resuelve este proyecto es: **¿cómo diseñar e implementar un
sistema embebido, de bajo costo y operable enteramente por hardware, que mantenga el caudal de
agua en un valor de referencia ajustable por el usuario, corrigiendo automáticamente las
desviaciones producidas por perturbaciones en la línea hidráulica?**

## 1.2 Objetivos de la Investigación

### 1.2.1 Objetivo General

Diseñar e implementar un sistema de control de caudal en lazo cerrado, basado en un controlador
PI digital, capaz de mantener un flujo de agua deseado mediante la regulación automática de la
velocidad de una bomba DC.

### 1.2.2 Objetivos Específicos

1. Medir el caudal instantáneo mediante un sensor de flujo digital (GFS401, efecto Hall).
2. Permitir que el usuario establezca una consigna de flujo (SetPoint) mediante un potenciómetro.
3. Implementar un controlador PI discreto que minimice el error entre el flujo deseado y el flujo
   real, con protección Anti-Windup.
4. Visualizar las variables del sistema (SetPoint, variable de proceso, error, PWM, ganancias) en
   una interfaz LCD, y permitir el ajuste de ganancias y la calibración del sensor sin necesidad
   de una computadora conectada.
5. Evaluar la estabilidad y robustez del sistema frente a perturbaciones externas mediante
   criterios de desempeño estándar (tiempo de subida, sobreimpulso, tiempo de establecimiento,
   error estacionario).

## 1.3 Justificación de la Investigación

**Justificación teórica:** el proyecto permite aplicar de forma integrada varios conceptos
centrales de la Teoría Moderna de Control —modelado FOPDT, control PI/PID discreto,
retroalimentación negativa, Anti-Windup y sintonización de ganancias— sobre una planta física
real, en lugar de limitarse a un ejercicio simulado. Esto obliga a confrontar fenómenos que un
modelo puramente teórico no siempre expone: ruido de medición, zona muerta del actuador, retardo
de transporte del fluido y limitaciones de un microcontrolador de 8 bits ejecutando aritmética en
tiempo real.

**Justificación práctica:** el control preciso de caudal tiene aplicación directa en riego
automatizado, dosificación de líquidos, procesos de mezcla y sistemas de abastecimiento de agua a
pequeña escala, donde soluciones industriales completas (PLC + variador + sensor certificado)
resultan costosas para un prototipo educativo o para una implementación de bajo presupuesto. Este
proyecto demuestra que es posible lograr un control estable y ajustable con componentes de bajo
costo (Arduino Uno, sensor Hall, puente H), manteniendo buenas prácticas de control (Anti-Windup,
filtrado de señal, calibración del sensor).

**Justificación académica:** el desarrollo del proyecto exige documentar el sistema con el rigor
de un trabajo de ingeniería: diagrama eléctrico con simbología formal, diagrama de flujo del
algoritmo verificado contra el código real, procedimiento de calibración con evidencia, y
procedimiento de pruebas con criterios de aceptación cuantitativos — todos ellos, entregables de
este informe.

## 1.4 Alcance y Delimitación

- El sistema se implementa sobre una plataforma **Arduino Uno (ATmega328P)**, con un **sensor de
  flujo GFS401** (rango 0.3–6 L/min) y una **bomba DC de 12V** con capacidad real medida de
  aproximadamente **0.71 L/min**.
- La unidad de trabajo del proyecto es **litros por minuto (L/min)**; el rango de operación del
  SetPoint se limita a **0.0–0.8 L/min** (`SP_MAX`), acorde a la capacidad real de la bomba
  utilizada.
- El controlador implementado es de tipo **PI** (la variante de firmware incluye el término
  derivativo KD en la estructura del código, pero su ganancia por defecto es 0, por lo que el
  comportamiento en operación normal es puramente PI; ver §2.2.2 y §4.5).
- La interacción con el sistema (ajuste de SetPoint, ganancias y calibración) es **100% por
  hardware** (un pulsador y cuatro potenciómetros): no se contemplan comandos por puerto serie
  para la operación normal del equipo. El puerto serie se usa únicamente como salida de telemetría
  para registro y graficación de datos (`scripts/python/`).
- El prototipo se evalúa en condiciones de laboratorio (interior, temperatura ambiente,
  manguera corta), no en condiciones de campo o industriales.
- Quedan fuera del alcance: control multivariable, comunicación inalámbrica, interfaz gráfica en
  PC, y certificación metrológica del sensor (la calibración realizada es volumétrica y
  artesanal, no trazable a un patrón certificado).

<div class="pagebreak"></div>

# Capítulo II. Marco Teórico

## 2.1 Antecedentes de la Investigación

El control PID (Proporcional-Integral-Derivativo) es, según Åström y Hägglund (2006), el algoritmo
de control más utilizado en la industria de procesos, presente en más del 90% de los lazos de
control industriales, debido a su simplicidad estructural y a su buen desempeño en una amplia
variedad de plantas. Ogata (2010) y Smith y Corripio (2005) documentan ampliamente el diseño de
controladores PID tanto en tiempo continuo como discreto, incluyendo las técnicas de
discretización y las estrategias de protección contra la saturación del actuador (Anti-Windup),
que este proyecto adopta directamente (ver §2.2.4).

En el ámbito específico del control de caudal con microcontroladores de bajo costo, el uso de
sensores de flujo por efecto Hall (como el YF-S401/GFS401) combinado con bombas DC y drivers
puente H es una arquitectura ampliamente documentada en proyectos de electrónica embebida y
prototipado (DFRobot, Mantech), aunque la mayoría de las referencias disponibles se limitan a la
lectura del sensor sin implementar un lazo de control completo. Este proyecto se diferencia al
integrar, sobre esa misma base de hardware económico, un controlador PI discreto completo con
Anti-Windup, calibración volumétrica embebida y ajuste de ganancias en campo — características
normalmente reservadas a equipos industriales de mayor costo.

## 2.2 Bases Teóricas

### 2.2.1 Sistemas de Control en Lazo Cerrado

Un sistema de control en lazo cerrado (o con retroalimentación) compara continuamente la salida
real de un proceso (variable de proceso, PV) contra un valor deseado (SetPoint, SP), calcula el
error `e(t) = SP(t) − PV(t)` y ajusta una variable manipulada para reducir ese error. A diferencia
de un sistema en lazo abierto, el lazo cerrado corrige automáticamente el efecto de perturbaciones
no modeladas, a costa de una mayor complejidad de diseño (riesgo de inestabilidad si las ganancias
no están bien sintonizadas).

### 2.2.2 Controlador PI Discreto

La ley de control PI en tiempo continuo es:

```
u(t) = Kp·e(t) + Ki·∫e(τ)dτ
```

Para su implementación en un microcontrolador digital se discretiza mediante integración de Euler
hacia atrás, obteniendo la forma recursiva utilizada en el firmware:

```
u[k] = Kp·e[k] + I[k]
I[k] = I[k-1] + Ki·Ts·e[k]
```

donde `Ts` es el período de muestreo. En este proyecto, `Ts = 0.5 s` y las ganancias por defecto
son `Kp = 2.0`, `Ki = 0.5` (ver `src/firmware/config.h`). La estructura de código incluye también
un término derivativo (`Kd`), calculado sobre la variable de proceso ya filtrada para evitar
amplificar el ruido de medición (ver §2.2.6); su ganancia por defecto es `Kd = 0`, por lo que el
controlador opera en la práctica como un **PI puro**, salvo que el operador decida activar el
término derivativo manualmente desde el potenciómetro correspondiente.

### 2.2.3 Modelado FOPDT de la Planta

La planta del sistema —bomba DC, conducto hidráulico, fluido y sensor— se comporta como un
sistema de primer orden con tiempo muerto (**FOPDT**, *First Order Plus Dead Time*):

```
G(s) = K·e^(−θs) / (τs + 1)
```

donde `K` es la ganancia del proceso, `τ` la constante de tiempo, y `θ` el tiempo muerto (retardo
de transporte del fluido entre la bomba y el sensor). Estos parámetros se obtienen
experimentalmente mediante el **método de la curva de reacción**: se aplica un escalón en la
entrada (PWM) en lazo abierto y se registra la respuesta temporal del caudal, identificando
gráficamente `θ` (tiempo antes de que la salida reaccione), `τ` (tiempo hasta alcanzar el 63.2%
del cambio total) y `K` (ganancia en estado estacionario).

### 2.2.4 Anti-Windup (Protección Antivuelco Integral)

El **windup integral** ocurre cuando el actuador se satura (PWM en su valor máximo o mínimo) pero
el error persiste: el término integral sigue acumulándose sin que la salida pueda responder,
provocando sobreimpulso y oscilaciones al desaturarse. El firmware implementa la técnica de
**clamping**: el acumulador integral se satura directamente dentro de los límites físicos de
salida, ajustados por la ganancia proporcional:

```
integral = clamp(integral, out_min − Kp·error, out_max − Kp·error)
```

Adicionalmente, el integrador se reinicia cada vez que el SetPoint cambia en más de 0.05 L/min,
evitando que el controlador arrastre error acumulado de una referencia anterior.

### 2.2.5 Sintonización de Ganancias — Ziegler-Nichols

El método de Ziegler-Nichols en lazo cerrado consiste en anular las acciones integral y
derivativa, incrementar la ganancia proporcional hasta que el sistema oscile con amplitud
constante (ganancia última `Ku`, período último `Tu`), y aplicar las reglas empíricas:

| Tipo de control | Kp | Ki | Kd |
|---|---|---|---|
| P | 0.5 × Ku | — | — |
| PI | 0.45 × Ku | 0.54 × Ku / Tu | — |
| PID | 0.6 × Ku | 1.2 × Ku / Tu | 0.075 × Ku × Tu |

Como método alternativo (curva de reacción, en lazo abierto), a partir de los parámetros FOPDT:

| Tipo | Kp | Ti | Td |
|---|---|---|---|
| P | 1/a | — | — |
| PI | 0.9/a | 3θ | — |
| PID | 1.2/a | 2θ | 0.5θ |

con `a = K·θ/τ`. Ambos métodos tienden a producir un sobreimpulso considerable (25–50%), por lo
que en la práctica se recomienda partir de las ganancias calculadas y reducirlas entre un 30% y un
50% como ajuste fino, especialmente en lazos de flujo, que suelen requerir poca acción integral.

### 2.2.6 Sensor de Flujo por Efecto Hall — GFS401

El GFS401 (equivalente YF-S401) contiene un rotor con un imán permanente; al girar por el paso del
agua, el imán activa un sensor Hall que genera un pulso digital por cada fracción de vuelta. El
caudal es proporcional a la frecuencia de pulsos:

```
Q (L/min) = (pulsos_en_ventana × 60) / (K × Ts)
```

donde `K` es el factor de calibración del sensor (pulsos por litro). El valor nominal de fábrica
es de aproximadamente 5880 pulsos/L, pero el proyecto detectó (sesión de desarrollo 023/024) que
el factor efectivamente necesario para que la lectura coincida con el volumen real era
significativamente mayor (`PULSOS_POR_LITRO_DEF = 41689`), lo que sugiere que ese factor de
corrección compensaba en parte ruido de conteo y no una calibración real del sensor. Esta es
precisamente la motivación de la calibración volumétrica embebida descrita en el §4.4.

Especificaciones del sensor:

| Parámetro | Valor |
|---|---|
| Voltaje de operación | 5–24 V DC |
| Corriente máxima | 10 mA (a 5V) |
| Rango de caudal | 0.3–6 L/min |
| Presión máxima | 0.8 MPa |
| Pulsos por litro (nominal) | ~5880 pulsos/L |
| Tipo de salida | Digital TTL |

La señal medida se suaviza mediante un **filtro promedio móvil exponencial (EMA)**:
`caudal = α·caudal_crudo + (1−α)·caudal_anterior`, con `α = 0.3`, para reducir el ruido antes de
usarla en el cálculo del error y, si se activa, del término derivativo.

### 2.2.7 Actuador: Bomba DC y Driver Puente H

La velocidad de la bomba DC (12V) se controla mediante una señal PWM aplicada a través de un
**puente H L298N**, que además fija el sentido de giro (fijo en este proyecto, un solo sentido).
La bomba presenta una **zona muerta**: valores de PWM por debajo de un umbral (`PWM_ARRANQUE`) no
producen movimiento del fluido, por lo que la salida del controlador se reescala para arrancar
justo por encima de ese umbral y llegar hasta el PWM máximo dentro del rango útil de la bomba.

## 2.3 Definición de Términos Básicos

| Término | Definición |
|---|---|
| **SP (SetPoint)** | Caudal deseado, definido por el usuario mediante un potenciómetro. |
| **PV (Process Variable)** | Caudal real, medido por el sensor de flujo. |
| **Error (E)** | Diferencia `SP − PV`. |
| **PWM** | Señal de ancho de pulso (0–255) aplicada a la bomba a través del puente H. |
| **Kp, Ki, Kd** | Ganancias proporcional, integral y derivativa del controlador. |
| **Ts** | Período de muestreo del controlador digital (0.5 s en este proyecto). |
| **Anti-Windup** | Técnica para evitar la acumulación excesiva del término integral cuando el actuador está saturado. |
| **FOPDT** | Modelo de primer orden con tiempo muerto, usado para representar la dinámica de la planta. |
| **Factor K (calibración)** | Pulsos por litro reales del sensor, obtenidos por método volumétrico y almacenados en EEPROM. |
| **Lazo cerrado** | Configuración de control donde la salida se realimenta para corregir el error respecto a la referencia. |

<div class="pagebreak"></div>

# Capítulo III. Marco Metodológico

## 3.1 Tipo y Diseño de la Investigación

El proyecto se enmarca dentro de la modalidad de **proyecto factible / investigación de tipo
tecnológico-aplicada**, ya que su propósito es diseñar, construir y validar una solución concreta
(un prototipo funcional) a un problema técnico identificado, en lugar de generar únicamente
conocimiento teórico. El diseño de la investigación es de **campo experimental**: las variables
del sistema (caudal, error, PWM) se miden directamente sobre el prototipo físico, y las
conclusiones se derivan de la observación del comportamiento real del equipo, no de una simulación
exclusivamente.

## 3.2 Fases de Desarrollo

El desarrollo del proyecto se organizó en cinco fases:

**Fase I — Caracterización de la planta.** Pruebas en lazo abierto con distintos niveles de PWM
(25%, 50%, 75%, 100%), registrando el caudal resultante y el tiempo de estabilización, con el fin
de obtener la curva característica de la bomba y estimar los parámetros FOPDT.

**Fase II — Implementación del sistema de medición.** Integración del sensor de flujo con el
Arduino mediante interrupciones por hardware, conversión de pulsos a L/min, y validación de la
exactitud de la medición (posteriormente perfeccionada mediante la calibración volumétrica, §4.4).

**Fase III — Implementación del control PI.** Desarrollo del algoritmo de control: lectura del
SetPoint, lectura del flujo real, cálculo del error, acción proporcional, acción integral y
generación de la señal PWM, con protección Anti-Windup.

**Fase IV — Sintonización.** Ajuste de las ganancias Kp y Ki mediante los métodos de Ziegler-
Nichols y ajuste experimental en campo (potenciómetros dedicados, sin necesidad de reprogramar el
firmware).

**Fase V — Validación.** Verificación del seguimiento de referencia ante cambios de SetPoint,
evaluación del rechazo de perturbaciones (obstrucción parcial de la tubería) y comprobación del
algoritmo Anti-Windup ante saturación prolongada.

## 3.3 Materiales y Equipos

| # | Componente | Cant. | Especificación | Designador |
|---|---|---|---|---|
| 1 | Arduino Uno R3 | 1 | ATmega328P | U1 |
| 2 | Sensor de flujo GFS401 | 1 | 0.3–6 L/min, Hall, 5V | S1 |
| 3 | Bomba DC 12V | 1 | ~300–800 mA | M1 |
| 4 | Módulo puente H L298N | 1 | 2A por canal | U2 |
| 5 | LCD 16×2 + módulo I2C | 1 | HD44780 + PCF8574, dir. 0x27 | LCD1 |
| 6 | Potenciómetro 10 kΩ (SetPoint) | 1 | Lineal | RV1 |
| 7 | Potenciómetro 10 kΩ (Kp) | 1 | Lineal | RV2 |
| 8 | Potenciómetro 10 kΩ (Ki) | 1 | Lineal | RV3 |
| 9 | Potenciómetro 10 kΩ (Kd) | 1 | Lineal | RV4 |
| 10 | Pulsador momentáneo | 1 | N.O., 12×12 mm | SW1 |
| 11 | Fuente de alimentación 12V | 1 | ≥1A | — |
| 12 | Protoboard | 1 | 830 puntos | — |
| 13 | Diodo 1N4007 + capacitor 100 µF | 1 c/u | Protección/filtro | — |

Costo estimado del prototipo: **entre 36 y 66 USD** (detalle completo en Anexo A —
`hardware/bom/bill-of-materials.md`).

## 3.4 Técnicas e Instrumentos de Recolección de Datos

- **Monitor serial / registro de datos:** el firmware transmite telemetría (`SP`, `PV`, `Error`,
  `PWM`, `KP/KI/KD`, litros totales, factor `K` y estado de calibración) cada segundo por puerto
  serie. El script `scripts/python/log_datos.py` captura esta salida a un archivo CSV, y
  `scripts/python/graficar_respuesta.py` genera las gráficas de respuesta del sistema.
- **Multímetro digital:** verificación de continuidad y niveles de voltaje durante el montaje.
- **Envase graduado y cronómetro:** instrumentos del método volumétrico de calibración del sensor
  (§4.4) y de caracterización de la planta (Fase I).
- **Procedimiento de validación estructurado** (`test/integration/procedimiento-validacion.md`):
  define las pruebas de escalón, rechazo de perturbaciones, rango completo y Anti-Windup, con sus
  criterios de aceptación cuantitativos (ver §4.6).

<div class="pagebreak"></div>

# Capítulo IV. Desarrollo y Resultados

## 4.1 Arquitectura General del Sistema

El sistema está compuesto por un lazo de control con la siguiente estructura funcional: el usuario
define el SetPoint mediante un potenciómetro; el controlador PI discreto, ejecutado en el Arduino,
calcula la señal de control a partir del error entre el SetPoint y el caudal medido; esa señal se
escala a PWM y se envía al puente H, que acciona la bomba; el sensor de flujo mide el caudal real y
lo realimenta al controlador, cerrando el lazo. Las ganancias del controlador y la calibración del
sensor se ajustan íntegramente por hardware (potenciómetros y pulsador), sin necesidad de una
computadora conectada durante la operación normal.

| Componente | Función |
|---|---|
| Arduino Uno (U1) | Ejecuta el algoritmo de control y gestiona la interfaz de usuario |
| GFS401 (S1) | Sensor de flujo, retroalimentación del lazo (0.3–6 L/min) |
| Bomba DC (M1) | Actuador, genera el flujo de agua |
| Puente H L298N (U2) | Driver de potencia, convierte la señal PWM en velocidad de la bomba |
| Potenciómetros (RV1–RV4) | Entradas analógicas: SetPoint y ganancias Kp, Ki, Kd |
| Pulsador (SW1) | Navegación entre fases y pantallas; acceso a la calibración |
| LCD 16×2 + I2C (LCD1) | Visualización de variables del sistema |

Las secciones §4.2 y §4.3 presentan, respectivamente, el diagrama eléctrico/electrónico formal y
el diagrama de flujo del algoritmo, ambos elaborados como entregables específicos de este proyecto
en respuesta a observaciones puntuales recibidas durante la evaluación de la Semana 13.

<div class="pagebreak"></div>

## 4.2 Diagrama Eléctrico y Electrónico

El esquemático se presenta por bloques con nombres de red (net labels), usando símbolos
electrónicos estándar (resistencia variable con cursor para los potenciómetros, símbolo de motor,
tierra, cajas de circuito integrado con pines rotulados) y designadores de referencia (`U1`, `U2`,
`M1`, `S1`, `RV1`–`RV4`, `SW1`, `LCD1`).

### 4.2.1 U1 — Arduino Uno (pinout central)

![U1 Arduino Uno](../assets/diagramas/elec-u1-arduino.svg)

### 4.2.2 RV1–RV4 — Potenciómetros (SetPoint, Kp, Ki, Kd)

![Potenciómetros](../assets/diagramas/elec-potenciometros.svg)

### 4.2.3 S1 — Sensor de flujo GFS401

![Sensor GFS401](../assets/diagramas/elec-sensor-gfs401.svg)

### 4.2.4 SW1 — Pulsador de navegación

![Pulsador](../assets/diagramas/elec-pulsador.svg)

No se necesita resistencia externa: el firmware configura el pin D3 como `INPUT_PULLUP`
(resistencia interna ~30 kΩ).

### 4.2.5 LCD1 — Pantalla LCD 16×2 con módulo I2C

![LCD I2C](../assets/diagramas/elec-lcd-i2c.svg)

### 4.2.6 U2 — Puente H L298N y M1 — Bomba DC

![L298N y bomba](../assets/diagramas/elec-l298n-bomba.svg)

`IN1 = HIGH`, `IN2 = LOW` fijos en firmware (un solo sentido de giro); la velocidad se controla
exclusivamente con PWM en `ENA`.

### 4.2.7 Tabla de conexiones

| Pin Arduino (U1) | Conectado a | Modo | Nota |
|---|---|---|---|
| D2 | S1.OUT (amarillo) | INPUT, interrupción RISING | Cuenta de pulsos del sensor |
| D3 | SW1 | INPUT_PULLUP | Antirrebote 50 ms |
| D7 | U2.IN1 | OUTPUT | Fijo en HIGH |
| D8 | U2.IN2 | OUTPUT | Fijo en LOW |
| D9 | U2.ENA | OUTPUT PWM | Velocidad de la bomba (0–255) |
| A0 | RV1.tap (SetPoint) | INPUT ANALOG | 0.0–0.8 L/min |
| A1 | RV2.tap (Kp) | INPUT ANALOG | 0.1–10.0 |
| A2 | RV3.tap (Ki) | INPUT ANALOG | 0.0–5.0 |
| A3 | RV4.tap (Kd) | INPUT ANALOG | 0.0–2.0 |
| A4 (SDA) / A5 (SCL) | LCD1 | I2C | Bus compartido |
| 5V / GND / Vin | Distribución de alimentación | — | Ver §4.2.8 |

### 4.2.8 Alimentación

| Componente | Voltaje | Corriente estimada |
|---|---|---|
| U1 Arduino Uno | 5V (vía Vin 7–12V) | ~50 mA |
| S1 GFS401 | 5V | ~10 mA |
| LCD1 | 5V | ~100 mA |
| RV1–RV4 (c/u) | 5V | ~0.5 mA |
| M1 Bomba DC | 12V | 300–1000 mA |
| U2 L298N (lógica) | 12V | ~20 mA |

Se recomienda una **fuente 12V dedicada** para la bomba, tierra común entre fuente y controlador,
diodo flyback 1N4007 en paralelo a M1 y un capacitor de 100 µF cerca de U2 para filtrar picos.

<div class="pagebreak"></div>

## 4.3 Diagrama de Flujo del Algoritmo

A diferencia de una descripción en código fuente, el algoritmo se documenta aquí mediante un
**diagrama de flujo** (terminadores, procesos y decisiones), construido directamente a partir del
firmware activo (`src/firmware/control-caudal.ino`), con verificación explícita de que corresponde
al funcionamiento real del sistema.

*(Figura — página siguiente. Fuente editable: `assets/diagramas/diagrama-flujo.mmd`)*

El diagrama cubre dos bloques: la **máquina de estados principal** (arranque, confirmación,
espera y control en lazo cerrado) y la fase de **calibración volumétrica** (`FASE_CAL`),
accesible desde el estado de diagnóstico manteniendo el pulsador presionado 2 segundos.

### Correspondencia diagrama ↔ código

| Bloque del diagrama | Función en el firmware | Nota |
|---|---|---|
| Arranque / carga de K | `setup()`, `cargar_k_eeprom()` | Carga el factor de calibración guardado o el valor por defecto |
| Diagnóstico | `loop_diagnostico()` | Bomba cicla ON/OFF; 4 pantallas de chequeo, incluida la lectura de pulsos/segundo |
| Confirmación / espera | `loop_btn_ok()`, `loop_confirmar()`, `loop_espera()` | Secuencia de arranque antes de iniciar el control |
| Control en lazo cerrado | `loop_control()` | Ejecuta cada `Ts = 0.5 s`: lectura de SetPoint, cálculo de caudal, error, PID y PWM |
| Calibración volumétrica | `loop_cal()` (`CAL_VERTIENDO` → `CAL_VOLUMEN` → `CAL_DONE`) | Vertido cronometrado, marcado del volumen real y cálculo de `K = pulsos / volumen` |

**Conclusión de verificación:** el diagrama corresponde 1:1 con el algoritmo implementado en la
versión activa del firmware (v4.2), incluyendo la fase de calibración, que no existía en versiones
anteriores del proyecto.

<div class="pagebreak"></div>

## 4.4 Calibración Volumétrica del Sensor

El factor de conversión pulsos→litros del sensor GFS401 no se tomó del valor nominal de fábrica,
por la sospecha (detectada en sesiones de desarrollo previas) de que el valor que hacía coincidir
la lectura con el volumen real no correspondía a una calibración genuina del sensor, sino que
compensaba en parte ruido de conteo. Para resolverlo, el firmware implementa una **calibración
volumétrica operada íntegramente por hardware**:

1. Desde el estado de diagnóstico, mantener el pulsador presionado 2 segundos para entrar al modo
   de calibración.
2. La bomba vierte automáticamente durante un tiempo fijo (10 s) mientras se cuentan los pulsos
   del sensor.
3. El usuario mide el volumen real recogido en un envase graduado y lo marca girando el
   potenciómetro de SetPoint (reinterpretado como entrada de volumen únicamente en este modo).
4. Una pulsación corta calcula `K = pulsos / volumen`, lo guarda en memoria no volátil (EEPROM) y
   el sistema vuelve al estado de diagnóstico usando ese factor calibrado en adelante.

**Estado de esta actividad:** el procedimiento está implementado y verificado por compilación
(§4.7), pero **la ejecución real sobre el hardware, con evidencia fotográfica y de registro
serial, está pendiente de completarse** — ver `docs/demostracion-calibracion-v4.2.md`, donde se
deja preparada la plantilla de resultados (pulsos contados, volumen medido, factor `K` obtenido y
comparación contra el valor por defecto) para completarla en cuanto se realice la demostración
física. Esta actividad se retoma como recomendación explícita en el Capítulo V.

## 4.5 Interfaz Hombre-Máquina (HMI)

En el estado de control, el usuario navega entre cuatro pantallas mediante pulsaciones cortas del
único pulsador disponible; en todas ellas el lazo de control sigue activo:

| # | Pantalla | Contenido |
|---|---|---|
| 0 | Principal | `SP:0.40 L/min` / `PV:0.38 L/min` — solo SetPoint y variable de proceso, cada uno con su unidad |
| 1 | Litros | Contador de litros totales acumulados desde el inicio del control |
| 2 | Estado | Error de control (E) y PWM aplicado a la bomba |
| 3 | Ganancias | Kp, Ki y Kd en vivo — el usuario puede ajustarlas girando los potenciómetros y observar el efecto inmediato sobre la bomba |

Esta organización responde directamente a la observación recibida sobre la pantalla principal:
antes mostraba varias variables simultáneamente (SetPoint, variable de proceso, error y litros),
lo que resultaba confuso; en la versión actual, la pantalla principal solo muestra SetPoint y
variable de proceso, y el resto de la información se distribuye en pantallas dedicadas.

## 4.6 Procedimiento de Pruebas y Validación

El procedimiento de validación (`test/integration/procedimiento-validacion.md`) define cuatro
pruebas con criterios de aceptación cuantitativos:

| Prueba | Descripción | Criterio de aceptación |
|---|---|---|
| 1. Respuesta al escalón | Cambio brusco de SetPoint, registro de la respuesta 30 s | Tr < 5 s, Mp < 20%, Ts < 15 s, Ess < 0.3 L/min |
| 2. Rechazo de perturbaciones | Obstrucción parcial de la tubería durante 5 s | Desviación máx. < 1.0 L/min, recuperación < 8 s |
| 3. Rango completo | Barrido del SetPoint de mínimo a máximo y viceversa | Error < 0.5 L/min en todo el rango, sin oscilaciones sostenidas |
| 4. Anti-Windup | Obstrucción total prolongada (10 s) y liberación abrupta | Sin sobreimpulso excesivo (> 2 L/min), estabiliza en < 10 s |

### Registro de resultados

| Prueba | Tr (s) | Mp (%) | Ts (s) | Ess (L/min) | Observaciones |
|---|---|---|---|---|---|
| 1. Escalón | *(pendiente)* | *(pendiente)* | *(pendiente)* | *(pendiente)* | Pendiente de ejecución en hardware real |
| 2. Perturbación | — | — | *(pendiente)* | *(pendiente)* | Pendiente de ejecución en hardware real |
| 3. Rango completo | — | — | — | — | Pendiente de ejecución en hardware real |
| 4. Anti-Windup | — | — | *(pendiente)* | *(pendiente)* | Pendiente de ejecución en hardware real |

## 4.7 Resultados Obtenidos y Estado Actual

Con honestidad respecto al estado real del proyecto al momento de este informe:

**Verificado:**
- El firmware de la versión activa (v4.2) **compila sin advertencias** (`g++ -Wall -Wextra`,
  verificado con stubs de Arduino) y las **14 pruebas unitarias del controlador PI pasan
  correctamente** (`test/unit/test_pi_controller.cpp`, 14/14 PASS).
- Las dos copias del firmware que debe mantener el proyecto —`src/firmware/` y
  `ArduinoIDEcontrol-caudal/control-caudal/`— son **idénticas** (verificado con `diff`).
- El diagrama de flujo (§4.3) fue verificado línea por línea contra el código fuente real.
- El diagrama eléctrico (§4.2) fue verificado contra las constantes de pines definidas en
  `src/firmware/config.h`.

**Pendiente de ejecución física** (ver recomendaciones, Capítulo V):
- Carga del firmware v4.2 al Arduino real y verificación en hardware.
- Ejecución de la calibración volumétrica con evidencia fotográfica y de registro serial (§4.4).
- Ejecución del procedimiento de pruebas y validación con datos reales (§4.6): tiempos de subida,
  sobreimpulso, tiempo de establecimiento y error estacionario aún no han sido medidos sobre el
  prototipo, por lo que se documentan como pendientes en lugar de presentar cifras no verificadas.

<div class="pagebreak"></div>

# Capítulo V. Conclusiones y Recomendaciones

## 5.1 Conclusiones

1. Se diseñó e implementó un sistema de control de caudal en lazo cerrado basado en un
   controlador PI digital, capaz de regular automáticamente la velocidad de una bomba DC para
   mantener un caudal de referencia ajustable por el usuario.
2. El sistema aplica de forma integrada varios conceptos de la Teoría Moderna de Control:
   modelado FOPDT de la planta, discretización del controlador, protección Anti-Windup mediante
   clamping del término integral, y sintonización de ganancias por métodos estándar
   (Ziegler-Nichols) combinada con ajuste experimental en campo.
3. Toda la interacción operativa del equipo —SetPoint, ganancias y calibración del sensor— se
   logró implementar **enteramente por hardware** (un pulsador y cuatro potenciómetros), sin
   requerir una computadora conectada durante la operación normal, lo que simplifica su uso como
   equipo de demostración.
4. Se documentó formalmente el sistema mediante un diagrama eléctrico/electrónico con simbología y
   designadores de referencia estándar, y un diagrama de flujo del algoritmo verificado
   explícitamente contra el código fuente real — ambos generados como respuesta directa a
   observaciones recibidas durante la evaluación del proyecto.
5. El proyecto, en su estado actual, tiene su diseño y su firmware **verificados por compilación y
   pruebas unitarias**, pero **aún no cuenta con evidencia de ejecución física completa**
   (calibración demostrada y pruebas de validación con datos medidos), lo cual se reconoce
   explícitamente como el trabajo pendiente más importante antes de considerar el proyecto
   cerrado.

## 5.2 Recomendaciones

1. **Cargar el firmware v4.2 al hardware real** y confirmar en la pantalla de diagnóstico que el
   sensor efectivamente cuenta pulsos con la bomba encendida, antes de continuar con cualquier
   otra prueba.
2. **Ejecutar la calibración volumétrica** descrita en el §4.4, registrando evidencia fotográfica
   y el log serial del proceso, y completar `docs/demostracion-calibracion-v4.2.md` con los datos
   reales obtenidos (pulsos, volumen, factor K, comparación contra el valor por defecto).
3. **Ejecutar el procedimiento de pruebas y validación** (§4.6) sobre el prototipo ya calibrado, y
   completar la tabla de resultados con las métricas realmente medidas (Tr, Mp, Ts, Ess), en lugar
   de dejarlas como pendientes.
4. **Re-sintonizar Kp y Ki** una vez confirmado que el sensor mide con el factor K calibrado, dado
   que las ganancias por defecto se fijaron con el valor de conteo anterior (sospechoso de estar
   compensando ruido, no una calibración real).
5. Como trabajo futuro más allá del alcance actual, evaluar la incorporación de un término
   derivativo activo (actualmente implementado en el código pero con ganancia por defecto en
   cero) una vez que el ruido de medición esté caracterizado, y considerar un sensor con
   calibración certificada si el proyecto migrara de prototipo educativo a una aplicación de
   mayor exigencia metrológica.

<div class="pagebreak"></div>

# Referencias Bibliográficas

1. Åström, K. J., & Hägglund, T. (2006). *Advanced PID Control*. ISA Society.
2. Ogata, K. (2010). *Modern Control Engineering* (5th ed.). Prentice Hall.
3. Smith, C. A., & Corripio, A. B. (2005). *Principles and Practice of Automatic Process Control*
   (3rd ed.). Wiley.
4. Ziegler, J. G., & Nichols, N. B. (1942). Optimum settings for automatic controllers. *ASME
   Transactions*, 64, 759–768.
5. Wang, L. (2020). *PID Controller Implementation with Anti-windup Mechanisms*. RMIT University.
6. Rhinehart, R. R. (2016). Testing a first-order plus deadtime model. *Control Global*.
7. Mantech. *YF-S401 High Precision PVC Water Flow Sensor Datasheet*.
   https://www.mantech.co.za/Datasheets/Products/YF-S401_SEA.pdf
8. DFRobot. *Water Flow Sensor SEN0216 (YF-S401)*. https://wiki.dfrobot.com/sen0216/
9. APMonitor. *First Order Plus Dead Time (FOPDT)*.
   https://apmonitor.com/pdc/index.php/Main/FirstOrderSystems
10. MathWorks. *PI Controller with Integral Anti-Windup*.
    https://www.mathworks.com/help/sps/ref/picontrollerwithintegralantiwindupdiscreteorcontinuous.html
11. Analog Devices. *Implementation of PI Controllers*. Application Note ADSP-21990.
12. OptiControls. *Ziegler-Nichols Closed-Loop Tuning Method*.
    https://blog.opticontrols.com/archives/133

<div class="pagebreak"></div>

# Anexos

**Anexo A.** Lista completa de materiales y costos — `hardware/bom/bill-of-materials.md`.

**Anexo B.** Manual de usuario y manual de montaje — `docs/manual-usuario.md`,
`docs/manual-montaje.md`.

**Anexo C.** Manual de demostración para la evaluación docente — `docs/manual-demo.md`.

**Anexo D.** Código fuente del firmware (repositorio del proyecto, `src/firmware/`). Conforme a
la observación recibida de sustituir el código fuente por su diagrama de flujo dentro del cuerpo
del informe (§4.3), el código no se transcribe aquí; queda disponible en el repositorio del
proyecto para su revisión directa si el evaluador lo requiere.

**Anexo E.** Bitácora de desarrollo del proyecto — `sesiones/sesiones.md` (registro sesión por
sesión de decisiones técnicas, problemas encontrados y su resolución).
