#pragma once

#include "Arduino.h"
#include "Wire.h"

struct INA219_DATA
{
  float voltage = 0;
  float current = 0;
};

class INA219
{
public:
  INA219(const uint8_t address, TwoWire *wire = &Wire);

  float  getBusVoltage();
  float  getCurrent();
  bool  setMaxCurrentShunt(float maxCurrent = 5, float shunt = 0.005);

private:
  uint16_t _readRegister(uint8_t reg);
  uint16_t _writeRegister(uint8_t reg, uint16_t value);
  float    _current_LSB;
  float    _shunt;
  float    _maxCurrent;

  uint8_t   _address;
  TwoWire * _wire;
};