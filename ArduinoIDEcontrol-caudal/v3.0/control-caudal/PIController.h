#ifndef PI_CONTROLLER_H
#define PI_CONTROLLER_H

class PIController {
public:
    PIController(float kp, float ki, float ts,
                 float out_min, float out_max);
    float compute(float setpoint, float measurement);
    void  reset();
    void  setGains(float kp, float ki);
    float getIntegral() const;
private:
    float _kp, _ki, _ts, _out_min, _out_max, _integral, _out_prev;
    float clamp(float value, float min, float max) const;
};

#endif
