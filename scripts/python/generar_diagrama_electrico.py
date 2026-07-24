"""
Genera el diagrama electrico/electronico del sistema de control de caudal (v4.2)
con simbologia real de componentes (schemdraw) y nomenclatura de designadores
de referencia (U1, U2, M1, S1, RV1-RV4, SW1, LCD1).

Estilo: bloques con nombres de red (net labels) en vez de un unico esquema con
decenas de cables cruzados -- practica estandar en esquematicos con muchos
pines (equivalente a "page connectors" en esquemas multi-hoja). La tabla de
conexiones en docs/diagrama-electrico-v4.2.md completa la correspondencia
pin <-> red para cada bloque.

Salida: assets/diagramas/elec-*.svg (uno por bloque).
"""
import schemdraw
import schemdraw.elements as elm
from schemdraw.elements import Ic, IcPin

OUT = "assets/diagramas"
schemdraw.config(fontsize=11)


def save(d, name):
    d.save(f"{OUT}/{name}.svg")
    print("ok:", name)


# ------------------------------------------------------------------
# Figura A -- U1: Arduino Uno (pinout central con nombres de red)
# ------------------------------------------------------------------
with schemdraw.Drawing(show=False) as d:
    # Nota: en Ic, el primer pin de una lista de lado queda ABAJO y el
    # ultimo queda ARRIBA. Se agrupan GND/5V/Vin al fondo de cada lado
    # para no chocar con las etiquetas de las señales digitales/analogicas.
    pins = [
        IcPin(name="GND", side="L"),
        IcPin(name="5V", side="L"),
        IcPin(name="A0", side="L"),
        IcPin(name="A1", side="L"),
        IcPin(name="A2", side="L"),
        IcPin(name="A3", side="L"),
        IcPin(name="A4(SDA)", side="L"),
        IcPin(name="A5(SCL)", side="L"),
        IcPin(name="Vin", side="R"),
        IcPin(name="D2", side="R"),
        IcPin(name="D3", side="R"),
        IcPin(name="D7", side="R"),
        IcPin(name="D8", side="R"),
        IcPin(name="D9(PWM)", side="R"),
    ]
    u1 = d.add(Ic(pins=pins, size=(4.5, 7.5), label="U1\nArduino Uno\n(ATmega328P)"))
    a = u1.anchors

    d += elm.Line().at(a["D2"]).right().length(1.2).label("→ S1.OUT (GFS401)", loc="right", fontsize=9)
    d += elm.Line().at(a["D3"]).right().length(1.2).label("→ SW1 (pulsador)", loc="right", fontsize=9)
    d += elm.Line().at(a["D7"]).right().length(1.2).label("→ U2.IN1 (L298N)", loc="right", fontsize=9)
    d += elm.Line().at(a["D8"]).right().length(1.2).label("→ U2.IN2 (L298N)", loc="right", fontsize=9)
    d += elm.Line().at(a["D9(PWM)"]).right().length(1.2).label("→ U2.ENA (PWM bomba)", loc="right", fontsize=9)
    d += elm.Line().at(a["Vin"]).right().length(1.2).label("← +12V (fuente ext.)", loc="right", fontsize=9)

    d += elm.Line().at(a["A0"]).left().length(1.2).label("← RV1.tap (SetPoint)", loc="left", fontsize=9)
    d += elm.Line().at(a["A1"]).left().length(1.2).label("← RV2.tap (KP)", loc="left", fontsize=9)
    d += elm.Line().at(a["A2"]).left().length(1.2).label("← RV3.tap (KI)", loc="left", fontsize=9)
    d += elm.Line().at(a["A3"]).left().length(1.2).label("← RV4.tap (KD)", loc="left", fontsize=9)
    d += elm.Line().at(a["A4(SDA)"]).left().length(1.2).label("↔ LCD1.SDA", loc="left", fontsize=9)
    d += elm.Line().at(a["A5(SCL)"]).left().length(1.2).label("↔ LCD1.SCL", loc="left", fontsize=9)

    d += elm.Line().at(a["5V"]).left().length(1.2).label("+5V (a S1, LCD1, RV1-4)", loc="left", fontsize=9)
    d += elm.Line().at(a["GND"]).left().length(0.8)
    d += elm.Ground()

    save(d, "elec-u1-arduino")

# ------------------------------------------------------------------
# Figura B -- Potenciometros (RV1-RV4): SetPoint, KP, KI, KD
# ------------------------------------------------------------------
with schemdraw.Drawing(show=False) as d:
    datos = [
        ("RV1", "SetPoint -> A0", "0.0-0.8 L/min"),
        ("RV2", "KP -> A1", "0.1-10.0"),
        ("RV3", "KI -> A2", "0.0-5.0"),
        ("RV4", "KD -> A3", "0.0-2.0"),
    ]
    for i, (ref, tap_lbl, rango) in enumerate(datos):
        if i > 0:
            d.move(3.6, 0)
        p = d.add(elm.Potentiometer().up().label(f"{ref}\n10 kΩ", loc="left", fontsize=9))
        d += elm.Vdd().at(p.start).label("+5V", fontsize=9)
        d += elm.Ground().at(p.end)
        d += elm.Line().at(p.tap).right().length(1.0).label(f"{tap_lbl}\n({rango})", loc="right", fontsize=8)

    save(d, "elec-potenciometros")

# ------------------------------------------------------------------
# Figura C -- Sensor de flujo GFS401 (S1)
# ------------------------------------------------------------------
with schemdraw.Drawing(show=False) as d:
    pins = [
        IcPin(name="VCC", side="L"),
        IcPin(name="GND", side="L"),
        IcPin(name="OUT", side="R"),
    ]
    s1 = d.add(Ic(pins=pins, size=(5.6, 2.4), label="S1\nGFS401\n(sensor de flujo Hall)"))
    d += elm.Line().at(s1.VCC).left().length(1.0).label("+5V (rojo)", loc="left", fontsize=9)
    d += elm.Line().at(s1.GND).left().length(1.0)
    d += elm.Ground()
    d += elm.Line().at(s1.OUT).right().length(1.2).label("→ U1.D2 (INT0, RISING)\namarillo", loc="right", fontsize=9)
    save(d, "elec-sensor-gfs401")

# ------------------------------------------------------------------
# Figura D -- Pulsador (SW1)
# ------------------------------------------------------------------
with schemdraw.Drawing(show=False) as d:
    d += elm.Line().right().length(1.0).label("← U1.D3\n(INPUT_PULLUP)", loc="left", fontsize=9)
    btn = d.add(elm.Button().right().label("SW1", loc="top", fontsize=10))
    d += elm.Line().right().length(0.6)
    d += elm.Ground()
    save(d, "elec-pulsador")

# ------------------------------------------------------------------
# Figura E -- LCD 16x2 I2C (LCD1)
# ------------------------------------------------------------------
with schemdraw.Drawing(show=False) as d:
    pins = [
        IcPin(name="VCC", side="L"),
        IcPin(name="GND", side="L"),
        IcPin(name="SDA", side="R"),
        IcPin(name="SCL", side="R"),
    ]
    lcd = d.add(Ic(pins=pins, size=(3, 2.6), label="LCD1\nLCD 16x2 + I2C\n(0x27)"))
    d += elm.Line().at(lcd.VCC).left().length(1.0).label("+5V", loc="left", fontsize=9)
    d += elm.Line().at(lcd.GND).left().length(1.0)
    d += elm.Ground()
    d += elm.Line().at(lcd.SDA).right().length(1.2).label("→ U1.A4 (SDA)", loc="right", fontsize=9)
    d += elm.Line().at(lcd.SCL).right().length(1.2).label("→ U1.A5 (SCL)", loc="right", fontsize=9)
    save(d, "elec-lcd-i2c")

# ------------------------------------------------------------------
# Figura F -- Puente H L298N (U2) + Bomba DC (M1) + alimentacion 12V
# ------------------------------------------------------------------
with schemdraw.Drawing(show=False) as d:
    pins = [
        IcPin(name="V12", side="L"),
        IcPin(name="GND", side="L"),
        IcPin(name="ENA", side="L"),
        IcPin(name="IN1", side="L"),
        IcPin(name="IN2", side="L"),
        IcPin(name="OUT1", side="R"),
        IcPin(name="OUT2", side="R"),
    ]
    u2 = d.add(Ic(pins=pins, size=(3.8, 5.0), label="U2\nL298N\n(Puente H)"))

    d += elm.Line().at(u2.V12).left().length(1.0).label("+12V (fuente ext.)", loc="left", fontsize=9)
    d += elm.Line().at(u2.GND).left().length(1.0)
    d += elm.Ground()
    d += elm.Line().at(u2.ENA).left().length(1.2).label("← U1.D9 (PWM)", loc="left", fontsize=9)
    d += elm.Line().at(u2.IN1).left().length(1.2).label("← U1.D7", loc="left", fontsize=9)
    d += elm.Line().at(u2.IN2).left().length(1.2).label("← U1.D8", loc="left", fontsize=9)

    d += elm.Line().at(u2.OUT1).right().length(0.8).label("OUT1(+)", loc="top", fontsize=8)
    d += elm.Line().up().length(2.0)
    corner_top = d.here
    d += elm.Line().right().length(0.8)
    d += elm.Motor().right().label("M1\nBomba DC 12V", loc="top", fontsize=9)
    motor_end = d.here
    d += elm.Line().at(motor_end).down().length(2.0 + (corner_top[1] - u2.OUT2[1]))
    d += elm.Line().left().tox(u2.OUT2[0])
    d += elm.Line().to(u2.OUT2)
    d += elm.Label().at(((u2.OUT2[0] + u2.OUT1[0]) / 2 + 1.0, u2.OUT2[1])).label("OUT2(-)", fontsize=8)

    save(d, "elec-l298n-bomba")

print("Todas las figuras generadas en", OUT)
