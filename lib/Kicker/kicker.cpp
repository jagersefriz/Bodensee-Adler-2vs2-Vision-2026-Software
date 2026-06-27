#include "kicker.h"

Kicker::Kicker(IO *io, SensorData *data, SensorManagment *sensors) {
  this->io = io;
  this->sensors = sensors;
  this->data = data;
}

void Kicker::init() {
  this->io->digitalWrite(Step_Up_SHDN, LOW);
  this->io->digitalWrite(V_Pre_Charge_EN, LOW);
  this->io->digitalWrite(V_Step_Up_EN, HIGH);
  this->io->digitalWrite(Kicker_Pin, LOW);
  lastShot = millis();
}

IntervalTimer shootTimer;

void disableShoot() {
  digitalWriteFast(Kicker_Pin, LOW);
}

void Kicker::shoot() {
  if(lastShot < int(millis() - 1000)) {
    this->io->digitalWrite(Kicker_Pin, HIGH);
    shootTimer.begin(disableShoot, 10 * 1000);
    lastShot = millis();
  }
}

void Kicker::update() {
  if(data->kickerVoltage_ina_data->voltage > 12.0 && data->kickerVoltage_ina_data->voltage < 45.0) {
    this->io->digitalWrite(V_Pre_Charge_EN, HIGH);
    this->io->digitalWrite(Step_Up_SHDN, HIGH);
  }else {
    this->io->digitalWrite(V_Pre_Charge_EN, LOW);
    this->io->digitalWrite(Step_Up_SHDN, LOW);
  }
}