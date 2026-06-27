#ifndef _brushlessMotor_h
#define _brushlessMotor_h

#include <Arduino.h>
#include "io.h"

class Motor {
  public:
    Motor(IO *io, digitalWritePins enablePin, digitalWritePins directionPin, digitalWritePins stopPin, digitalReadPins errorPin, pwmWritePins pwmPin, int pwmFrequency);
    void init();
    void setSpeed(int speed);
    void setEnable(bool enable);
    void setStop(bool stop);

    bool stoped = false;

  private:
    digitalWritePins directionPin;
    digitalWritePins enablePin;
    digitalWritePins stopPin;
    digitalReadPins errorPin;
    pwmWritePins pwmPin;
    int pwmFrequency;
    IO *io;

    bool enabled = false;
    
};


#endif