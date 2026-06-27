#include "io.h"

IO::IO(TCA9534 *switchPox1, TCA9534 *switchPox2, PCA9685 *pca, MCP23S08 *motorPox1, MCP23S08 *motorPox2, TCA9534  *linePox) {
  this->switchPox1 = switchPox1;
  this->switchPox2 = switchPox2;
  this->pca = pca;
  this->motorPox1 = motorPox1;
  this->motorPox2 = motorPox2;
  this->linePox = linePox;
}

void IO::init() {
  
  this->pca->init();
  pca->setPWMFrequency(1526);

  
  pinMode(Button_POX_INT, INPUT);
  pinMode(BLDC_Driver_Fault, INPUT);
  pinMode(Switch_POX_INT, INPUT);

  pinMode(Motor_Pox1_CS, OUTPUT); digitalWrite(Motor_Pox1_CS, HIGH);
  pinMode(Motor_Pox2_CS, OUTPUT); digitalWrite(Motor_Pox2_CS, HIGH);
  pinMode(BT1_EN, OUTPUT);
  pinMode(BT2_EN, OUTPUT);
  pinMode(Kicker_Pin, OUTPUT);
  pinMode(BT_State, OUTPUT);
  pinMode(EEPROM_WP, OUTPUT);
  pinMode(RPI_EN, OUTPUT);
  

  pinMode(Lightbarrier_Pin, INPUT);
  
  this->switchPox1->config(Switch_1 - 40, TCA9534::Config::IN);
  this->switchPox1->config(Switch_2 - 40, TCA9534::Config::IN);
  this->switchPox1->config(Switch_3 - 40, TCA9534::Config::IN);
  this->switchPox1->config(Switch_4 - 40, TCA9534::Config::IN);
  this->switchPox1->config(Switch_5 - 40, TCA9534::Config::IN);
  this->switchPox1->config(Switch_6 - 40, TCA9534::Config::IN);
  this->switchPox1->config(Switch_7 - 40, TCA9534::Config::IN);
  this->switchPox1->config(Switch_8 - 40, TCA9534::Config::IN);
  
  this->switchPox2->config(Button_1 - 50, TCA9534::Config::IN);
  this->switchPox2->config(Button_2 - 50, TCA9534::Config::IN);
  this->switchPox2->config(Button_3 - 50, TCA9534::Config::IN);
  this->switchPox2->config(Button_4 - 50, TCA9534::Config::IN);
  this->switchPox2->config(Button_5 - 50, TCA9534::Config::IN);
  this->switchPox2->config(Button_6 - 50, TCA9534::Config::IN);
  this->switchPox2->config(RCJ_Out - 50, TCA9534::Config::IN);
  this->switchPox2->config(Start_Switch - 50, TCA9534::Config::IN);

  this->linePox->config(Line_CS_A - 100, TCA9534::Config::OUT);
  this->linePox->config(Line_CS_B - 100, TCA9534::Config::OUT);
  this->linePox->config(Line_CS_C - 100, TCA9534::Config::OUT);
  this->linePox->config(Line_CS_D - 100, TCA9534::Config::OUT);
  this->linePox->config(Line_CS_O - 100, TCA9534::Config::OUT);
  this->linePox->config(Mouse_Sensor_CS - 100, TCA9534::Config::OUT);
  this->linePox->config(Outer_Line_EN - 100, TCA9534::Config::OUT);
  this->linePox->config(Line_EN - 100, TCA9534::Config::OUT);
  
  this->motorPox1->init(false);
  
  this->motorPox2->init(false);
  
  this->motorPox1->pinMode1(MO1_DI1 - 80, OUTPUT);
  this->motorPox1->pinMode1(MO1_DI2 - 80, OUTPUT);
  this->motorPox1->pinMode1(MO1_DIO3 - 80, INPUT);
  this->motorPox1->pinMode1(MO1_DIO4 - 80, OUTPUT);
  this->motorPox1->pinMode1(MO2_DI1 - 80, OUTPUT);
  this->motorPox1->pinMode1(MO2_DI2 - 80, OUTPUT);
  this->motorPox1->pinMode1(MO2_DIO3 - 80, INPUT);
  this->motorPox1->pinMode1(MO2_DIO4 - 80, OUTPUT);
  
  this->motorPox2->pinMode1(MO3_DI1 - 90, OUTPUT);
  this->motorPox2->pinMode1(MO3_DI2 - 90, OUTPUT);
  this->motorPox2->pinMode1(MO3_DIO3 - 90, INPUT);
  this->motorPox2->pinMode1(MO3_DIO4 - 90, OUTPUT);
  this->motorPox2->pinMode1(MO4_DI1 - 90, OUTPUT);
  this->motorPox2->pinMode1(MO4_DI2 - 90, OUTPUT);
  this->motorPox2->pinMode1(MO4_DIO3 - 90, INPUT);
  this->motorPox2->pinMode1(MO4_DIO4 - 90, OUTPUT);

  digitalWrite(Motor_Pox1_CS, HIGH);
  digitalWrite(Motor_Pox2_CS, HIGH);
  digitalWrite(Motor_ADC_CS, HIGH);
  digitalWrite(Line_CS_A, HIGH);
  digitalWrite(Line_CS_B, HIGH);
  digitalWrite(Line_CS_C, HIGH);
  digitalWrite(Line_CS_D, HIGH);
  digitalWrite(Line_CS_O, HIGH);
  digitalWrite(Mouse_Sensor_CS, HIGH);

  Serial.println("IO init done");
}

void IO::read() {
  uint8_t port1 = switchPox1->input();
  uint8_t port2 = switchPox2->input();

  for (int i = 0; i < 8; i++)
  {
    switchPox1state[i] = (port1 >> i) & 0x01;
    switchPox2state[i] = (port2 >> i) & 0x01;
  }

  motorPox1state[2] = this->motorPox1->read1(2);
  motorPox1state[3] = this->motorPox1->read1(3);
  motorPox1state[6] = this->motorPox1->read1(6);
  motorPox1state[7] = this->motorPox1->read1(7);

  motorPox2state[2] = this->motorPox2->read1(2);
  motorPox2state[3] = this->motorPox2->read1(3);
  motorPox2state[6] = this->motorPox2->read1(6);
  motorPox2state[7] = this->motorPox2->read1(7);
}

bool IO::digitalRead(digitalReadPins pin) {
  if(pin < 40) {
    return digitalReadFast(pin);
  }else if (pin < 50) {
    return switchPox1state[pin - 40];
  }else if (pin < 60) {
    return switchPox2state[pin - 50];
  }else if (pin < 90) {
    return motorPox1state[pin - 80];
  }else if (pin < 100) {
    return motorPox1state[pin - 90];
  }else {
    return false;
  }
}

void IO::digitalWrite(digitalWritePins pin, bool value) {
  if(pin < 40) {
    digitalWriteFast(pin, value);
  }else if(pin < 80) {
    value ? this->pca->setChannelOn(pin - 60) : this->pca->setChannelOff(pin - 60);
  }else if(pin < 90) {
    this->motorPox1->write1(pin - 80, value);
  }else if(pin < 100) {
    this->motorPox2->write1(pin - 90, value);
  }else if(pin < 110) {
    this->linePox->output(pin - 100, value);
  }
}

void IO::pwmWrite(pwmWritePins pin, int value) {
  if(pin < 40) {
    analogWrite(pin, value);
  }else if(pin < 80) {
    this->pca->setChannelPWM(pin - 60, value);
  }
}

void IO::pwmSetFreq(pwmWritePins pin, int value) {
  if(pin < 40) {
    analogWriteFrequency(pin, value);
  }else if(pin < 80) {
    this->pca->setPWMFrequency(value);
  }
}

int IO::analogRead(analogReadPins pin) {
  return ::analogRead(pin);
}
