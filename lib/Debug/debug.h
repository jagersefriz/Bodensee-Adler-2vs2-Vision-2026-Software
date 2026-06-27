#ifndef debug_h
#define debug_h

#include <Arduino.h>
#include "SensorManagment.h"
#include "Movement.h"
#include "settings.h"
#include "robot_communication.h"
#include "Adafruit_NeoPixel.h"
#include "lidarAvoidance.h"

class Debug {
  public:
    Debug(IO *io, Sensors *sensors, PositionDetection *positionDetection, PositionData *posData, CommunicationData *communicationData, SensorData *data, LidarAvoidanceData *lidarAvoidanceData, Movement *movement, usb_serial_class *serial, int baudRate, Adafruit_NeoPixel *leds, Adafruit_NeoPixel *topLeds);

    void init();

    void batteryCheck();
    void showRpiStatus();

    void printData();
    float runTime(bool print);
    void setSwitchLed(int led, int r, int g, int b);
    void setSwitchLedsOff();
    void setSwitchLeds(uint8_t r, uint8_t g, uint8_t b);

    void setTopLed(int led, int r, int g, int b);
    void setTopLedsOff();
    void setTopLeds(uint8_t r, uint8_t g, uint8_t b);

  private:
    void lineDebugPrints();
    void bltDebugPrints();
    float batteryDischargeThresholds[3] = {14.24, 13.56, 13.08};
    
    LidarAvoidanceData *lidarAvoidanceData;
    SensorData *data;
    Sensors *sensors;
    PositionDetection *positionDetection;
    PositionData *posData;
    CommunicationData *communicationData;
    Movement *movement;
    usb_serial_class *serial;
    int baudRate;
    Adafruit_NeoPixel *topLeds;
    Adafruit_NeoPixel *leds;
    IO *io;

    IntervalTimer peizoTimer;
    void disablePiezo1();
    void disablePiezo2();
    void disablePiezo3();
    void enablePiezo();
    void ansiClear();
    bool piezoEnabled = true;

    int batteryVoltageCount = 0;
    int ringCounter = 0;
    int ringTimer = 0;
};

#endif