#ifndef PI_CONTROLLER_H
#define PI_CONTROLLER_H

// PIController - sin cambios respecto a v2.0
// Los ajustes de ganancia en campo se aplican desde control-caudal.ino
// usando pi.setGains(kp_nuevo, ki_nuevo) al salir del MODO_AJUSTE.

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
