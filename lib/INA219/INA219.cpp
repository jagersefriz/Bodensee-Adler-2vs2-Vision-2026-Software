

#include "INA219.h"


#define INA219_CONFIGURATION            0x00
#define INA219_SHUNT_VOLTAGE            0x01
#define INA219_BUS_VOLTAGE              0x02
#define INA219_POWER                    0x03
#define INA219_CURRENT                  0x04
#define INA219_CALIBRATION              0x05
#define INA219_MASK_ENABLE              0x06
#define INA219_ALERT_LIMIT              0x07
#define INA219_MANUFACTURER             0xFE
#define INA219_DIE_ID                   0xFF


#define INA219_CONF_RESET               0x8000
#define INA219_CONF_BUS_RANGE_VOLTAGE   0x2000
#define INA219_CONF_PROG_GAIN           0x1800
#define INA219_CONF_BUS_ADC             0x0780
#define INA219_CONF_SHUNT_ADC           0x0078
#define INA219_CONF_MODE                0x0007



INA219::INA219(const uint8_t address, TwoWire *wire)
{
  _address     = address;
  _wire        = wire;
  _current_LSB = 0;
  _maxCurrent  = 0;
  _shunt       = 0;
}

float INA219::getBusVoltage()
{
  uint16_t value = _readRegister(INA219_BUS_VOLTAGE);
  uint8_t flags = value & 0x03;
  if (flags & 0x01) return -100;
  float voltage = (value >> 3) * 4e-3;
  return voltage;
}

float INA219::getCurrent()
{
  int16_t value = _readRegister(INA219_CURRENT);
  return value * _current_LSB;
}

bool INA219::setMaxCurrentShunt(float maxCurrent, float shunt)
{
  if (maxCurrent < 0.001) return false;
  if (shunt < 0.001) return false;

  _current_LSB = maxCurrent * 3.0517578125e-5;
  _maxCurrent = maxCurrent;
  _shunt = shunt;

  uint16_t calib = uint16_t(0.04096 / (_current_LSB * shunt));
  uint16_t wrrv = _writeRegister(INA219_CALIBRATION, calib);

  #ifdef PRINTDEBUG
    Serial.println();
    Serial.print("current_LSB:\t");
    Serial.print(_current_LSB, 8);
    Serial.println(" uA / bit");

    Serial.print("Calibration:\t");
    Serial.println(calib);
    Serial.print("Max current:\t");
    Serial.print(_maxCurrent, 3);
    Serial.println(" A");
    Serial.print("Shunt:\t");
    Serial.print(_shunt, 8);
    Serial.println(" ohm Ω");
  #endif

  return (wrrv == 0);
}




uint16_t INA219::_readRegister(uint8_t reg)
{
  this->_wire->beginTransmission(_address);
  this->_wire->write(reg);
  int sts = this->_wire->endTransmission();
  if (sts != 0) {
    Serial.print("I2C ERROR: ");
    Serial.print(sts);
    if(this->_wire == &Wire) {
      Serial.print(" on Wire at Address: 0x");
    }else if(this->_wire == &Wire1) {
      Serial.print(" on Wire1 at Address: 0x");
    }else if(this->_wire == &Wire2) {
      Serial.print(" on Wire2 at Address: 0x");
    }
    Serial.println(this->_address, HEX);
  }

  _wire->requestFrom(_address, (uint8_t)2);
  uint16_t value = _wire->read();
  value <<= 8;
  value |= _wire->read();
  return value;
}


uint16_t INA219::_writeRegister(uint8_t reg, uint16_t value)
{
  _wire->beginTransmission(_address);
  _wire->write(reg);
  _wire->write(value >> 8);
  _wire->write(value & 0xFF);
  int sts = this->_wire->endTransmission();
  if (sts != 0) {
    Serial.print("I2C ERROR: ");
    Serial.print(sts);
    if(this->_wire == &Wire) {
      Serial.print(" on Wire at Address: 0x");
    }else if(this->_wire == &Wire1) {
      Serial.print(" on Wire1 at Address: 0x");
    }else if(this->_wire == &Wire2) {
      Serial.print(" on Wire2 at Address: 0x");
    }
    Serial.println(this->_address, HEX);
  }
  return sts;
}


