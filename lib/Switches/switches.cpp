#include "switches.h"

Switches::Switches(IO *io, SwitchData *data) {
  this->data = data;
  this->io = io;
}

void Switches::read() {
  #if(ENABLE_SWITCHES)
    data->startSwitch = io->digitalRead(Start_Switch);
    data->rcj = io->digitalRead(RCJ_Out);

    data->swi1 = io->digitalRead(Switch_1);
    data->swi2 = io->digitalRead(Switch_2);
    data->swi3 = io->digitalRead(Switch_3);
    data->swi4 = io->digitalRead(Switch_4);
    data->swi5 = io->digitalRead(Switch_5);
    data->swi6 = io->digitalRead(Switch_6);
    data->swi7 = io->digitalRead(Switch_7);
    data->swi8 = io->digitalRead(Switch_8);

    data->btn1 = !io->digitalRead(Button_5);
    data->btn2 = !io->digitalRead(Button_4);
    data->btn3 = !io->digitalRead(Button_3);
    data->btn4 = !io->digitalRead(Button_2);
    data->btn5 = !io->digitalRead(Button_1);
    data->btn6 = !io->digitalRead(Button_6);
  #endif
}