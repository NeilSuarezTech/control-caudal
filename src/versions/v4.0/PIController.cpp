#include "PIController.h"

// ============================================================
// Constructor: Guarda todos los parámetros y pone el
// controlador en cero (sin error acumulado, sin salida previa)
// KD arranca en 0 — el controlador se comporta como PI puro
// hasta que algo llame a setKd() (pantalla de ajuste KD)
// ============================================================
PIController::PIController(float kp, float ki, float ts,
                           float out_min, float out_max)
    : _kp(kp), _ki(ki), _kd(0.0),
      _ts(ts),
      _out_min(out_min), _out_max(out_max),
      _integral(0.0), _out_prev(0.0), _pv_prev(0.0) {}

// ============================================================
// reset: Vuelve el controlador a su estado inicial
// Sirve para empezar de cero cuando se cambia el SetPoint
// de forma brusca, evitando acumulaciones anteriores. También
// limpia _pv_prev para que el siguiente cálculo de KD no derive
// contra una medición vieja.
// ============================================================
void PIController::reset() {
    _integral = 0.0;   // Olvidamos el error acumulado
    _out_prev = 0.0;    // Olvidamos la salida anterior
    _pv_prev  = 0.0;    // Olvidamos la medición anterior (termino D)
}

// ============================================================
// setGains: Permite cambiar KP y KI en pleno funcionamiento
// Útil para hacer ajustes finos sin reprogramar. No resetea el
// integral: en v4.0 se llama en cada ciclo mientras el usuario
// gira los potenciometros KP/KI (pantalla en vivo), y resetear
// en cada lectura impediria ver el comportamiento en regimen.
// ============================================================
void PIController::setGains(float kp, float ki) {
    _kp = kp;
    _ki = ki;
}

// ============================================================
// setKd: Permite cambiar KD en pleno funcionamiento, igual que
// setGains() pero para la ganancia derivativa. Tampoco resetea
// nada, por la misma razon: se llama cada ciclo en la pantalla
// de ajuste KD para poder observar el efecto en vivo.
// ============================================================
void PIController::setKd(float kd) {
    _kd = kd;
}

// ============================================================
// compute: El corazón del controlador PID
// Aquí es donde se decide cuánto caudal pedirle a la bomba
//
// Paso a paso:
//  1. Calcula el error (lo que queremos - lo que tenemos)
//  2. Acumula ese error en el tiempo (parte integral)
//  3. Calcula el termino derivativo sobre measurement (no sobre
//     error, para no generar un pico cuando cambia el SetPoint)
//  4. Calcula la salida: KP×error + integral + termino D
//  5. Ajusta la salida al rango de salida (out_min a out_max)
//  6. Anti-Windup: si la bomba ya está al máximo o mínimo,
//     el error acumulado no puede seguir creciendo sin control
//
// Anti-Windup:
//  Imagina que pides mas caudal del que la bomba puede dar. El
//  error siempre es positivo y el integral acumula sin parar.
//  Cuando bajas el SetPoint, el integral acumulado haría que la
//  bomba se quede acelerada por varios segundos de más. El
//  anti-windup evita esto limitando cuánto puede crecer el
//  integral — y con KD en la ecuación, ese límite tiene que
//  descontar tambien el aporte del termino derivativo, si no el
//  clamp queda calculado para una salida que ya no corresponde.
// ============================================================
float PIController::compute(float setpoint, float measurement) {
    // Paso 1: ¿Cuánto falta o cuánto sobra?
    // Si setpoint = 0.6 y measurement = 0.4, error = +0.2 (falta caudal)
    // Si setpoint = 0.6 y measurement = 0.8, error = -0.2 (sobra caudal)
    float error = setpoint - measurement;

    // Paso 2: Acumulamos el error en el tiempo
    // Cuanto más tiempo pase con error, más crece este acumulador
    _integral += _ki * _ts * error;

    // Paso 3: Termino derivativo, sobre la medicion (no el error)
    // Si measurement sube rapido, d_term se vuelve negativo y frena
    // la salida antes de que el error termine de cerrarse.
    float d_term = -_kd * (measurement - _pv_prev) / _ts;
    _pv_prev = measurement;

    // Paso 4: Calculamos la salida total del controlador
    float out = _kp * error + _integral + d_term;

    // Paso 5: Nos aseguramos de que la salida esté entre los limites
    // Si el cálculo diera mas que out_max, lo dejamos en out_max
    // Si el cálculo diera menos que out_min, lo dejamos en out_min
    out = clamp(out, _out_min, _out_max);

    // Paso 6: Anti-Windup
    // Ajustamos el integral para que no pueda crecer más allá
    // de lo que la bomba puede responder, descontando tambien
    // lo que ya aporta el termino derivativo en este ciclo
    _integral = clamp(_integral, _out_min - _kp * error - d_term,
                      _out_max - _kp * error - d_term);

    // Guardamos la salida para referencia futura
    _out_prev = out;

    // Devolvemos la salida (en L/min), lista para escalar a PWM
    return out;
}

// ============================================================
// getIntegral: Muestra el error acumulado actual
// Sirve para diagnosticar si el integral está muy alto
// ============================================================
float PIController::getIntegral() const {
    return _integral;
}

// ============================================================
// clamp: Función auxiliar que mantiene un valor dentro de
// un rango. Si el valor se pasa del límite, lo recorta.
//
// Ejemplos:
//  clamp(150, 0, 255) → 150  (está dentro del rango)
//  clamp(300, 0, 255) → 255  (se pasó, lo recortamos)
//  clamp(-10, 0, 255) → 0    (está debajo, lo subimos)
// ============================================================
float PIController::clamp(float value, float min, float max) const {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}
