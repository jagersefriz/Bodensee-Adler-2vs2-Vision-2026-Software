#include "positionDetection.h"

void PositionDetection::init(CommunicationData *comData) {
  this->comData = comData;

  topLine = LinearFunction(0, FIELD_LENGTH_CM, -FIELD_WIDTH_CM / 2, FIELD_WIDTH_CM / 2, 218, 219);
  bottomLine = LinearFunction(0, 0, -FIELD_WIDTH_CM / 2, FIELD_WIDTH_CM / 2, -1, 1);

  leftLine = LinearFunction(0, -79, -109, 109, -80, -78);
  rightLine = LinearFunction(0, 79, -109, 109, 78, 80);

  topPenaltyLine = LinearFunction(0, 194, - ((80 / 2) - 15), ((80 / 2) - 15), 193, 195);
  bottomPenaltyLine = LinearFunction(0, 25, - ((80 / 2) - 15), ((80 / 2) - 15), 24, 26);

  topLeftPenaltyCircle = CircularFunction(-25, 209, 15, -40, -25, 194, 209);
  topRightPenaltyCircle= CircularFunction(25, 209, 15, 25, 40, 194, 209);
  bottomLeftPenaltyCircle = CircularFunction(-25, 10, 15, -40, -25, 10, 25);
  bottomRightPenaltyCircle = CircularFunction(-25, 10, 15, 25, 40, 10, 25);
}

PositionDetection::PositionDetection(SensorData *sensorData, PositionData *posData) {
  this->sensorData = sensorData;
  this->posData = posData;
}

void PositionDetection::update() {
  posData->deltaX = sensorData->pmw3389_data->deltaX * cos(-(sensorData->bno055_data->orientation.x / 180.0 * PI)) - sensorData->pmw3389_data->deltaY * sin(-(sensorData->bno055_data->orientation.x / 180.0 * PI));
  posData->deltaY = sensorData->pmw3389_data->deltaX * sin(-(sensorData->bno055_data->orientation.x / 180.0 * PI)) + sensorData->pmw3389_data->deltaY * cos(-(sensorData->bno055_data->orientation.x / 180.0 * PI));

  posData->lift = sensorData->pmw3389_data->isOnSurface;
  posData->movement = sensorData->pmw3389_data->isMotion;

  posData->thresholdX -= sensorData->pmw3389_data->thresholdDeltaXarray[sensorData->pmw3389_data->pmwIndex];
  sensorData->pmw3389_data->thresholdDeltaXarray[sensorData->pmw3389_data->pmwIndex] = abs(sensorData->pmw3389_data->deltaX * 100);
  posData->thresholdX += abs(sensorData->pmw3389_data->deltaX * 100);
  posData->thresholdY -= sensorData->pmw3389_data->thresholdDeltaYarray[sensorData->pmw3389_data->pmwIndex];
  sensorData->pmw3389_data->thresholdDeltaYarray[sensorData->pmw3389_data->pmwIndex] = abs(sensorData->pmw3389_data->deltaY * 100);
  posData->thresholdY += abs(sensorData->pmw3389_data->deltaY * 100);
  
  sensorData->pmw3389_data->pmwIndex = (sensorData->pmw3389_data->pmwIndex + 1) % 50;

  int currentWidth = sensorData->rpiCam_data->leftDistance + sensorData->rpiCam_data->rightDistance;
  int currentLength = sensorData->rpiCam_data->frontDistance + sensorData->rpiCam_data->backDistance;

  int tolerance = 40;
  if(currentWidth < FIELD_WIDTH_CM + 2 * LINE_KEEPOUT_CM + tolerance && currentWidth > FIELD_WIDTH_CM + 2 * LINE_KEEPOUT_CM - tolerance) {
    if(lastData.xPos != sensorData->rpiCam_data->xPos && lastData.leftDistance != sensorData->rpiCam_data->leftDistance && lastData.rightDistance != sensorData->rpiCam_data->rightDistance) {
      posData->x = sensorData->rpiCam_data->xPos;
      lastData.xPos = sensorData->rpiCam_data->xPos;
      lastData.leftDistance = sensorData->rpiCam_data->leftDistance;
      lastData.rightDistance = sensorData->rpiCam_data->leftDistance;
    }
  }

  if(currentLength < FIELD_LENGTH_CM + 2 * LINE_KEEPOUT_CM + tolerance && currentLength > FIELD_LENGTH_CM + 2 * LINE_KEEPOUT_CM - tolerance) {
    if(lastData.yPos != sensorData->rpiCam_data->yPos && lastData.frontDistance != sensorData->rpiCam_data->frontDistance && lastData.backDistance != sensorData->rpiCam_data->backDistance) {
      posData->y = sensorData->rpiCam_data->yPos;
      lastData.yPos = sensorData->rpiCam_data->yPos;
      lastData.frontDistance = sensorData->rpiCam_data->frontDistance;
      lastData.backDistance = sensorData->rpiCam_data->backDistance;
    }
  }

  posData->x += posData->deltaX;
  posData->y += posData->deltaY;

  getLineIntersection();
  updateObjects();
}

int PositionDetection::getAngleToObject(Object targetObject) {
  return getAngleBetweenObjects(Object(posData->x, posData->y), targetObject);
}

int PositionDetection::getAngleBetweenObjects(Object startObject, Object targetObject) {
  return int(atan2(targetObject.xPos - startObject.xPos, targetObject.yPos - startObject.yPos) * 180.0F / PI);
}

float PositionDetection::getDistanceToObject(Object targetObject) {
  return getDistanceBetweenObjects(Object(posData->x, posData->y), targetObject);
}

float PositionDetection::getDistanceBetweenObjects(Object startObject, Object targetObject) {
  return sqrt(pow(targetObject.xPos - startObject.xPos, 2) + pow(targetObject.yPos - startObject.yPos, 2));
}

float PositionDetection::getLastDistanceBetweenObjects(Object startObject, Object targetObject) {
  return sqrt(pow(targetObject.lastXPos - startObject.lastXPos, 2) + pow(targetObject.lastYPos - startObject.lastYPos, 2));
}

float PositionDetection::getDerivativeDistanceToObject(Object targetObject) {
  return getDerivativeDistanceBetweenObjects(posData->ownRobot, targetObject);
}

float PositionDetection::getDerivativeDistanceBetweenObjects(Object startObject, Object targetObject) {
  float currentDistance = getDistanceBetweenObjects(startObject, targetObject);
  float lastDistance = getLastDistanceBetweenObjects(startObject, targetObject);
  return currentDistance - lastDistance;
}

void PositionDetection::updateObjects() {
  posData->ownRobot.lastXPos = posData->ownRobot.xPos;
  posData->ownRobot.lastYPos = posData->ownRobot.yPos;
  posData->ownRobot.xPos = posData->x;
  posData->ownRobot.yPos = posData->y;
  posData->ownRobot.deltaX = sensorData->pmw3389_data->deltaX;
  posData->ownRobot.deltaY = sensorData->pmw3389_data->deltaY;
  posData->ownRobot.speed = sqrt(pow(posData->ownRobot.deltaX, 2) + pow(posData->ownRobot.deltaY, 2)) / 100.0 / (sensorData->pmw3389_data->deltaTime / 1000000.0);

  if(sensorData->rpiCam_data->ballPresent) {
    posData->ball.xPos = posData->ownRobot.xPos + float(sensorData->rpiCam_data->ballDistance) * sin((sensorData->rpiCam_data->ballAngle + sensorData->bno055_data->orientation.x) / 180.0 * PI);
    posData->ball.yPos = posData->ownRobot.yPos + float(sensorData->rpiCam_data->ballDistance) * cos((sensorData->rpiCam_data->ballAngle + sensorData->bno055_data->orientation.x) / 180.0 * PI);
  }else if(comData->rx.ball_visible){
    posData->ball.xPos = comData->rx.ball_x_position;
    posData->ball.yPos = comData->rx.ball_y_position;
  };

  posData->enemyRobot[0].xPos = sensorData->rpiCam_data->opp0x;
  posData->enemyRobot[0].yPos = sensorData->rpiCam_data->opp0y;
  posData->enemyRobot[0].present = posData->enemyRobot[0].xPos != 0 && posData->enemyRobot[0].yPos != 0;
  posData->enemyRobot[1].xPos = sensorData->rpiCam_data->opp1x;
  posData->enemyRobot[1].yPos = sensorData->rpiCam_data->opp1y;
  posData->enemyRobot[1].present = posData->enemyRobot[1].xPos != 0 && posData->enemyRobot[1].yPos != 0;
  posData->enemyRobot[2].xPos = sensorData->rpiCam_data->opp2x;
  posData->enemyRobot[2].yPos = sensorData->rpiCam_data->opp2y;
  posData->enemyRobot[2].present = posData->enemyRobot[2].xPos != 0 && posData->enemyRobot[2].yPos != 0;

  for(int i = 0; i < 3; i++) {
    posData->enemyRobot[i].present = getDistanceBetweenObjects(posData->otherRobot, posData->enemyRobot[i]) > 10;
  }
}

void PositionDetection::computeBallMovement() {

  robotXChange += sensorData->pmw3389_data->deltaX;
  robotYChange += sensorData->pmw3389_data->deltaY;

  if(millis() - lastBallTimer > 100) {
    Serial.print("ballAngle: " + String(sensorData->rpiCam_data->ballAngle) + "  ballDistance: " + String(sensorData->rpiCam_data->ballDistance) + "  robotXChange: " + String(robotXChange) + "  robotYChange: " + String(robotYChange) + " bno: " + String(sensorData->bno055_data->orientation.x));
    lastBallTimer = millis();
    int ballAngle = sensorData->rpiCam_data->ballAngle - sensorData->bno055_data->orientation.x;
    int ballDistance = sensorData->rpiCam_data->ballDistance;

    float x = ballDistance * sin(ballAngle / 180.0 * PI);
    float y = ballDistance * cos(ballAngle / 180.0 * PI);
    float dx = x - lastBallX;
    float dy = y - lastBallY;

    Serial.print(" | relDx: " + String(dx) + "  relDy: " + String(dy) + " x: " + String(x) + "  y: " + String(y));

    dx -= robotXChange;
    dy -= robotYChange;
    printf(" dxBall: %.6f dyBall: %.6f\n", dx, dy);
    dx = dx / (millis() - lastBallTimer);
    dy = dy / (millis() - lastBallTimer);
    
    posData->ball.deltaX = abs(dx) > 0.3 ? dx : 0.0;
    posData->ball.deltaY = abs(dy) > 0.3 ? dy : 0.0;

    lastBallX = x;
    lastBallY = y;
    robotXChange = 0;
    robotYChange = 0;
  }
}


void PositionDetection::getLineIntersection() {
  std::vector<double> v = {double(posData->x), double(posData->y), double(posData->deltaX), double(posData->deltaY)};
  std::vector<double> sideVector = {double(posData->y), double(posData->x), double(posData->deltaY), double(posData->deltaX)};
  float x1 = 0;
  float y1 = 0;
  float x2 = 0;
  float y2 = 0;

  if(topLine.isIntersecting(v)) {
    topLine.getIntersection(v, &x1, &y1);
    posData->lineIntersectionX = x1;
    posData->lineIntersectionY = y1;
  }

  if(bottomLine.isIntersecting(v)) {
    bottomLine.getIntersection(v, &x1, &y1);
    posData->lineIntersectionX = x1;
    posData->lineIntersectionY = y1;
  }

  if(leftLine.isIntersecting(sideVector)) {
    leftLine.getIntersection(sideVector, &x1, &y1);
    posData->lineIntersectionY = x1;
    posData->lineIntersectionX = y1;
  }

  if(rightLine.isIntersecting(sideVector)) {
    rightLine.getIntersection(sideVector, &x1, &y1);
    posData->lineIntersectionY = x1;
    posData->lineIntersectionX = y1;
  }

  if(topPenaltyLine.isIntersecting(v)) {
    topPenaltyLine.getIntersection(v, &x1, &y1);
    posData->lineIntersectionX = x1;
    posData->lineIntersectionY = y1;
  }

  if(bottomPenaltyLine.isIntersecting(v)) {
    bottomPenaltyLine.getIntersection(v, &x1, &y1);
    posData->lineIntersectionX = x1;
    posData->lineIntersectionY = y1;
  }

  if(topLeftPenaltyCircle.isIntersecting(v)) {
    topLeftPenaltyCircle.getIntersection(v, &x1, &y1, &x2, &y2);
    posData->lineIntersectionX = x1;
    posData->lineIntersectionY = y1;
  }

  if(topRightPenaltyCircle.isIntersecting(v)) {
    topRightPenaltyCircle.getIntersection(v, &x1, &y1, &x2, &y2);
    posData->lineIntersectionX = x1;
    posData->lineIntersectionY = y1;
  }

  if(bottomLeftPenaltyCircle.isIntersecting(v)) {
    bottomLeftPenaltyCircle.getIntersection(v, &x1, &y1, &x2, &y2);
    posData->lineIntersectionX = x1;
    posData->lineIntersectionY = y1;
  }

  if(bottomRightPenaltyCircle.isIntersecting(v)) {
    bottomRightPenaltyCircle.getIntersection(v, &x1, &y1, &x2, &y2);
    posData->lineIntersectionX = x1;
    posData->lineIntersectionY = y1;
  }

  int dX = abs(abs(posData->lineIntersectionX) - abs(posData->x));
  int dY = abs(abs(posData->lineIntersectionY) - abs(posData->y));

  posData->lineIntersectionDistance = sqrt(dX * dX + dY * dY);
}

bool PositionDetection::isFacingGoal() {
  Object rightGoalPost = Object(GOAL_WIDTH/2, ENEMY_GOALPOST_Y);
  Object leftGoalPost = Object(-GOAL_WIDTH/2, ENEMY_GOALPOST_Y);

  int rightAngle = getAngleToObject(rightGoalPost);
  int leftAngle = getAngleToObject(leftGoalPost);

  if(rightAngle - sensorData->bno055_data->orientation.x > GOAL_THRESHOLD && leftAngle - sensorData->bno055_data->orientation.x < -GOAL_THRESHOLD)
  {
    return true;
  }
  return false;
}