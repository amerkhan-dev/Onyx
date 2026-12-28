#include "pid.h"

PID::PID(float kp) : kp_(kp) {}
float PID::update(float setpoint, float measurement, float dt) {
    (void)dt;

float error = setpoint - measurement; // distance from target to spot
return error * kp_; // turn harder the further off we are

}

