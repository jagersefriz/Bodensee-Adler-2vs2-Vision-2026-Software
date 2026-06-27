#include "Movement.h"

Movement::Movement(IO *io, SensorData *data, PositionData *posData, LidarAvoidanceData *lidarAvoidanceData, Kicker *kicker, AT2308 *dribbler)
  : io(io),
    data(data),
    lidarAvoidanceData(lidarAvoidanceData),
    posData(posData),
    kicker(kicker),
    dribbler(dribbler),
    motors{
      Motor(io, MO1_DI1, MO1_DI2, MO1_DIO4, MO1_DIO3, MO1_AI1, 2433),
      Motor(io, MO2_DI1, MO2_DI2, MO2_DIO4, MO2_DIO3, MO2_AI1, 2433),
      Motor(io, MO3_DI1, MO3_DI2, MO3_DIO4, MO3_DIO3, MO3_AI1, 2433),
      Motor(io, MO4_DI1, MO4_DI2, MO4_DIO4, MO4_DIO3, MO4_AI1, 2433)
    },
    pid(),
    dribblerPID(0.9, 0, 20)
  {
}


void Movement::init() {
  io->digitalWrite(VMOT_EN, HIGH);
  io->digitalWrite(V_Dribbler_1_EN, LOW);
  io->digitalWrite(Motor_ADC_CS, HIGH);
  for(int i = 0; i < 4; i++) {
    motors[i].init();
  }
  pid.begin(data);
  kicker->init();
  dribbler->init();
}

void Movement::shoot() {
  kicker->shoot();
}
void Movement::setMotorSpeed(Motor motor, int speed) {
  motor.setSpeed(speed);
}

bool error_exceeds_45(double a, double b, int maxError) {
  double error = fmod(a - b + 180.0, 360.0);
  if (error < 0) error += 360.0;
  error -= 180.0;
  return fabs(error) > maxError;
}

int lastUpdate;
float slewTargetDegree = 0;
void Movement::drive(int speed, int driveDegree, float targetDegree, int maxSlewRate, bool enableSlewRate, int maxError, bool useDribblerPid) {
  driveAngle = driveDegree;
  driveSpeed = speed;

  if(lidarAvoidanceData->lineAssistance) {max(driveSpeed, MAX_LINE_ASSISTANCE_SPEED);}

  if(driveDegree > 180) {driveDegree -= 360;}
  else if(driveDegree < -180) {driveDegree += 360;}
  if(targetDegree > 180) {targetDegree -= 360;}
  else if(targetDegree < -180) {targetDegree += 360;}

  int motorSpeed[4];


  motorSpeed[0] = float(speed) * sinf((PI / 180.0) * float(driveDegree - 45));
  motorSpeed[1] = float(speed) * sinf((PI / 180.0) * float(driveDegree - 135));
  motorSpeed[2] = float(speed) * sinf((PI / 180.0) * float(driveDegree + 135));
  motorSpeed[3] = float(speed) * sinf((PI / 180.0) * float(driveDegree + 45));
  for(int i = 0; i < 4; i++) {
  }

  int Pid;
  if(enableSlewRate && !error_exceeds_45(targetDegree, data->bno055_data->orientation.x, maxError)) {
    if(millis() - lastUpdate >= 100) {
      lastUpdate = millis();
      float delta = targetDegree - data->bno055_data->orientation.x;
      float slewRate = float(maxSlewRate) / 10.0;
      if(abs(delta) > slewRate) {
        delta = (delta > 0) ? slewRate : -slewRate;
      }
      slewTargetDegree = data->bno055_data->orientation.x + int(delta);
    }

    Pid = pid.calculatePID(slewTargetDegree, data->bno055_data->orientation.x);
    
  }else {
    if(useDribblerPid) {
      Pid = dribblerPID.calculatePID(targetDegree, data->bno055_data->orientation.x);
    }else {
      Pid = pid.calculatePID(targetDegree, data->bno055_data->orientation.x);
    }
  }

  float maxSpeed = 0;
  for(int i = 0; i < 4; i++) {
    if(abs(motorSpeed[i] + Pid) > maxSpeed) {
      maxSpeed = abs(motorSpeed[i]);
    }
  }

  if(maxSpeed > 100) {
    float multiplier = (100.0 - abs(Pid)) / (maxSpeed - abs(Pid));
    for(int i = 0; i < 4; i++) {
      motorSpeed[i] *= multiplier;
    }
  }

  for(int i = 0; i < 4; i++) {
    motorSpeed[i] += Pid;
    motors[i].setSpeed(motorSpeed[i]);
  }
}

bool Movement::driveToPoint(int speed, int x, int y, float targetDegree = 0, int maxSlewRate = 255, bool enableSlewRate = false, int maxError = 135) {
  int x_diff = x - posData->x;
  int y_diff = y - posData->y;

  float angle = degrees(atan2f((float)x_diff, (float)y_diff));
  angle -= data->bno055_data->orientation.x;

  float distance = sqrt(x_diff * x_diff + y_diff * y_diff);

  int maxSpeed = abs(driveToPointPID.calculatePID(0, distance));
  maxSpeed = (maxSpeed > 100) ? 100 : maxSpeed;

  if(speed > maxSpeed) {
    speed = maxSpeed;
  }

  speed = (speed < 15) ? 15 : speed;
  if(abs(x_diff) < 3 && abs(y_diff) < 3) {
    this->stop(true);
    return true;
  }else {
    this->drive(speed, angle, targetDegree, maxSlewRate, enableSlewRate, maxError);
    return false;
  }
}

bool Movement::driveToPoint(int speed, Object target, float targetDegree = 0, int maxSlewRate = 255, bool enableSlewRate = false, int maxError = 135) {
  return this->driveToPoint(speed, target.xPos, target.yPos, targetDegree, maxSlewRate, enableSlewRate, maxError);
}

void Movement::testPID() {
  int Pid;
  int motorSpeed[4];
  
  Pid = pid.calculatePID(0, data->bno055_data->orientation.x);

  for(int i = 0; i < 4; i++) {
    motorSpeed[i] = Pid;
    motors[i].setSpeed(motorSpeed[i]);
  }
}

void Movement::stop(bool brake) {
  for(int i = 0; i < 4; i++) {
    motors[i].setSpeed(0);
    if(brake) {
      motors[i].setStop(true);
    }
  }
}


int Movement::getDriveDirection() {
  return driveAngle;
}

int Movement::getDriveSpeed() {
  return driveSpeed;
}


double angularDifference(double a, double b) {
  double diff = std::fmod(a - b + 180.0, 360.0);
  if (diff < 0) {diff += 360.0;}
  return diff - 180.0;
};

void Movement::rotateAroundBall(float speed, RotationDirection direction) {
  int dir = (direction == RotationDirection::clockwise) ? 1 : -1;
  drive(speed, 90 * dir, data->rpiCam_data->ballAngle + data->bno055_data->orientation.x);
}

void Movement::rotateAroundBall(float speed, float targetDegree) {
  float delta = 0.0f;
  if(abs(data->bno055_data->orientation.x - slewTargetDegree) < 20) { 
    delta = targetDegree - data->bno055_data->orientation.x;
    if(delta > 180.0f) {delta -= 360.0f;}
    if(delta < -180.0f) {delta += 360.0f;}

    float slewRate = float(speed) * (float(millis() - lastUpdate)) / 1000.0f;
    if(fabs(delta) > slewRate) {
      delta = (delta > 0) ? slewRate : -slewRate;
    }
    slewTargetDegree += float(delta);
    if(slewTargetDegree > 180.0f) {slewTargetDegree -= 360.0f;}
    if(slewTargetDegree < -180.0f) {slewTargetDegree += 360.0f;}
    lastUpdate = millis();
  }else {
    slewTargetDegree = data->bno055_data->orientation.x;
  }
  
  if(fabs(angularDifference(data->bno055_data->orientation.x, targetDegree)) > 5) {
    drive(0, 0, slewTargetDegree, 255, false, 135, true);
  }
}