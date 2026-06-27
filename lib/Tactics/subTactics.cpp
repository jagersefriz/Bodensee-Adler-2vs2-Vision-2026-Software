#include "tactics.h"

void Tactics::roleSwitch() {
  if(!roleInitialised) {
    ownRole = data->switch_data->swi5 ? defender : neutral;
    roleInitialised = true;
  }

  if(!data->switch_data->startSwitch || !data->switch_data->rcj) {
    communicationData->tx.setStatus(Idle);
    return;
  }

  const bool partnerPlaying = communicationData->rx._available && communicationData->rx.status != Unavailable && communicationData->rx.status != Idle;

  const bool ownBallCaptured     = data->lightBarrier_data->ballCaptured;
  const bool partnerBallCaptured = communicationData->rx.ball_captured;

  const bool ownBallVisible     = data->rpiCam_data->ballPresent;
  const bool partnerBallVisible = communicationData->rx.ball_visible;

  const float ownBallDistance = hypotf(posData->ball.xPos - posData->ownRobot.xPos, posData->ball.yPos - posData->ownRobot.yPos);
  const float partnerBallDistance = hypotf((float)communicationData->rx.ball_x_position - posData->otherRobot.xPos, (float)communicationData->rx.ball_y_position - posData->otherRobot.yPos);

  const bool ownBehindBall     = posData->ownRobot.yPos <= posData->ball.yPos;
  const bool partnerBehindBall = posData->otherRobot.yPos <= (float)communicationData->rx.ball_y_position;

  if(!partnerPlaying) {
    setRoles(attacker);
    return;
  }

  if(!ownBallCaptured || !partnerBallCaptured) {
    if(ownBallCaptured)     { setRoles(attacker); return; }
    if(partnerBallCaptured) { setRoles(defender); return; }
  }

  if(ownBallVisible && !partnerBallVisible) { setRoles(attacker); return; }
  if(!ownBallVisible && partnerBallVisible) { setRoles(defender); return; }

  if(ownBallVisible && partnerBallVisible) {
    if(ownBallDistance + ROLE_BALL_DISTANCE_HYSTERESIS_CM < partnerBallDistance) { setRoles(attacker); return; }
    if(partnerBallDistance + ROLE_BALL_DISTANCE_HYSTERESIS_CM < ownBallDistance) { setRoles(defender); return; }
  }

  if(ownBallVisible && partnerBallVisible && fabsf(ownBallDistance - partnerBallDistance) < ROLE_GOALSIDE_MAX_DIST_DIFF_CM) {
    if(ownBehindBall && !partnerBehindBall) { setRoles(attacker); return; }
    if(!ownBehindBall && partnerBehindBall) { setRoles(defender); return; }
  }

  if(!ownBallVisible && !partnerBallVisible) {
    if(posData->ownRobot.yPos > communicationData->rx.robot_y_position) { setRoles(attacker); return; }
    if(posData->ownRobot.yPos < communicationData->rx.robot_y_position) { setRoles(defender); return; }
  }

  setRoles(ownRole);
}

void Tactics::setRoles(GameRole role) {
  const bool attacking = (role == attacker || role == neutral);
  ownRole = attacking ? neutral : defender;
  partnerRole = attacking ? defender : attacker;
  communicationData->tx.setStatus(attacking ? Attacking : Defending);
}

Tactics::Tactics(SensorManagment *managment, SensorData *data, PositionDetection *positionDetection, PositionData *posData, LidarAvoidanceData *lidarAvoidanceData, RobotCommunication *robotCommunication, CommunicationData *communicationData, Sensors *sensors, Movement *movement, Debug *debug) {
  this->managment = managment;
  this->data = data;
  this->posData = posData;
  this->lidarAvoidanceData = lidarAvoidanceData;
  this->positionDetection = positionDetection;
  this->sensors = sensors;
  this->robotCommunication = robotCommunication;
  this->communicationData = communicationData;
  this->movement = movement;
  this->debug = debug;
  pid1.begin(data);
  pid2.begin(data);
  xPid.begin(data);
  yPid.begin(data);
}

int Tactics::ballAproach(int targetGoalAngle, int ownGoalAngle, int targetGoalDistance, int ownGoalDistance, bool targetGoalPresent, bool ownGoalPresent, int maxSpeed) {
  int ballAngle = data->rpiCam_data->ballAngle;
  int ballDistance = abs(data->rpiCam_data->ballDistance);
  float driveBonus = 0;
  float driveRadius = 20.0;
  float driveAngle = 0;
  float watchAngle = 0;
  float speed = 100;
  
  if(abs(ballAngle) < 10) {
    driveAngle = ballAngle;
    speed = 100;

  }else if(abs(ballAngle) < 15) {
    driveAngle = ballAngle * 2.3;
    speed = 30 + ballDistance;

  }else if(abs(ballAngle) < 25 && false) {
    driveAngle = ballAngle * 2.3;
    speed = 50 + ballDistance;
  }else if(ballDistance < driveRadius && false) {
    if(ballAngle < -0 && ballAngle > -180) {
      driveAngle = ballAngle - 110;
    }else if(ballAngle > 0 && ballAngle < 180) {
      driveAngle = ballAngle + 110;
    }
    speed = 60;

  }else { 
    driveBonus = atanf(float(driveRadius / ballDistance)) * (180.0 / PI);
    if(ballAngle < 0) {
      driveBonus *= -1;
    }
    driveAngle = ballAngle + driveBonus;
    speed = 100; 

    int maxSpeedDistance = abs(ballDistancePid.calculatePID(0, ballDistance));
    int maxSpeedVelocity = abs(ballDerivativeDistancPid.calculatePID(30, positionDetection->getDerivativeDistanceToObject(posData->ball)));

    int maxSpeed = maxSpeedDistance;

    maxSpeed = (maxSpeed > 100) ? 100 : maxSpeed;
    maxSpeed = (maxSpeed < 50) ? 50 : maxSpeed;

    if(speed > maxSpeed) {
      speed = maxSpeed;
    }
  }

  if(driveAngle > 180) {
    driveAngle -= 360;
  }else if(driveAngle < -180) {
    driveAngle += 360;
  }

  if(abs(ballAngle) < 25) {
    watchAngle = ballAngle;
  }

  
  speed = min(speed, maxSpeed);
  movement->drive(speed, driveAngle, targetGoalAngle, 200 , true);
  return driveAngle;
}

void Tactics::sneakAttack(int targetGoalAngle, int ownGoalAngle, int targetGoalDistance, int ownGoalDistance, bool targetGoalPresent, bool ownGoalPresent) {
  if(!data->lightBarrier_data->ballCaptured) {
    ballAproach(targetGoalAngle, ownGoalAngle, targetGoalDistance, ownGoalDistance, targetGoalPresent, ownGoalPresent, 30);
  
  }else if(positionDetection->getDistanceToObject(posData->rightSneakAttackPoint) > 5 && positionDetection->getDistanceToObject(posData->leftSneakAttackPoint) > 5) {
    debug->setTopLeds(40, 50, 0);
    if(abs(data->bno055_data->orientation.x) > 176)
    {
      if(rotateActive) {
        rotateActive = false;
        movement->dribbler->setSpeed(50);
      }
      else if(millis() - rotateEndTimer > 2000){
        movement->driveToPoint(30, posData->leftSneakAttackPoint, 180, 1.0F, true);
      }
    }else{
      rotateActive = true;
      rotateEndTimer = millis();
      movement->dribbler->setSpeed(10);
      movement->rotateAroundBall(70, 180);
    }
    
  }else{
    debug->setTopLeds(50, 0, 0);
    movement->drive(0, 0, posData->x > 0 ? -90 : 90);
  }
}