#include "rpiCam.h"

RpiCam::RpiCam(IO *io, HardwareSerialIMXRT *uart, int baudRate, RpiCamData *data) {
  this->io = io;
  this->uart = uart;
  this->baudRate = baudRate;
  this->data = data;
}


void RpiCam::init() {
  uart->addMemoryForRead(rx_buffer, sizeof(rx_buffer));
  uart->begin(baudRate);
  this->io->digitalWrite(RPI_EN, HIGH);
}

void RpiCam::read(float xRotation) {
  data->read = false;
  uart->print(String(xRotation) + ";");
  if(this->data->lastRead + 1000 < millis()) {
    this->data->initialised = false;
    this->data->ballPresent = false;
    this->data->blueGoalPresent = false;
    this->data->yellowGoalPresent = false;
    this->data->ballCaptured = false;
    this->data->opp0x = 0;
    this->data->opp0y = 0;
    this->data->opp1x = 0;
    this->data->opp1y = 0;
    this->data->opp2x = 0;
    this->data->opp2y = 0;
  }

  if(this->data->startTime == 0) {
    this->data->startTime = millis();
  }

  int timeout = 0;
  if(!start) {
    while(uart->available() && timeout < 100) {
      timeout++;
      if(uart->read() == '%') {
        start = true;
        break;
      }
    }
  }

  if(uart->available() >= 76 && start) {
    start = false;
    char data[77];
    data[0] = '%';

    for(int i = 0; i<76; i++) {
      if(!uart->available()) {return;}
      data[i+1] = char(uart->read());
      if(data[i+1] == '%') {
        start = true;
        return;
      }else if(data[i+1] == '$' && i != 75) {
        return;
      }
    }

    if(data[76] == '$') {
      this->data->read = true;
      this->data->messageCounter++;
      String recieved = "";
      for(int i = 0; i<76; i++) {
        recieved = recieved + data[i];
      }

      this->data->ballPresent = bool(data[1] - '0');  
      this->data->yellowGoalPresent = bool(data[2] - '0');
      this->data->blueGoalPresent = bool(data[3] - '0');
      
      int index = 4;

      float buffer;
    
      buffer = ((int(data[index + 0] - '0') * 1000) + (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0')));
      if(buffer != -10 && this->data->ballPresent) {
        this->data->ballAngle = (float(buffer) / 10.0F);
        this->data->ballPresent = true;
      }else {
        this->data->ballAngle = 180;
        this->data->ballPresent = false;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      if(buffer != -1) {
        this->data->ballDistance = buffer;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      if(buffer != -1) {
        this->data->yellowGoalAngle = buffer;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      if(buffer != -1) {
        this->data->yellowGoalDistance = buffer;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      if(buffer != -1) {
        this->data->blueGoalAngle = buffer;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      if(buffer != -1) {
        this->data->blueGoalDistance = buffer;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      if(buffer != -1 && buffer != 0 && buffer != 1) {
        this->data->xPos = buffer;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      if(buffer != -1 && buffer != 0) {
        this->data->yPos = buffer;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      if(buffer != -1 && buffer != 0 && buffer != 1) {
        this->data->frontDistance = buffer;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      if(buffer != -1 && buffer != 0 && buffer != 1) {
        this->data->rightDistance = buffer;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      if(buffer != -1 && buffer != 0 && buffer != 1) {
        this->data->backDistance = buffer;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      if(buffer != -1 && buffer != 0 && buffer != 1) {
        this->data->leftDistance = buffer;
      }

      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      this->data->opp0x = buffer;
      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      this->data->opp0y = buffer;
      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      this->data->opp1x = buffer;
      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      this->data->opp1y = buffer;
      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      this->data->opp2x = buffer;
      index += 4;

      if(data[index + 0] == '-') {
        buffer = ((int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'))) * -1;
      }else {
        buffer = (int(data[index + 1] - '0') * 100) + (int(data[index + 2] - '0') * 10) + (int(data[index + 3] - '0'));
      }
      this->data->opp2y = buffer;
      index += 4;

      if(this->data->ballAngle > 180) {this->data->ballAngle -= 360;}
      if(this->data->blueGoalAngle > 180) {this->data->blueGoalAngle -= 360;}
      if(this->data->yellowGoalAngle > 180) {this->data->yellowGoalAngle -= 360;}
      this->data->ballCaptured = this->data->ballDistance < 9 && abs(this->data->ballAngle) < 20 && this->data->ballDistance != -1 && this->data->ballAngle != -1;

      this->data->ballX = this->data->xPos + cos(float(this->data->ballAngle) / 180.0F * PI) * this->data->ballDistance;
      this->data->ballY = this->data->yPos + sin(float(this->data->ballAngle) / 180.0F * PI) * this->data->ballDistance;

      this->data->initialised = true;
      this->data->lastRead = millis();

    }
  }
}