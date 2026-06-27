#ifndef _positionDetection_h_
#define _positionDetection_h_

#include <Arduino.h>
#include "SensorManagment.h"
#include "robot_communication_struct.h"
#include "circularFunction.h"
#include "linearFunction.h"
#include "object.h"
#include "rpiCam.h"

struct PositionData {
  float x = 0;
  float y = 0;
  float deltaX = 0;
  float deltaY = 0;
  float thresholdX = 0;
  float thresholdY = 0;

  int lineIntersectionDistance = 0;
  int lineIntersectionX = 0;
  int lineIntersectionY = 0;

  bool lift = false;
  bool movement = false;

  float speed = 0;

  Object ball = Object(0, FIELD_LENGTH_CM / 2.0);
  Object ownRobot = Object(0, 0, 0, 0, 0);
  Object otherRobot = Object(0, 0, 0, 0, 0);
  Robot enemyRobot[3] = {Robot(0, 0), Robot(0, 0), Robot(0, 0)}; 
  Object targetGoal = Object(0, FIELD_LENGTH_CM);
  Object ownGoal = Object(0, 0, 0, 0, 0);
  Object rightSneakAttackPoint = Object(40, 175);
  Object leftSneakAttackPoint = Object(-40, 175);

  Object tlTestPoint = Object(-45, 190, 0, 0, 0);
  Object trTestPoint = Object(45, 190, 0, 0, 0);
  Object blTestPoint = Object(-45, 30, 0, 0, 0);
  Object brTestPoint = Object(45, 30, 0, 0, 0);
};

class PositionDetection {
  public:
    PositionDetection(SensorData *sensorData, PositionData *posData);

    void init(CommunicationData *comData);
    void update();
    void getLineIntersection();
    bool isFacingGoal();

    int getAngleToObject(Object targetObject);
    int getAngleBetweenObjects(Object startObject, Object targetObject);
    float getDistanceToObject(Object targetObject);
    float getDistanceBetweenObjects(Object startObject, Object targetObject);
    float getLastDistanceBetweenObjects(Object startObject, Object targetObject);
    float getDerivativeDistanceToObject(Object targetObject);
    float getDerivativeDistanceBetweenObjects(Object startObject, Object targetObject);

    void updateObjects();


  private:
    CommunicationData *comData;
    SensorData *sensorData;
    PositionData *posData;

    LinearFunction topLine;
    LinearFunction bottomLine;
    LinearFunction leftLine;
    LinearFunction rightLine;

    LinearFunction topPenaltyLine;
    LinearFunction bottomPenaltyLine;

    CircularFunction topLeftPenaltyCircle;
    CircularFunction topRightPenaltyCircle;
    CircularFunction bottomLeftPenaltyCircle;
    CircularFunction bottomRightPenaltyCircle;

    RpiCamData lastData;

    float lastBallTimer = 0;
    float robotXChange = 0;
    float robotYChange = 0;
    float lastBallX = 0;
    float lastBallY = 0;
    void computeBallMovement();

};

#endif


