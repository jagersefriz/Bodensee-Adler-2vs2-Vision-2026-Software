#ifndef _kicker_h
#define _kicker_h

#include <Arduino.h>
#include "io.h"
#include "SensorManagment.h"

class Kicker {
  public:
    Kicker(IO *io, SensorData *data, SensorManagment *sensors);

    void init();
    void shoot();
    void update();

  private:
    int lastShot;
    IO *io;
    SensorManagment *sensors;
    SensorData *data;
};

#endif