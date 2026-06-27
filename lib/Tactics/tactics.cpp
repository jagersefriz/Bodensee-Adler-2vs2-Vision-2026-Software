#include "tactics.h"
#include <vector.h>

int lastAngle = 0;

void Tactics::standard(GameRole role, bool targetGoal) {
  int targetGoalAngle, ownGoalAngle;
  int targetGoalDistance, ownGoalDistance;
  bool tagetGoalPresent, ownGoalPresent;
  if(targetGoal) {
    targetGoalAngle = data->rpiCam_data->yellowGoalAngle;
    ownGoalAngle = data->rpiCam_data->blueGoalAngle;
    targetGoalDistance = data->rpiCam_data->yellowGoalDistance;
    ownGoalDistance = data->rpiCam_data->blueGoalDistance;
    tagetGoalPresent = data->rpiCam_data->yellowGoalPresent;
    ownGoalPresent = data->rpiCam_data->blueGoalPresent;
  }else {
    targetGoalAngle = data->rpiCam_data->blueGoalAngle;
    ownGoalAngle = data->rpiCam_data->yellowGoalAngle;
    targetGoalDistance = data->rpiCam_data->blueGoalDistance;
    ownGoalDistance = data->rpiCam_data->yellowGoalDistance;
    tagetGoalPresent = data->rpiCam_data->blueGoalPresent;
    ownGoalPresent = data->rpiCam_data->yellowGoalPresent;
  }

  int angle = data->line_data->angle;

  if(data->switch_data->swi3) {
    if(data->switch_data->swi2) {
      double dx = 0 - posData->x;
      double dy = 220 - posData->y;

      targetGoalAngle = atan2(dx, dy) * 180.0 / M_PI;
    }else {
      targetGoalAngle += data->bno055_data->orientation.x;
    }
  }else {
    targetGoalAngle = 0;
  }

  switch (role) {
    case neutral: {
      if(!data->line_data->present) {
        lineTimer = millis();
        movement->dribbler->setSpeed(0);
        if(posData->y > 190 && abs(posData->x) > 40 && abs(posData->ball.xPos) > 40 && posData->ball.yPos > posData->y) {
          movement->dribbler->setSpeed(20);
          corner(targetGoalAngle, ownGoalAngle, targetGoalDistance, ownGoalDistance, tagetGoalPresent, ownGoalPresent);
        }else if(data->rpiCam_data->ballCaptured) {
          movement->drive(100, 0, targetGoalAngle, 50, true);
          if(positionDetection->isFacingGoal()) {

            kickerTimer++;
            if(kickerTimer > 20) {
              movement->shoot();
              kickerTimer = 0;
              kickerResetTimer = 0;
            }
          }
        }else if(!data->rpiCam_data->ballPresent) {
          movement->driveToPoint(100, 0, 110);

        }else {
          kickerResetTimer++;
          if(kickerResetTimer > 50) {
            kickerTimer = 0;
            kickerResetTimer = 0;
          }
          ballAproach(targetGoalAngle, ownGoalAngle, targetGoalDistance, ownGoalDistance, tagetGoalPresent, ownGoalPresent);
        }
      }else {
        if(millis() - lineTimer > 1000) { movement->drive(70, 0, targetGoalAngle); }
        else { movement->drive(70, angle, (posData->y > 190 && abs(posData->x) > 20 && posData->ball.yPos > posData->y) ? 0 : targetGoalAngle); }
        Serial.println("Line Detected");
      }
      break;
    }

    case attacker:

      break;

    case defender: {

      if(data->line_data->present) {
        if(data->rpiCam_data->backDistance < 30 && ((angle > -135 && angle < -45) || (angle < 135 && angle > 45))) {
          movement->drive(50, angle / 2, 0, 150, true);
        }else {
          movement->drive(50, angle, 0, 150, true);
        }

        Serial.println("Line Detected");
      }else if(!data->rpiCam_data->ballPresent && !communicationData->rx.ball_visible) {
        movement->driveToPoint(30, 0, 70);
        Serial.println("Ball not Present");
      }else if(abs(positionDetection->getAngleToObject(posData->ball)) > 90) {
        ballAproach(targetGoalAngle, ownGoalAngle, targetGoalDistance, ownGoalDistance, tagetGoalPresent, ownGoalPresent);
        Serial.println("Ball Aproach");
      }else if (abs(positionDetection->getAngleToObject(posData->ball)) < 20 && data->rpiCam_data->ballDistance < 50 && posData->y < 130 && abs(targetGoalAngle) < 10 && false) {
        movement->drive(100, positionDetection->getAngleToObject(posData->ball), targetGoalAngle, 50, true);
        if(data->lightBarrier_data->ballCaptured) {
          movement->shoot();
        }
      }else {
        float factor = 1.5F;
        if(float(posData->ball.yPos) / 1.5F > DEFENDER_MAX_Y) {
          factor = posData->ball.yPos / DEFENDER_MAX_Y;
        }else if(float(posData->ball.yPos) / 1.5F < DEFENDER_MIN_Y) {
          factor = posData->ball.yPos / DEFENDER_MIN_Y;
        }

        if(fabs((float(posData->ball.xPos) / factor) - posData->x) > 20 && posData->y < DEFENDER_MAX_Y) {
          movement->driveToPoint(100, float(posData->ball.xPos) / factor, posData->y, positionDetection->getAngleToObject(posData->ownGoal) + 180);
        }else {
          movement->driveToPoint(100, float(posData->ball.xPos) / factor, float(posData->ball.yPos) / factor, positionDetection->getAngleToObject(posData->ownGoal) + 180);
        }

      }
      break;
    }

    default:
      break;
  }
}

void Tactics::superTeam() {

}

void Tactics::lightweight() {

}

void Tactics::positionTest() {
  bool targetGoal = true;
  int targetGoalAngle, ownGoalAngle;
  int targetGoalDistance, ownGoalDistance;
  bool tagetGoalPresent, ownGoalPresent;
  if(targetGoal) {
    targetGoalAngle = data->rpiCam_data->yellowGoalAngle;
    ownGoalAngle = data->rpiCam_data->blueGoalAngle;
    targetGoalDistance = data->rpiCam_data->yellowGoalDistance;
    ownGoalDistance = data->rpiCam_data->blueGoalDistance;
    tagetGoalPresent = data->rpiCam_data->yellowGoalPresent;
    ownGoalPresent = data->rpiCam_data->blueGoalPresent;
  }else {
    targetGoalAngle = data->rpiCam_data->blueGoalAngle;
    ownGoalAngle = data->rpiCam_data->yellowGoalAngle;
    targetGoalDistance = data->rpiCam_data->blueGoalDistance;
    ownGoalDistance = data->rpiCam_data->yellowGoalDistance;
    tagetGoalPresent = data->rpiCam_data->blueGoalPresent;
    ownGoalPresent = data->rpiCam_data->yellowGoalPresent;
  }

  if(data->switch_data->swi3) {
    if(data->switch_data->swi2) {
      double dx = 0 - posData->x;
      double dy = 220 - posData->y;

      targetGoalAngle = atan2(dx, dy) * 180.0 / M_PI;
    }else {
      targetGoalAngle += data->bno055_data->orientation.x;
    }
  }else {
    targetGoalAngle = 0;
  }

  sneakAttack(targetGoalAngle, ownGoalAngle, targetGoalDistance, ownGoalDistance, tagetGoalPresent, ownGoalPresent);

}

void Tactics::technicalChallenge() {

}

int drive = 0;
bool active;
void Tactics::lineTest() {
  if(!data->line_data->present) {
    movement->drive(75, drive, 0);
    active = true;
  }else {
    movement->drive(50, data->line_data->angle, 0);
    if(active) {
      drive += 180 + random(-45, 45);
      if(drive > 180) {drive-=360;}
      else if(drive < -180) {drive+=360;}
    }
    active = false;
  }
}

int testState = 0;
void Tactics::drive2PointTest() {
  switch (testState) {
    case 0:
      movement->driveToPoint(100, posData->blTestPoint.xPos, posData->blTestPoint.yPos, 0);
      if(positionDetection->getDistanceToObject(posData->blTestPoint) < 10) {
        testState = 1;
        movement->stop(true);
        delay(5000);
      }
      break;
    case 1:
      movement->driveToPoint(100, posData->brTestPoint.xPos, posData->brTestPoint.yPos, 0);
      if(positionDetection->getDistanceToObject(posData->brTestPoint) < 10) {
        testState = 2;
        movement->stop(true);
        delay(5000);
      }
      break;
    case 2:
      movement->driveToPoint(100, posData->trTestPoint.xPos, posData->trTestPoint.yPos, 0);
      if(positionDetection->getDistanceToObject(posData->trTestPoint) < 10) {
        testState = 3;
        movement->stop(true);
        delay(5000);
      }
      break;
    case 3:
      movement->driveToPoint(100, posData->tlTestPoint.xPos, posData->tlTestPoint.yPos, 0);
      if(positionDetection->getDistanceToObject(posData->tlTestPoint) < 10) {
        testState = 0;
        movement->stop(true);
        delay(5000);
      }
      break;

    default:
      break;
  }
}

int ballCaptureDelay = 0;
int ballLooseDelay = 0;
bool minYBuffer = false;
int turnTimer = 0;
void Tactics::corner(int targetGoalAngle, int ownGoalAngle, int targetGoalDistance, int ownGoalDistance, bool targetGoalPresent, bool ownGoalPresent) {
  if(data->lightBarrier_data->ballCaptured) {
    ballCaptureDelay++;
  }else {
    ballLooseDelay++;
  }

  if(ballLooseDelay > 100) {
    ballCaptureDelay = 0;
    ballLooseDelay = 0;
  }

  if(posData->ownRobot.yPos > 210 && minYBuffer) {
    minYBuffer = false;
  }

  if(ballCaptureDelay < 15 && !data->lightBarrier_data->ballCaptured) {
    int maxSpeed = abs(ballDistancePid.calculatePID(0, positionDetection->getDistanceToObject(posData->ball)));

    maxSpeed = (maxSpeed > 100) ? 100 : maxSpeed;
    maxSpeed = (maxSpeed < 25) ? 25 : maxSpeed;
    ballAproach(0, ownGoalAngle, targetGoalDistance, ownGoalDistance, targetGoalPresent, ownGoalPresent, maxSpeed);
  }else if(ballCaptureDelay < 15) {
    if(turnTimer == 0) {turnTimer = millis();}
    movement->stop();
  }else if(posData->ownRobot.yPos > 205 && !minYBuffer && turnTimer + 500 < millis()) {
    movement->drive(25, 180, 0);
  }else if(turnTimer + 500 < millis()) {
    minYBuffer = true;
    movement->rotateAroundBall(60, targetGoalAngle);
    if(abs(positionDetection->getAngleToObject(posData->targetGoal) - data->bno055_data->orientation.x - 15) < 10) {
      movement->shoot();
      minYBuffer = false;
      turnTimer = 0;
    }
  }
}