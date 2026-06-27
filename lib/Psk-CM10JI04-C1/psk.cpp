#include "psk.h"

Psk::Psk(int *distance, TwoWire *wire, uint8_t address) {
  this->distance = distance;
  this->wire = wire;
  this->address = address;
}

void Psk::read() {
  wire->beginTransmission(address);
  wire->write(0x04);
  wire->endTransmission();
  wire->requestFrom(uint8_t(address), uint8_t(2));
  uint8_t ret[2];
  ret[0] = wire->read();
  ret[1] = wire->read();
  *distance = (int16_t)(ret[0] << 8 | ret[1]);
  Serial.print(ret[0], BIN);Serial.print(ret[1], BIN);Serial.print("  ");Serial.print(*distance);Serial.println("");
}