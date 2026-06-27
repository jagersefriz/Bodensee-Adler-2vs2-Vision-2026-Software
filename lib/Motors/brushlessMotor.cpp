#include "brushlessMotor.h"

Motor::Motor(IO *io, digitalWritePins enablePin, digitalWritePins directionPin, digitalWritePins stopPin, digitalReadPins errorPin, pwmWritePins pwmPin, int pwmFrequency) {
  this->directionPin = directionPin;
  this->enablePin = enablePin;
  this->stopPin = stopPin;
  this->errorPin = errorPin;
  this->pwmPin = pwmPin;
  this->pwmFrequency = pwmFrequency;
  this->io = io;
}

void Motor::init() {
  this->io->pwmSetFreq(pwmPin, pwmFrequency);
  this->io->pwmWrite(pwmPin, 0);
  this->io->digitalWrite(directionPin, LOW);
  this->io->digitalWrite(enablePin, LOW);
  this->io->digitalWrite(stopPin, LOW);
}

void Motor::setSpeed(int speed) {
  this->io->digitalWrite(directionPin, speed < 0 ? LOW : HIGH);
  this->io->pwmWrite(pwmPin, map(abs(speed), 0, 100, 0, 255));
  if(speed == 0 || !enabled) {
    this->io->digitalWrite(enablePin, LOW);
  }else if(enabled) {
    this->io->digitalWrite(enablePin, HIGH);
  }

  if(stoped && speed != 0) {
    this->io->digitalWrite(stopPin, LOW);
  }
}

void Motor::setEnable(bool enable) {
  enabled = enable ? true : false;
}

void Motor::setStop(bool stop) {
  this->io->digitalWrite(stopPin, stop ? HIGH : LOW);
  stoped = stop ? true : false;
}