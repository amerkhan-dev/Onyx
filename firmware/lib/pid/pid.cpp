#include "pid.h"  // bring in the PID class description so this file can fill it in

PID::PID(float kp, float kd, float ki) : kp_(kp), kd_(kd), ki_(ki) {}  // setup: save the three strengths for later; {} means nothing else to do

float PID::update(float setpoint, float measurement, float dt) {  // answers "how much to steer?"; dt is seconds since the last look
    float error = setpoint - measurement;  // how far off we are, and which way
    integral_ += error * dt;  // I's memory: add this moment's error so a small steady error builds up
    float d = 0.0f;  // D starts at zero, in case we can't work it out yet
    if (hasPrev_ && dt > 0.0f) {  // need a last error to compare with, and real time passed (never divide by 0)
        d = kd_ * (error - prevError_) / dt;  // how fast the error is changing, times D's strength
    }  // end of the D calculation
    prevError_ = error;  // remember this error for next time
    hasPrev_ = true;  // now we have a last error
    return error * kp_ + d + integral_ * ki_;  // steering = P + D + I; return ends the function, so it goes last
}  // end of update
