#include "at2308.h"

AT2308::AT2308(IO *io, digitalWritePins enablePin, pwmWritePins pwmPin) {
  this->io = io;
  this->enablePin = enablePin;
  this->pwmPin = pwmPin;
}

void AT2308::init() {
  io->pwmSetFreq(pwmPin, 100);
  io->digitalWrite(enablePin, LOW);
  delay(2000);
  io->digitalWrite(enablePin, HIGH);
  delay(200);
  io->pwmWrite(pwmPin, map(170, 0, 180, 0, 1023));
  delay(200);
  io->pwmWrite(pwmPin, map(10, 0, 180, 0, 1023));
  delay(200);
  io->pwmWrite(pwmPin, map(50, 0, 180, 0, 1023));
  delay(200);
  io->pwmWrite(pwmPin, map(55, 0, 180, 0, 1023));
  delay(1000);
}

void AT2308::update() {
  counter++;
  io->pwmSetFreq(pwmPin, 100);
  int max = 850;
  int min = 450;
  int outputSpeed = enabled ? this->speed : 0;
  if(counter % 2 == 0) {
    io->pwmWrite(pwmPin, map(outputSpeed, 0, 100, min, max));
  }else {
    io->pwmWrite(pwmPin, map(outputSpeed + 3, 0, 100, min, max));
  }
}

void AT2308::enable(bool enabled) {
  this->enabled = enabled;
}


void AT2308::setSpeed(int speed) {
  if(speed >= 0 && speed <= 100) {
    this->speed = speed;
    if(this->speed == 100) {
      this->speed = 99;
    }
  }
}