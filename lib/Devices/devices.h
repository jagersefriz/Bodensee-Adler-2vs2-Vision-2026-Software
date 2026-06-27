#include <Arduino.h>
#include "LineDetection.h"
#include "adc108s102.h"
#include "TCA9534.h"
#include "SPI.h"
#include "Wire.h"
#include "Movement.h"
#include "SensorManagment.h"
#include "debug.h"
#include "switches.h"
#include "psk.h"
#include "tactics.h"
#include "debugger.h"
#include "MCP23S08.h"
#include "PCA9685.h"
#include "io.h"
#include "Adafruit_NeoPixel.h"
#include "kicker.h"
#include "hc05.h"
#include "robot_communication.h"
#include "at2308.h"
#include "lidarAvoidance.h"

TCA9534 switchPox1(Wire1, 0x20);
TCA9534 switchPox2(Wire1, 0x21);
TCA9534 linePox(Wire2, 0x22);
PCA9685 pca(Wire2, 400000, B000111);
MCP23S08 powerPox1(Motor_Pox1_CS, &SPI1);
MCP23S08 powerPox2(Motor_Pox2_CS, &SPI1);
IO io(&switchPox1, &switchPox2, &pca, &powerPox1, &powerPox2, &linePox);

LineData line_data; 
ADC108S102 primaryAdc_A(&SPI, &io, Line_CS_A);
ADC108S102 primaryAdc_B(&SPI, &io, Line_CS_B);
ADC108S102 primaryAdc_C(&SPI, &io, Line_CS_C);
ADC108S102 primaryAdc_D(&SPI, &io, Line_CS_D);
ADC108S102 outerAdc(&SPI, &io, Line_CS_O);
LineDetection lineDetection(&line_data, &primaryAdc_A, &primaryAdc_B, &primaryAdc_C, &primaryAdc_D, &outerAdc);

RpiCamData rpiCamData;
RpiCam rpiCam(&io, &Serial5, 115200, &rpiCamData);

Adafruit_BNO055 bno055(55, 0x28, 0x29, &Wire1);
sensors_event_t bno055_data;

INA219_DATA supply_1_ina_data;
INA219_DATA supply_2_ina_data;
INA219_DATA dribbler_1_ina_data;
INA219_DATA dribbler_2_ina_data;
INA219_DATA kicker_ina_data;
INA219_DATA kickerVoltage_ina_data;
INA219_DATA motor_ina_data;
INA219 supply_1_Ina(0x40, &Wire2);
INA219 supply_2_Ina(0x41, &Wire2);
INA219 dribbler_1_Ina(0x42, &Wire2);
INA219 dribbler_2_Ina(0x43, &Wire2);
INA219 kicker_Ina(0x44, &Wire2);
INA219 kickerVoltage_Ina(0x46, &Wire2);
INA219 motorIna(0x45, &Wire2);

PskData psk_data;
Psk frontPsk(&psk_data.front, &Wire, 0x71);
Psk frontRightPsk(&psk_data.frontRight, &Wire, 0x72);
Psk rightPsk(&psk_data.right, &Wire, 0x73);
Psk backRightPsk(&psk_data.backRight, &Wire, 0x74);
Psk backPsk(&psk_data.back, &Wire, 0x75);
Psk backLeftPsk(&psk_data.backLeft, &Wire, 0x76);
Psk leftPsk(&psk_data.left, &Wire, 0x77);
Psk frontLeftPsk(&psk_data.frontLeft, &Wire, 0x78);

SwitchData switch_data;
Switches switches(&io, &switch_data);

LightBarrier_Data lightBarrier_data;
LightBarrier lightBarrier(&io, Lightbarrier_Pin, &lightBarrier_data);

PMW3389_DATA pmw3389_data;
PMW3389 pmw3389(&io, &SPI, Mouse_Sensor_CS);

Sensors sensors(&pmw3389, &lightBarrier, &lineDetection, &rpiCam, &bno055, &supply_1_Ina, &supply_2_Ina, &dribbler_1_Ina, &dribbler_2_Ina, &kicker_Ina, &kickerVoltage_Ina, &motorIna, &frontPsk, &frontRightPsk, &rightPsk, &backRightPsk, &backPsk, &backLeftPsk, &leftPsk, &frontLeftPsk, &switches);
SensorData sensor_data(&pmw3389_data, &lightBarrier_data, &line_data, &rpiCamData, &bno055_data, &supply_1_ina_data, &supply_2_ina_data, &dribbler_1_ina_data, &dribbler_2_ina_data, &kicker_ina_data, &kickerVoltage_ina_data, &motor_ina_data, &psk_data, &switch_data);
SensorManagment sensorManagment(&io, &sensors, &sensor_data);
  
CommunicationData communicationData;
PositionData position_data;
PositionDetection positionDetection(&sensor_data, &position_data);

LidarAvoidanceData lidarAvoidanceData;
LidarAvoidance lidarAvoidance(&lidarAvoidanceData, &position_data, &rpiCamData);

Kicker kicker(&io, &sensor_data, &sensorManagment);
AT2308 dribbler(&io, V_Dribbler_2_EN, EXT_Dribbler_Speed);
Movement movement(&io, &sensor_data, &position_data, &lidarAvoidanceData, &kicker, &dribbler);

HC05 hc05(&Serial2);
RobotCommunication robotCommunication(&sensor_data, &position_data, &hc05, &communicationData);

Adafruit_NeoPixel ringLeds(24, 29, NEO_RGB + NEO_KHZ800);
Adafruit_NeoPixel switchLeds(4, 0, NEO_RBG + NEO_KHZ800);
Debug debug(&io, &sensors, &positionDetection, &position_data, &communicationData, &sensor_data, &lidarAvoidanceData, &movement, &Serial, 115200, &switchLeds, &ringLeds);

Tactics tactics(&sensorManagment, &sensor_data, &positionDetection, &position_data, &lidarAvoidanceData, &robotCommunication, &communicationData, &sensors, &movement, &debug);
