#ifndef switches_h
#define switches_h

#include <Arduino.h>
#include "TCA9534.h"
#include "settings.h"
#include "io.h"

struct SwitchData {
  bool startSwitch;
  bool rcj;

  bool swi1;
  bool swi2;
  bool swi3;
  bool swi4;
  bool swi5;
  bool swi6;
  bool swi7;
  bool swi8;

  bool btn1;
  bool btn2;
  bool btn3;
  bool btn4;
  bool btn5;
  bool btn6;
};

class Switches {
  public:
    Switches(IO *io,SwitchData *data);

    void read();

  private:
    SwitchData *data;
    IO *io;
};

#endif