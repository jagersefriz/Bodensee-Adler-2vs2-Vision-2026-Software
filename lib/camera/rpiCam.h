#ifndef rpiCam_h
#define rpiCam_h

#include <Arduino.h>
#include "io.h"

static uint8_t rx_buffer[1024];

enum goals {
  yellowGoal = 0,
  blueGoal = 1
};

struct RpiCamData {
  bool initialised = false;
  int lastRead = 0;
  bool read = false;

  bool ballPresent;
  bool yellowGoalPresent;
  bool blueGoalPresent;
  bool ballCaptured;
  float ballAngle;
  int ballDistance;
  int yellowGoalAngle;
  int yellowGoalDistance;
  int blueGoalAngle;
  int blueGoalDistance;

  int xPos;
  int yPos;

  int ballX;
  int ballY;

  int frontDistance;
  int rightDistance;
  int backDistance;
  int leftDistance;

  int opp0x = 0;
  int opp0y = 0;
  int opp1x = 0;
  int opp1y = 0;
  int opp2x = 0;
  int opp2y = 0;

  int messageCounter = 0;
  int startTime = 0;
};

class RpiCam {
  public:
    RpiCam(IO *io, HardwareSerialIMXRT *uart, int baudRate, RpiCamData *data);
    void init();
    void read(float xRotation);
    int counter = 0;
    
  private:
    IO *io;
    HardwareSerialIMXRT *uart;
    RpiCamData *data;
    bool start = false;
    int baudRate;
    bool ballPresent;
    int ballAngle;
    int ballDistance;
    bool goalPresent[2];
    int goalAngle[2];
    int goalDistance[2];
};

#endif