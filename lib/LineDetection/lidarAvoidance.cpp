#include "lidarAvoidance.h"

LidarAvoidance::LidarAvoidance(LidarAvoidanceData *lidarAvoidanceData, PositionData *posData, RpiCamData *camData) {
  this->lidarAvoidanceData = lidarAvoidanceData;
  this->posData = posData;
  this->camData = camData;
}

void LidarAvoidance::init() {}

void LidarAvoidance::read() {
  lidarAvoidanceData->present = false;
  lidarAvoidanceData->lineAssistance = false;

  bool leftOut = false;
  int driveAngle = 0;
  int outCounter = 0;

  if(posData->x > xMax){
    lidarAvoidanceData->present = true;
    outCounter++;
    leftOut = true;
    driveAngle += -90;
  }
  if(posData->x < xMin){
    lidarAvoidanceData->present = true;
    outCounter++;
    driveAngle += 90;
  }
  if(posData->y > yMax){
    lidarAvoidanceData->present = true;
    outCounter++;
    if(leftOut) driveAngle -= 180;
    else driveAngle += 180;
  }
  if(posData->y < yMin){
    lidarAvoidanceData->present = true;
    outCounter++;
    driveAngle += 0;
  }

  if(outCounter > 0){
    lidarAvoidanceData->angle = driveAngle / outCounter;
  }

  if(posData->x > penaltyAreaXMin && posData->x < penaltyAreaXMax &&
     posData->y > penaltyAreaYMax && posData->y < yMax){
    lidarAvoidanceData->present = true;
    float distFront = posData->y - penaltyAreaYMax;
    float distLeft  = posData->x - penaltyAreaXMin;
    float distRight = penaltyAreaXMax - posData->x;

    if(distFront <= distLeft && distFront <= distRight) lidarAvoidanceData->angle = 180;
    else if(distLeft <= distRight) lidarAvoidanceData->angle = -90;
    else lidarAvoidanceData->angle = 90;
  }
  if(posData->x > penaltyAreaXMin && posData->x < penaltyAreaXMax &&
     posData->y < penaltyAreaYMin && posData->y > yMin){
    lidarAvoidanceData->present = true;
    float distFront = penaltyAreaYMin - posData->y;
    float distLeft  = posData->x - penaltyAreaXMin;
    float distRight = penaltyAreaXMax - posData->x;

    if(distFront <= distLeft && distFront <= distRight) lidarAvoidanceData->angle = 0;
    else if(distLeft <= distRight) lidarAvoidanceData->angle = -90;
    else lidarAvoidanceData->angle = 90;
  }

  if(posData->x > xMax - BUFFER_ZONE) lidarAvoidanceData->lineAssistance = true;
  if(posData->x < xMin + BUFFER_ZONE) lidarAvoidanceData->lineAssistance = true;
  if(posData->y > yMax - BUFFER_ZONE) lidarAvoidanceData->lineAssistance = true;
  if(posData->y < yMin + BUFFER_ZONE) lidarAvoidanceData->lineAssistance = true;

  if(posData->x > penaltyAreaXMin && posData->x < penaltyAreaXMax &&
     posData->y > penaltyAreaYMax - BUFFER_ZONE && posData->y < yMax)
    lidarAvoidanceData->lineAssistance = true;
  if(posData->y > penaltyAreaYMax && posData->y < yMax &&
     posData->x > penaltyAreaXMin - BUFFER_ZONE && posData->x < penaltyAreaXMin)
    lidarAvoidanceData->lineAssistance = true;
  if(posData->y > penaltyAreaYMax && posData->y < yMax &&
     posData->x > penaltyAreaXMax && posData->x < penaltyAreaXMax + BUFFER_ZONE)
    lidarAvoidanceData->lineAssistance = true;

  if(posData->x > penaltyAreaXMin && posData->x < penaltyAreaXMax &&
     posData->y < penaltyAreaYMin + BUFFER_ZONE && posData->y > yMin)
    lidarAvoidanceData->lineAssistance = true;
  if(posData->y < penaltyAreaYMin && posData->y > yMin &&
     posData->x > penaltyAreaXMin - BUFFER_ZONE && posData->x < penaltyAreaXMin)
    lidarAvoidanceData->lineAssistance = true;
  if(posData->y < penaltyAreaYMin && posData->y > yMin &&
     posData->x > penaltyAreaXMax && posData->x < penaltyAreaXMax + BUFFER_ZONE)
    lidarAvoidanceData->lineAssistance = true;

  if(lidarAvoidanceData->present) lidarAvoidanceData->lineAssistance = true;
}