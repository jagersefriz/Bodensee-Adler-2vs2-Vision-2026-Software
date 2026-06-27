#ifndef LightBarrier_h
#define LightBarrier_h

#include <Arduino.h>
#include "io.h"

struct LightBarrier_Data {
  int value;
  bool ballCaptured;
};

class LightBarrier {
  public:
    LightBarrier(IO *io, analogReadPins pin, LightBarrier_Data *data);
    void init();
    void read();
  private:
    analogReadPins pin;
    LightBarrier_Data *data;
    IO *io;
};


#endif