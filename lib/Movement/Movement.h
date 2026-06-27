#ifndef _Movement_h
#define _Movement_h

#include <Arduino.h>
#include "brushlessMotor.h"
#include "SensorManagment.h"
#include "pid.h"
#include "settings.h"
#include "io.h"
#include "kicker.h"
#include "positionDetection.h"
#include "at2308.h"
#include "positionDetection.h"
#include "lidarAvoidance.h"

enum RotationDirection  {
  clockwise = 0,
  counterClockwise = 1
};

class Movement
{ 
  public:
    Motor motors[4];
    AT2308 *dribbler;
    PID pid;
    PID dribblerPID;
  
    Movement(IO *io, SensorData *data, PositionData *posData, LidarAvoidanceData *lidarAvoidanceData, Kicker *kicker, AT2308 *dribbler);
    void setMotorSpeed(Motor motor, int speed);
    void drive(int speed, int driveDegree, float targetDegree = 0, int maxSlewRate = 255, bool enableSlewRate = false, int maxError = 135, bool useDribblerPid = false);
    bool driveToPoint(int speed, int x, int y, float targetDegree = 0, int maxSlewRate = 255, bool enableSlewRate = false, int maxError = 135);
    bool driveToPoint(int speed, Object target, float targetDegree = 0, int maxSlewRate = 255, bool enableSlewRate = false, int maxError = 135);
    void rotateAroundBall(float speed, RotationDirection direction);
    void rotateAroundBall(float speed, float targetDegree);
    void dynamicStayInField(float speed);
    int getDriveDirection();
    int getDriveSpeed();
    void testPID();
    void stop(bool brake = false);
    void init();

    void shoot();
  private:
    int driveAngle = 0;
    int driveSpeed = 0;
    LidarAvoidanceData *lidarAvoidanceData;
    SensorData *data;
    PositionData *posData;
    IO *io;
    Kicker *kicker;
    PID driveToPointPID = PID(2, 0.00002, 0.2, 100000);
};

#endif