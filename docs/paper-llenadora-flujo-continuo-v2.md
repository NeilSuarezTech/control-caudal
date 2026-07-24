<style>
html, body, .markdown-body { margin: 0 !important; padding: 0 !important; }
body { font-family: "Times New Roman", Georgia, serif; font-size: 10pt; color: #111; }
.titlewrap { text-align: center; margin: 0 !important; padding-top: 0 !important; margin-bottom: 0.6em; }
.titlewrap h1 { font-size: 18pt; margin: 0 !important; padding: 0 !important; line-height: 1.25; }
.titlewrap .authors { font-size: 10pt; font-weight: bold; }
.titlewrap .authors div { margin: 0; }
.versionbadge { display: inline-block; background: #222; color: #fff; font-size: 9pt; padding: 1px 8px; border-radius: 3px; margin-left: 6px; vertical-align: middle; }
.abstract { font-size: 9.5pt; margin: 0.8em 0 1em 0; }
.abstract b { font-style: normal; }
.cols { column-count: 2; column-gap: 22px; column-rule: 1px solid #ccc; text-align: justify; }
.cols h2 { font-size: 11pt; text-align: center; text-transform: uppercase; margin: 1em 0 0.4em 0; break-after: avoid; }
.cols h3 { font-size: 10pt; font-style: italic; margin: 0.8em 0 0.2em 0; break-after: avoid; }
.cols p { margin: 0 0 0.6em 0; }
.cols ul { margin: 0 0 0.6em 1.1em; padding: 0; }
.fullfig { column-span: all; text-align: center; margin: 0.8em 0; page-break-inside: avoid; }
.fullfig img { max-width: 92%; }
.fullfig .cap { font-size: 9pt; font-weight: bold; margin-top: 0.3em; }
table { border-collapse: collapse; font-size: 8.7pt; width: 100%; margin: 0.4em 0; }
th, td { border: 1px solid #444; padding: 2px 5px; }
code { font-size: 8.7pt; background: #f2f2f2; padding: 0 2px; }
.biblio { font-size: 9pt; }
.biblio li { margin-bottom: 0.4em; }
.note-version { font-size: 8.5pt; color: #555; text-align: center; margin-bottom: 1em; }
</style>

<div class="titlewrap">
<h1>LLENADORA DE FLUJO CONTINUO CONTROLADA POR PID <span class="versionbadge">V2</span></h1>
<div class="authors">
<div>JOSE SALAS</div>
<div>NEIL SUAREZ</div>
</div>
</div>

<p class="note-version">Versión 2 — actualiza el diagrama de flujo y el diagrama eléctrico/electrónico de la
versión original conforme a las observaciones recibidas durante la evaluación (Semana 13), y describe
la calibración volumétrica embebida incorporada en el firmware v4.2. La versión original de este paper
se conserva sin modificar como registro histórico.</p>

<div class="abstract">
<b>Resumen — </b>Este artículo presenta la versión 2 del sistema de llenado de flujo continuo controlado
por un algoritmo PI/PID discreto sobre Arduino Uno. Respecto a la versión original, se corrigen dos
entregables gráficos observados por el docente: el diagrama de flujo, ahora derivado y verificado línea
por línea contra el firmware realmente implementado (incluyendo la fase de calibración volumétrica,
ausente en la v1), y el diagrama eléctrico/electrónico, reconstruido con simbología de componentes
real y designadores de referencia en lugar de una captura de protoboard. Se añade además la
descripción de la calibración volumétrica embebida (100% por hardware) que permite obtener el factor
real de pulsos por litro del sensor de flujo, reemplazando el valor de fábrica usado en la versión
anterior.
</div>

<div class="cols">

## Introducción

La versión original de este trabajo (V1) presentó un sistema de llenado de flujo continuo con control
PID sobre Arduino, capaz de regular una bomba sumergible mediante PWM a partir de la lectura de un
sensor de flujo por efecto Hall (YFS401/GFS401). Tras la evaluación del proyecto, se recibieron
observaciones puntuales sobre dos de los entregables gráficos: (1) el diagrama de flujo no
correspondía con precisión al algoritmo realmente implementado en el firmware, y (2) el diagrama del
circuito, presentado como una captura de protoboard, carecía de simbología electrónica formal y de
designadores de referencia. Adicionalmente, se observó que la calibración del sistema nunca se
demostró con evidencia.

Esta segunda versión del paper corrige puntualmente esos tres aspectos, manteniendo intacto el resto
del contenido técnico de la V1 (arquitectura general, componentes, teoría de control PID), que
permanece válido.

## Materiales del Sistema

El sistema conserva los mismos componentes de la V1: un Arduino Uno como núcleo de procesamiento; un
sensor de flujo GFS401/YFS401 (efecto Hall) para la retroalimentación del caudal; una bomba sumergible
de 12V como actuador; un puente H para el manejo de potencia; una pantalla LCD 16×2 con módulo I2C
para la interfaz de usuario; cuatro potenciómetros (SetPoint, Kp, Ki, Kd); y un pulsador como entrada
discreta principal para la navegación de la máquina de estados.

## Control PID

Se mantiene la formulación de control PID descrita en la V1: la acción proporcional (Kp) responde a la
magnitud del error actual; la acción integral (Ki) elimina el error de estado estacionario acumulando
el error en el tiempo; y la acción derivativa (Kd) amortigua la aproximación al setpoint, anticipando
la tasa de cambio del error. En la implementación de firmware actual, el término derivativo está
disponible y es ajustable por el usuario desde su propio potenciómetro, pero su ganancia por defecto es
cero, por lo que el sistema opera en la práctica como un controlador **PI** salvo que el operador active
manualmente la acción derivativa.

La protección **Anti-Windup** se implementa por saturación directa (clamping) del acumulador integral
dentro de los límites físicos de salida, evitando la acumulación excesiva del término integral cuando
la bomba está saturada.

## Calibración Volumétrica (nuevo en esta versión)

El factor de conversión pulsos→litros del sensor no se toma del valor nominal de fábrica. El firmware
incorpora un modo de calibración volumétrica operado **enteramente por hardware**, sin necesidad de una
computadora conectada:

1. Desde la fase de diagnóstico, mantener el pulsador presionado 2 segundos activa el modo de
   calibración.
2. La bomba vierte automáticamente durante un tiempo fijo mientras se cuentan los pulsos del sensor.
3. El usuario mide el volumen real recogido en un envase graduado y lo marca girando el potenciómetro
   de SetPoint, reinterpretado como entrada de volumen únicamente en este modo.
4. Una pulsación corta calcula el factor `K = pulsos / volumen`, lo guarda en memoria no volátil
   (EEPROM), y el sistema queda calibrado de forma persistente entre reinicios.

Esta funcionalidad responde directamente a la observación de que la calibración del sistema nunca se
demostró: queda ahora documentada como parte del algoritmo formal (Fig. 1) y su ejecución con evidencia
fotográfica se documenta por separado en el informe técnico completo del proyecto.

<div class="fullfig">

<p class="cap">Fig. 1 — página siguiente (diagrama a página completa por su nivel de detalle).</p>

<p class="cap">Fig. 1. Diagrama de flujo del algoritmo, verificado línea por línea contra el firmware
activo (v4.2). Corrige el diagrama de la versión 1, que no reflejaba con precisión el funcionamiento
real del sistema ni incluía la fase de calibración volumétrica.</p>

</div>

## Diagrama Eléctrico y Electrónico

A diferencia de la V1, que presentaba una captura del montaje en protoboard, esta versión utiliza
símbolos electrónicos estándar (resistencia variable con cursor para los potenciómetros, símbolo de
motor para la bomba, cajas de circuito integrado con pines rotulados) y designadores de referencia
(U1, U2, M1, S1, RV1–RV4, SW1, LCD1), consistentes con las conexiones reales definidas en el firmware.

<div class="fullfig">

![Pinout central del Arduino Uno (U1) con nombres de red hacia cada bloque](../assets/diagramas/elec-u1-arduino.svg)

<p class="cap">Fig. 2. Pinout del microcontrolador (U1), con nombres de red hacia cada bloque del
sistema. El diagrama completo por bloques (potenciómetros, sensor, puente H y bomba, pulsador, LCD) y
la tabla de conexiones se presentan en el documento técnico
<code>docs/diagrama-electrico-v4.2.pdf</code>.</p>

</div>

## Resultados y Estado Actual

Con honestidad respecto al estado del proyecto al momento de esta versión: el firmware compila sin
advertencias y las pruebas unitarias del controlador (14/14) pasan correctamente; el diagrama de flujo
(Fig. 1) fue verificado línea por línea contra el código fuente activo; el diagrama eléctrico (Fig. 2)
fue verificado contra la configuración real de pines. Queda pendiente de ejecución física —y se
documenta como tal, sin presentar cifras no verificadas— la calibración volumétrica con evidencia
fotográfica y el registro de las métricas de desempeño (tiempo de subida, sobreimpulso, tiempo de
establecimiento, error estacionario) sobre el prototipo ya calibrado.

## Conclusión

Esta versión 2 del artículo corrige puntualmente los dos entregables gráficos observados durante la
evaluación —diagrama de flujo y diagrama eléctrico/electrónico— y documenta la calibración volumétrica
embebida como parte formal del algoritmo del sistema. El resto del análisis técnico presentado en la
versión original permanece vigente: la correcta selección y sintonización de un controlador PI/PID
continúa siendo el factor determinante para equilibrar estabilidad, tiempo de respuesta y precisión
volumétrica en un sistema de transferencia de fluidos de bajo costo.

## Bibliografía

<ul class="biblio">
<li>Åström, K. J., & Hägglund, T. (2006). <i>Advanced PID Control</i>. Instrumentation, Systems, and
Automation Society.</li>
<li>Bolton, W. (2015). <i>Mechatronics: Electronic Control Systems in Mechanical and Electrical
Engineering</i> (6th ed.). Pearson.</li>
<li>Ogata, K. (2010). <i>Modern Control Engineering</i> (5th ed.). Prentice Hall.</li>
<li>Phillips, C. L., & Parr, J. M. (2010). <i>Signals, Systems, and Transforms</i> (4th ed.). Prentice
Hall.</li>
<li>Mantech. <i>YF-S401 High Precision PVC Water Flow Sensor Datasheet</i>.
https://www.mantech.co.za/Datasheets/Products/YF-S401_SEA.pdf</li>
</ul>

</div>
