#pragma once  // include this file only once per build

class PID {  // a blueprint for our controller
public:  // outside code can use these
    explicit PID(float kp, float kd = 0.0f);  // sets the gain when you make a PID (you'll add kd here)
    float update(float setpoint, float measurement, float dt);  // takes target, position and time passed; returns steering

private:
    float kp_;
    float kd_;
    float prevError_ = 0.0f;
    bool hasPrev_ = false;
};