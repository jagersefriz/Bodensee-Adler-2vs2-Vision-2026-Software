#ifndef psk_h
#define psk_h

#include <Arduino.h>
#include "Wire.h"

struct PskData {
  int front;
  int frontLeft;
  int left;
  int backLeft;
  int back;
  int backRight;
  int right;
  int frontRight;
};


class Psk {
  public:
    Psk(int *distance, TwoWire *wire, uint8_t address);

    void read();

  private:
    TwoWire *wire;
    int *distance;
    uint8_t address;
    
};

#endif