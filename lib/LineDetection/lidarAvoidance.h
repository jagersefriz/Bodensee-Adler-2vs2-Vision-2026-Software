#ifndef lidarAvoidance_h_
#define lidarAvoidance_h_

#include <Arduino.h>
#include "settings.h"
#include "positionDetection.h"
#include "rpiCam.h"

#define LINE_BUFFER 20

struct LidarAvoidanceData {
  float angle = 0;
  bool present = false;
  bool lineAssistance = false;
};

class LidarAvoidance {
  public:
    LidarAvoidance(LidarAvoidanceData *lidarAvoidanceData, PositionData *posData, RpiCamData *camData);
    void init();
    void read();

  private:
    LidarAvoidanceData *lidarAvoidanceData;
    PositionData *posData;
    RpiCamData *camData;

    int xMax = FIELD_WIDTH_CM/2 - LINE_BUFFER;
    int xMin = -FIELD_WIDTH_CM/2 + LINE_BUFFER;
    int yMax = FIELD_LENGTH_CM - LINE_BUFFER;
    int yMin = LINE_BUFFER;

    int penaltyAreaXMin = -40;
    int penaltyAreaXMax = 40;
    int penaltyAreaYMin = 40;
    int penaltyAreaYMax = FIELD_LENGTH_CM - 40;
};


#endif