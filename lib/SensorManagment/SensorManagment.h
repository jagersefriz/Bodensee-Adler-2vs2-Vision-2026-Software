#ifndef _SensorManagment_h
#define _SensorManagment_h

#include <Arduino.h>
#include "Wire.h"
#include "SPI.h"
#include "Adafruit_BNO055.h"  
#include "INA219.h"
#include "LineDetection.h"
#include "rpiCam.h"
#include "psk.h"
#include "switches.h"
#include "settings.h"
#include "LightBarrier.h"
#include "io.h"
#include "pmw3389.h"

struct SensorData {
  SensorData(PMW3389_DATA *pmw3389_data, LightBarrier_Data *lightBarrier_data, LineData *line_data, RpiCamData *rpiCam_data, sensors_event_t *bno055_data, INA219_DATA *supply_1_ina_data, INA219_DATA *supply_2_ina_data, INA219_DATA *dribbler_1_ina_data, INA219_DATA *dribbler_2_ina_data, INA219_DATA *kicker_ina_data, INA219_DATA *kickerVoltage_ina_data, INA219_DATA *motor_ina_data, PskData *psk_data, SwitchData *switch_data) {
    this->pmw3389_data = pmw3389_data;
    this->lightBarrier_data = lightBarrier_data;
    this->line_data = line_data;
    this->bno055_data = bno055_data;
    this->rpiCam_data = rpiCam_data;
    this->supply_1_ina_data = supply_1_ina_data;
    this->supply_2_ina_data = supply_2_ina_data;
    this->dribbler_1_ina_data = dribbler_1_ina_data;
    this->dribbler_2_ina_data = dribbler_2_ina_data;
    this->kicker_ina_data = kicker_ina_data;
    this->kickerVoltage_ina_data = kickerVoltage_ina_data;
    this->motor_ina_data = motor_ina_data;
    this->psk_data = psk_data;
    this->switch_data = switch_data;
  }
  PMW3389_DATA *pmw3389_data;
  LightBarrier_Data *lightBarrier_data;
  PskData *psk_data;
  sensors_event_t *bno055_data;
  INA219_DATA *supply_1_ina_data;
  INA219_DATA *supply_2_ina_data;
  INA219_DATA *dribbler_1_ina_data;
  INA219_DATA *dribbler_2_ina_data;
  INA219_DATA *kicker_ina_data;
  INA219_DATA *kickerVoltage_ina_data;
  INA219_DATA *motor_ina_data;
  LineData *line_data;
  RpiCamData *rpiCam_data;
  bool startSwitch;
  SwitchData *switch_data;
};

struct Sensors {
  Sensors(PMW3389 *pmw3389, LightBarrier *lightBarrier, LineDetection *lineDetection, RpiCam *rpiCam, Adafruit_BNO055 *bno055, INA219 *supply_1_ina, INA219 *supply_2_ina, INA219 *dribbler_1_ina, INA219 *dribbler_2_ina, INA219 *kicker_ina, INA219 *kickerVoltage_ina, INA219 *motor_ina, Psk *frontPsk, Psk *frontRightPsk, Psk *rightPsk, Psk *backRightPsk, Psk *backPsk, Psk *backLeftPsk, Psk *leftPsk, Psk *frontLeftPsk, Switches *switches) {
    this->pmw3389 = pmw3389;
    this->lightBarrier = lightBarrier;
    this->lineDetection = lineDetection;
    this->rpiCam = rpiCam;
    this->bno055 = bno055;
    this->supply_1_ina = supply_1_ina;
    this->supply_2_ina = supply_2_ina;
    this->dribbler_1_ina = dribbler_1_ina;
    this->dribbler_2_ina = dribbler_2_ina;
    this->kicker_ina = kicker_ina;
    this->kickerVoltage_ina = kickerVoltage_ina;
    this->motor_ina = motor_ina;
    this->frontPsk = frontPsk;
    this->frontRightPsk = frontRightPsk;
    this->rightPsk = rightPsk;
    this->backRightPsk = backRightPsk;
    this->backPsk = backPsk;
    this->backLeftPsk = backLeftPsk;
    this->leftPsk = leftPsk;
    this->frontLeftPsk = frontLeftPsk;
    this->switches = switches;
  }
  PMW3389 *pmw3389;
  LightBarrier *lightBarrier;
  Adafruit_BNO055 *bno055;
  INA219 *motor_ina;
  INA219 *supply_1_ina;
  INA219 *supply_2_ina;
  INA219 *dribbler_1_ina;
  INA219 *dribbler_2_ina;
  INA219 *kicker_ina;
  INA219 *kickerVoltage_ina;
  LineDetection *lineDetection;
  RpiCam *rpiCam;
  Psk *frontPsk;
  Psk *frontRightPsk;
  Psk *rightPsk;
  Psk *backRightPsk;
  Psk *backPsk;
  Psk *backLeftPsk;
  Psk *leftPsk;
  Psk *frontLeftPsk;
  Switches *switches;
};

class SensorManagment {
  public:
    SensorManagment(IO *io, Sensors *sensors, SensorData *data);
    void init();
    void read();
  private:
    IO *io;
    Sensors *sensors;
    SensorData *data;
    int counter = 0;
};

#endif