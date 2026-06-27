#include "LightBarrier.h"

LightBarrier::LightBarrier(IO *io, analogReadPins pin, LightBarrier_Data *data) {
  this->pin = pin;
  this->data = data;
  this->io = io;
}

void LightBarrier::read() {
  data->value = this->io->analogRead(pin);
  data->ballCaptured = data->value > 600 ? true : false;
}