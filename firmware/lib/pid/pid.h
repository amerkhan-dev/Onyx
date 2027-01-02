#pragma once  // only read this file once per build, so PID isn't defined twice

class PID {  // a blueprint for one PID controller
public:  // things other code is allowed to use
    explicit PID(float kp, float kd = 0.0f, float ki = 0.0f);  // setup: P, D and I strengths; D and I are off if left out; explicit stops a plain number turning into a PID by accident
    float update(float setpoint, float measurement, float dt);  // promises update exists: returns how much to steer (the code is in pid.cpp)

private:  // things only PID itself can touch
    float kp_;  // P strength, saved for every update
    float kd_;  // D strength, saved for every update
    float ki_;  // I strength, saved for every update
    float prevError_ = 0.0f;  // the last error, so D can see the change
    float integral_ = 0.0f;  // running total of error over time: I's memory
    bool hasPrev_ = false;  // false until there is a last error to compare with
};  // end of the blueprint; the ; is required after a class