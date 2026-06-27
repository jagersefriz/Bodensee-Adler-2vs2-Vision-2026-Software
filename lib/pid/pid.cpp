#include "pid.h"

PID::PID(float Kp, float Ki, float Kd, float maxErrorSum, float derivativeOffset) {
  this->Kd = Kd;
  this->Ki = Ki;
  this->Kp = Kp;
  this->maxErrorSum = maxErrorSum;
  this->derivativeOffset = derivativeOffset;
}

void PID::begin(SensorData *data) {
  this->data = data;
}

float PID::calculatePID(float targetDegree, float currentDegree) {

  if(!data->switch_data->startSwitch) {
    integral = 0;
    last = millis();
  }

  now = millis();
  float deltaTime = float(now - last);
  last = now;

  float error = targetDegree - currentDegree;
  error = fmod(error + 540.0, 360.0) - 180.0;
  if(abs(error) < 0.1) {error = 0;}

  integral = integral + float(error);

  if(integral > 0)
		integral = min(integral, maxErrorSum);
	else
		integral = max(integral, -maxErrorSum);

  if(signbit(integral) != signbit(error))
		integral = 0;
  
  if(-1 < error && error < 1) {
    integral = 0;
  }
  float derivative = (error - previousError) / deltaTime;
  previousError = error;
  
  return (error * Kp) + (integral * Ki * deltaTime) + ((derivative + derivativeOffset) * float(Kd));
}