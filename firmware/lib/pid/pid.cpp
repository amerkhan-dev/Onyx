#include "pid.h"

PID::PID(float kp, float kd) : kp_(kp), kd_(kd) {}
float PID::update(float setpoint, float measurement, float dt) {  // the "how much to steer?" button
    float error = setpoint - measurement;  // how far off we are, and which way
    float d = 0.0f;
    if (hasPrev_) {
        d = kd_ * (error - prevError_) / dt;

    }
        prevError_ = error;  // remember this error for next time
    hasPrev_ = true;  // now we have a last error
    return error * kp_ + d;  // steering = P + D
}  // end of update
