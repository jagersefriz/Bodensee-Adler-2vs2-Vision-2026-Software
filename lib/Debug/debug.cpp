#include "debug.h"

Debug::Debug(IO *io, Sensors *sensors, PositionDetection *positionDetection, PositionData *posData, CommunicationData *communicationData, SensorData *data, LidarAvoidanceData *lidarAvoidanceData,Movement *movement, usb_serial_class *serial, int baudRate, Adafruit_NeoPixel *leds, Adafruit_NeoPixel *topLeds) {
  this->data = data;
  this->lidarAvoidanceData = lidarAvoidanceData;
  this->io = io;
  this->sensors = sensors;
  this->positionDetection = positionDetection;
  this->posData = posData;
  this->communicationData = communicationData;
  this->movement = movement;
  this->serial = serial;
  this->baudRate = baudRate;
  this->leds = leds;
  this->topLeds = topLeds;
  this->peizoTimer = IntervalTimer();
}


 
void Debug::printData() {
  ansiClear();
  bltDebugPrints();



  Serial.println("BallPresent: " + String(data->rpiCam_data->ballPresent) + " BallAngle: " + String(data->rpiCam_data->ballAngle) + "  BallDistance: " + String(data->rpiCam_data->ballDistance) + "  BlueGoalAngle: " + String(data->rpiCam_data->blueGoalAngle) + "  YellowGoalAngle: " + String(data->rpiCam_data->yellowGoalAngle) + "  xPos: " + String(data->rpiCam_data->xPos) + "  yPos: " + String(data->rpiCam_data->yPos) + "  front: " + String(data->rpiCam_data->frontDistance) + "  right: " + String(data->rpiCam_data->rightDistance) + "  back: " + String(data->rpiCam_data->backDistance) + "  left: " + String(data->rpiCam_data->leftDistance) + "  opp0X: " + String(data->rpiCam_data->opp0x) + "  opp0Y: " + String(data->rpiCam_data->opp0y) + "  opp1X: " + String(data->rpiCam_data->opp1x) + "  opp1Y: " + String(data->rpiCam_data->opp1y) + "  opp2X: " + String(data->rpiCam_data->opp2x) + "  opp2Y: " + String(data->rpiCam_data->opp2y));
}


void Debug::init() {
  serial->begin(baudRate);
  leds->begin();
  leds->setBrightness(25);
  topLeds->begin();
  topLeds->setBrightness(255);
}

void Debug::disablePiezo1() {
  io->pwmWrite(Piezo_Freq, 0);
  peizoTimer.begin([this](){ Debug::enablePiezo(); }, 30 * 1000000);
}

void Debug::disablePiezo2() {
  io->pwmWrite(Piezo_Freq, 0);
  peizoTimer.begin([this](){ Debug::enablePiezo(); }, 10 * 1000000);
}

void Debug::disablePiezo3() {
  io->pwmWrite(Piezo_Freq, 0);
  peizoTimer.begin([this](){ Debug::enablePiezo(); }, 5 * 1000000);
}

void Debug::enablePiezo() {
  piezoEnabled = true;
}

int state = 0;
void Debug::batteryCheck() {
  if(data->supply_1_ina_data->voltage < batteryDischargeThresholds[state] && data->supply_2_ina_data->voltage < batteryDischargeThresholds[state] && data->supply_1_ina_data->voltage > 0 && data->supply_2_ina_data->voltage > 0) {
    batteryVoltageCount++;
  }else {
    batteryVoltageCount = 0;
  }

  if(batteryVoltageCount > 100) {
    state++;
  }
  
  if(piezoEnabled && state != 0) {
    io->pwmWrite(Piezo_Freq, 1023);
    piezoEnabled = false;
    peizoTimer.end();
    
    if(state == 1) {
      peizoTimer.begin([this](){ Debug::disablePiezo1(); }, 1000 * 1000);
    }else if(state == 2) {
      peizoTimer.begin([this](){ Debug::disablePiezo2(); }, 1000 * 1000);
    }else if(state == 3) {
      peizoTimer.begin([this](){ Debug::disablePiezo3(); }, 1000 * 1000);
    }

    if(data->supply_1_ina_data->voltage > batteryDischargeThresholds[state] || data->supply_2_ina_data->voltage > batteryDischargeThresholds[state]) {
      state--;
    }
  }
}

int now, last;  
float Debug::runTime(bool print) {
  last = now;
  now = micros();

  if(print) {Serial.println(float(now - last) / 1000);}

  return float(now - last) / 1000;
}

void Debug::setSwitchLed(int led, int r, int g, int b) {
  leds->setPixelColor(led, r, g, b);
  leds->show();
}

void Debug::setSwitchLedsOff() {
  leds->clear();
  leds->show();
}

void Debug::setSwitchLeds(uint8_t r, uint8_t g, uint8_t b) {
  leds->setPixelColor(0, r, g, b);
  leds->setPixelColor(1, r, g, b);
  leds->setPixelColor(2, r, g, b);
  leds->setPixelColor(3, r, g, b);
  leds->show();
}

void Debug::setTopLed(int led, int r, int g, int b) {
  topLeds->setPixelColor(led, r, g, b);
  topLeds->show();
}

void Debug::setTopLedsOff() {
  topLeds->clear();
  topLeds->show();
}

void Debug::setTopLeds(uint8_t r, uint8_t g, uint8_t b) {
  for(uint16_t i = 0; i < topLeds->numPixels(); i++) {
    topLeds->setPixelColor(i, r, g, b);
    topLeds->setBrightness(10);
  }
  topLeds->show();
}

void Debug::showRpiStatus() {
  if(data->rpiCam_data->initialised) {
    int ballLed = data->rpiCam_data->ballAngle / 15 - 13;
    ballLed = ballLed < 0 ? ballLed + 24 : ballLed;

    if(data->rpiCam_data->ballDistance < 45 && data->rpiCam_data->ballDistance > 15) {

    }else if(data->rpiCam_data->ballDistance <= 15){

    }else{
    }

    topLeds->show();

  }else {
    if(ringTimer + 50 < millis()) {
      topLeds->setPixelColor((ringCounter - 1) % 24, 0, 0, 0);
      topLeds->setPixelColor((ringCounter + 0) % 24, 50, 50, 50);
      topLeds->show();
      ringTimer = millis();
      ringCounter = (ringCounter + 1);
    }
  }
}

void Debug::ansiClear() {
  Serial.print("\033[2J\033[H");
}

void Debug::lineDebugPrints() {
  if(ENABLE_MAIN_RING) {
    for(int i = 0; i < 32; i++) {
      if(i % 8 == 0) {Serial.print(" | ");}
      Serial.print( String(data->line_data->primaryLineValues[i]) + " ");
    }
    Serial.println();
    Serial.print(" ");
    for(int i = 0; i < 32; i++) {
      if(i % 8 == 0) {Serial.print("|  ");}
      Serial.print(String(data->line_data->activeSensors[i]) + "   ");
    }
  }
  if(ENABLE_OUTER_RING) {
    Serial.print("\n| ");
    for(int i = 0; i < 8; i++) {
      Serial.print(String(data->line_data->outerLineValues[i]) + " ");
    }
    Serial.print("|\n|  ");
    for(int i = 0; i < 8; i++) {
      Serial.print(String(data->line_data->outerActiveSensors[i]) + "   ");
    }
    Serial.println("|");
  }

  Serial.print("\n angle: " + String(data->line_data->angle) + " distance: " + String(data->line_data->distance) + " outside: " + String(data->line_data->outside) + " outsideCounter: " + String(data->line_data->outsideCounter));
  Serial.println();
  if(data->line_data->present){Serial.println("-------------Line-------------");}
}

void Debug::bltDebugPrints() {
  Serial.println("Sent: Status: " + String(this->communicationData->tx.status) + "  Ball xPos: " + String(this->posData->ball.xPos) + "  Ball yPos:" + String(this->posData->ball.yPos) + "  BallPresent:" + String(this->data->rpiCam_data->ballPresent) + "  BallCaptured: " + String(this->data->lightBarrier_data->ballCaptured) + "  xPos: " + String(this->data->rpiCam_data->xPos) + "  yPos: " + String(this->data->rpiCam_data->yPos));
  Serial.print("Recieved: " + String(float(this->communicationData->rx.messageCounter) / float(millis() - this->communicationData->rx.startTime) * 1000.0F));
  Serial.println("msg/s  Status: " + String(this->communicationData->rx.status) + "  Ball xPos: " + String(this->communicationData->rx.ball_x_position) + "  Ball yPos: " + String(this->communicationData->rx.ball_y_position) + "  BallPresent: " + String(this->communicationData->rx.ball_visible) + "  BallCaptured: " + String(this->communicationData->rx.ball_captured) + "  xPos: " + String(this->communicationData->rx.robot_x_position) + "  yPos: " + String(this->communicationData->rx.robot_y_position) + "  enemy1 xPos: " + String(this->communicationData->rx.enemy_1_x_position) +  + "  enemy1 yPos: " + String(this->communicationData->rx.enemy_1_y_position) +  + "  enemy2 xPos: " + String(this->communicationData->rx.enemy_2_x_position) +  + "  enemy2 yPos: " + String(this->communicationData->rx.enemy_2_y_position) +  + "  enemy3 xPos: " + String(this->communicationData->rx.enemy_3_x_position) +  + "  enemy3 yPos: " + String(this->communicationData->rx.enemy_3_y_position));
}