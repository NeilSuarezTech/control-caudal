#ifndef PI_CONTROLLER_H
#define PI_CONTROLLER_H

// ============================================================
// Controlador PI (Proporcional + Integral)  —  sin cambios v1.0 → v2.0
// ============================================================
// La lógica del controlador es correcta y no necesita modificación.
// Los cambios de v2.0 están en la capa de lectura del sensor
// (filtro paso bajo) y en el escalado de salida (zona muerta).
// ============================================================

class PIController {
public:
    PIController(float kp, float ki, float ts,
                 float out_min, float out_max);

    float compute(float setpoint, float measurement);
    void  reset();
    void  setGains(float kp, float ki);
    float getIntegral() const;

private:
    float _kp, _ki;
    float _ts;
    float _out_min;
    float _out_max;
    float _integral;
    float _out_prev;

    float clamp(float value, float min, float max) const;
};

#endif
