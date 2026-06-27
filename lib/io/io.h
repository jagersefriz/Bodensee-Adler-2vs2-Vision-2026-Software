#ifndef _io_h_
#define _io_h_

#include <Arduino.h>
#include "TCA9534.h"
#include "MCP23S08.h"
#include "PCA9685.h"

enum digitalReadPins {
  Button_POX_INT = 10,
  BLDC_Driver_Fault = 28,
  Switch_POX_INT = 31,

  Switch_1 = 40,
  Switch_2 = 41,
  Switch_3 = 42,
  Switch_4 = 43,
  Switch_5 = 44,
  Switch_6 = 45,
  Switch_7 = 46,
  Switch_8 = 47,

  Button_1 = 50,
  Button_2 = 51,
  Button_3 = 52,
  Button_4 = 53,
  Button_5 = 54,
  Button_6 = 55,
  RCJ_Out = 56,
  Start_Switch = 57,

  MO1_DIO3 = 82,
  MO2_DIO3 = 86,

  MO3_DIO3 = 92,
  MO4_DIO3 = 96,
};

enum digitalWritePins {
  Motor_Pox1_CS = 6,
  Motor_Pox2_CS = 9,
  BT1_EN = 18,
  BT2_EN = 19,
  Kicker_Pin = 22,
  BT_State = 30,
  EEPROM_WP = 32,
  RPI_EN = 33,

  Dribbler_Dir = 66,
  V_Dribbler_1_EN = 68,
  V_Dribbler_2_EN = 69,
  V_Step_Up_EN = 70,
  VMOT_EN = 71,
  Motor_ADC_CS = 72,
  Dribbler_Brake = 73,
  V_Pre_Charge_EN = 74,
  Step_Up_SHDN = 75,

  MO1_DI1 = 80,
  MO1_DI2 = 81,
  MO1_DIO4 = 83,
  MO2_DI1 = 84,
  MO2_DI2 = 85,
  MO2_DIO4 = 87,

  MO3_DI1 = 90,
  MO3_DI2 = 91,
  MO3_DIO4 = 93,
  MO4_DI1 = 94,
  MO4_DI2 = 95,
  MO4_DIO4 = 97,

  Line_CS_A = 100,
  Line_CS_B = 101,
  Line_CS_C = 102,
  Line_CS_D = 103,
  Line_CS_O = 104,
  Mouse_Sensor_CS = 105,
  Outer_Line_EN = 106,
  Line_EN = 107,
};

enum pwmWritePins {
  MO1_AI1 = 2,
  MO2_AI1 = 3,
  MO3_AI1 = 4,
  MO4_AI1 = 5,

  MO1_AI2 = 60,
  MO2_AI2 = 61,
  MO3_AI2 = 62,
  MO4_AI2 = 63,
  Piezo_Freq = 64,
  Dribbler_Speed = 65,
  EXT_Dribbler_Speed = 67,
};

enum analogReadPins {
  Lightbarrier_Pin = 23,
};

class IO {
  public:
    IO(TCA9534 *switchPox1, TCA9534 *switchPox2, PCA9685 *pca, MCP23S08 *motorPox1, MCP23S08 *motorPox2, TCA9534  *linePox);
    void init();
    void read();


    bool digitalRead(digitalReadPins pin);
    void digitalWrite(digitalWritePins pin, bool value);

    void pwmWrite(pwmWritePins pin, int value);
    void pwmSetFreq(pwmWritePins pin, int value);

    int analogRead(analogReadPins pin);
  
  private:
    bool switchPox1state[8] = {0};
    bool switchPox2state[8] = {0};
    bool motorPox1state[8] = {0};
    bool motorPox2state[8] = {0};
    TCA9534 *switchPox1, *switchPox2, *linePox;
    PCA9685 *pca;
    MCP23S08 *motorPox1, *motorPox2;
};
#endif