#ifndef _pid_h
#define _pid_h

#include "Arduino.h"
#include "SensorManagment.h"

class PID {
  public:
    PID(float Kp = 1, float Ki = 0, float Kd = 60, float maxErrorSum = 1000, float derivativeOffset = 0);
    void begin(SensorData *data);
    float calculatePID(float targetDegree, float currentDegree);

  private:
    SensorData *data;

    float Kp = 2;
    float Ki = 0.0;
    float Kd = 20;
    int maxErrorSum = 1000;
    float derivativeOffset = 0;

    float now, last;
    float integral, previousError; 
};

#endif