#ifndef at2308_h
#define at2308_h

#include <Arduino.h>
#include "io.h"

class AT2308 {
  public:
    AT2308(IO *io, digitalWritePins enablePin, pwmWritePins pwmPin);
    void init();
    void update();
    void setSpeed(int speed);
    void enable(bool enabled);
  private:
    IO *io;
    digitalWritePins enablePin;
    pwmWritePins pwmPin;
    int speed = 15;
    bool enabled = true;
    int counter = 0;
};

#endif