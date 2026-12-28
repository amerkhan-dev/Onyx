#pragma once
class PID {
public:
    explicit PID(float kp);
    float update(float setpoint, float measurement, float dt);
    
private:
    float kp_;
    
};

