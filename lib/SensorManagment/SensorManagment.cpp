#include "SensorManagment.h"

SensorManagment::SensorManagment(IO *io, Sensors *sensors, SensorData *data) {
  this->io = io;
  this->sensors = sensors;
  this->data = data;
}

void SensorManagment::init() {
  Wire1.begin();
  Wire1.setClock(400000);
  Wire2.begin();
  Wire2.setClock(400000);
  SPI.begin();
  SPI1.begin();
  delay(100);
  
  io->init();

  #if(ENABLE_PMW3389)
    sensors->pmw3389->init();
    delay(50);
    int pmwId = sensors->pmw3389->getProductID();
  #endif

  #if(ENABLE_INA)
    sensors->supply_1_ina->setMaxCurrentShunt(20, 0.005F);
    sensors->supply_2_ina->setMaxCurrentShunt(20, 0.005F);
    sensors->dribbler_1_ina->setMaxCurrentShunt(20, 0.005F);
    sensors->dribbler_2_ina->setMaxCurrentShunt(20, 0.005F);
    sensors->kicker_ina->setMaxCurrentShunt(20, 0.005F);
    sensors->motor_ina->setMaxCurrentShunt(20, 0.005F);
  #endif
  
  #if(ENABLE_BNO)
    #if(BNO_VERSION == 55)
      sensors->bno055->begin(OPERATION_MODE_IMUPLUS);
      delay(100);
      sensors->bno055->setExtCrystalUse(true);
    #elif(BNO_VERSION == 85)
      sensors->bno085->begin(Wire, 0x4a);
      sensors->bno085->enable_arvr_stabilized_game_rotation_vector();
    #elif(BNO_VERSION == 86)

    #endif
  #endif

  #if(ENABLE_LINE)
    io->digitalWrite(Line_EN, 1);
    io->digitalWrite(Outer_Line_EN, 1);
    sensors->lineDetection->init();
  #else
    io->digitalWrite(Line_EN, 0);
    io->digitalWrite(Outer_Line_EN, 0);
  #endif

  #if(ENABLE_CAM)
    sensors->rpiCam->init();
  #endif
}

void SensorManagment::read() {
  io->read();

  counter++;
  #if(ENABLE_PMW3389)
    PMW3389_DATA mouseData = sensors->pmw3389->readBurst();
    data->pmw3389_data->deltaX = -1 * mouseData.dx * 1.22f / 100.0f;
    data->pmw3389_data->deltaY = mouseData.dy * 1.22f / 100.0f;
    data->pmw3389_data->deltaTime = mouseData.deltaTime;

    data->pmw3389_data->lift = !mouseData.isOnSurface;
    data->pmw3389_data->movement = mouseData.isMotion;
  #endif
  #if(ENABLE_BNO)
    #if(BNO_VERSION == 55)
      sensors->bno055->getEvent(data->bno055_data, Adafruit_BNO055::VECTOR_EULER);
      if(data->bno055_data->orientation.x > 180) {
        data->bno055_data->orientation.x -= 360;
      }
    #elif(BNO_VERSION == 85)
      sensors->bno085->read_data();
    #elif(BNO_VERSION == 86)

    #endif  
  #endif
  #if(ENABLE_SWITCHES)
    sensors->switches->read();
  #endif
  #if(ENABLE_INA)
    if(counter % 10 == 0) {
      data->supply_1_ina_data->current = sensors->supply_1_ina->getCurrent();
      data->supply_1_ina_data->voltage = sensors->supply_1_ina->getBusVoltage();
      data->supply_2_ina_data->current = sensors->supply_2_ina->getCurrent();
      data->supply_2_ina_data->voltage = sensors->supply_2_ina->getBusVoltage();
      data->dribbler_1_ina_data->current = sensors->dribbler_1_ina->getCurrent();
      data->dribbler_1_ina_data->voltage = sensors->dribbler_1_ina->getBusVoltage();
      data->dribbler_2_ina_data->current = sensors->dribbler_2_ina->getCurrent();
      data->dribbler_2_ina_data->voltage = sensors->dribbler_2_ina->getBusVoltage();
      data->kicker_ina_data->current = sensors->kicker_ina->getCurrent();
      data->kicker_ina_data->voltage = sensors->kicker_ina->getBusVoltage();
      data->kickerVoltage_ina_data->voltage = sensors->kickerVoltage_ina->getBusVoltage() * 3.2;
      data->motor_ina_data->current = sensors->motor_ina->getCurrent();
      data->motor_ina_data->voltage = sensors->motor_ina->getBusVoltage();
    }
  #endif
  #if(ENABLE_LINE)
    sensors->lineDetection->read();
  #endif
  #if(ENABLE_CAM)
    sensors->rpiCam->read(data->bno055_data->orientation.x);
  #endif
    
  #if(ENABLE_TOFS)
    sensors->frontPsk->read();
  #endif
  
  #if(ENABLE_LIGHTBARRIER)
    sensors->lightBarrier->read();
  #elif(ENABLE_CAM)
    data->lightBarrier_data->ballCaptured = data->rpiCam_data->ballCaptured;
  #else
    data->lightBarrier_data->ballCaptured = false;
  #endif
  
}