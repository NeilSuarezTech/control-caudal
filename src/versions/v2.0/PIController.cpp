#include "PIController.h"

PIController::PIController(float kp, float ki, float ts,
                           float out_min, float out_max)
    : _kp(kp), _ki(ki), _ts(ts),
      _out_min(out_min), _out_max(out_max),
      _integral(0.0), _out_prev(0.0) {}

void PIController::reset() {
    _integral = 0.0;
    _out_prev = 0.0;
}

void PIController::setGains(float kp, float ki) {
    _kp = kp;
    _ki = ki;
}

float PIController::compute(float setpoint, float measurement) {
    float error = setpoint - measurement;

    _integral += _ki * _ts * error;

    float out = _kp * error + _integral;
    out = clamp(out, _out_min, _out_max);

    // Anti-windup por clamping condicional del integral
    _integral = clamp(_integral, _out_min - _kp * error,
                                 _out_max - _kp * error);

    _out_prev = out;
    return out;
}

float PIController::getIntegral() const {
    return _integral;
}

float PIController::clamp(float value, float min, float max) const {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}
