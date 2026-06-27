#include <Arduino.h>
#include "devices.h"

void setup() {
  Serial.begin(115200);
  delay(1500);
  sensorManagment.init();
  lidarAvoidance.init();
  movement.init();
  debug.init();
  robotCommunication.init();
  positionDetection.init(&communicationData);

  pca.setChannelPWM(Piezo_Freq - 60, 2048);
  debug.setSwitchLeds(50, 0, 0);
  delay(50);
  debug.setSwitchLeds(0, 0, 0);
  pca.setChannelPWM(Piezo_Freq - 60, 0);
}

void loop() {
  tactics.roleSwitch();
  sensorManagment.read();
  lidarAvoidance.read();
  robotCommunication.update();
  kicker.update();
  dribbler.update();
  positionDetection.update();

  if(switch_data.startSwitch) {
    if(!switch_data.rcj) {
      dribbler.enable(false);
      movement.stop();
      communicationData.tx.setStatus(Idle);
    }else {
      tactics.standard(tactics.ownRole, switch_data.swi6);
      if(switch_data.swi4) {
        dribbler.enable(true);
      }else {
        dribbler.enable(false);
      }
      
    }
  }else {
    dribbler.enable(false);
    movement.stop();
    communicationData.tx.setStatus(Idle);
  }

  if(switch_data.swi7) {
    debug.setSwitchLeds(0, 0, 50);
    lineDetection.calibrate();
    delay(100);
    io.read();
    switches.read();
    debug.setSwitchLedsOff();
  }

  if(switch_data.btn5) {
    debug.setSwitchLeds(50, 0, 0);
    lineDetection.resetLineThresholds();
    delay(100);
    io.read();
    switches.read();
    debug.setSwitchLeds(0, 0, 0);
  }

  for(int i = 0; i < 4; i++) {
    movement.motors[i].setEnable(switch_data.swi8);
  }

  if(switch_data.btn6) {
    debug.setSwitchLeds(0, 50, 0);
    sensors.bno055->begin(OPERATION_MODE_IMUPLUS);
    delay(100);
    io.read();
    switches.read();
    debug.setSwitchLeds(0, 0, 0);
  }

  if(switch_data.btn1) {
    movement.shoot();
  }


  debug.batteryCheck();
  debug.runTime(false);
  debug.printData();
  debug.showRpiStatus();
} 