#ifndef tactics_h
#define tactics_h

#include <Arduino.h>
#include "SensorManagment.h"
#include "Movement.h"
#include "robot_communication.h"
#include "debug.h"
#include "positionDetection.h"
#include "lidarAvoidance.h"

enum GameRole {
  neutral,
  attacker,
  defender
};

struct Drive_Data
{
  float turn;
  float direction;
  float speed;
};

class Tactics {
  public:
    Tactics(SensorManagment *managment, SensorData *data, PositionDetection *positionDetection, PositionData *posData, LidarAvoidanceData *LidarAvoidanceData, RobotCommunication *robotCommunication, CommunicationData *communicationData, Sensors *sensors, Movement *movement, Debug *debug);
    void standard(GameRole role = neutral, bool targetGoal = yellowGoal);
    void superTeam();
    void lightweight();
    void positionTest();
    
    void lineTest();
    void drive2PointTest();
    void technicalChallenge();
    void roleSwitch();
    void setRoles(GameRole role);
    
    GameRole ownRole = attacker;
    GameRole partnerRole = defender;

  private:
    void dynamicStayInField(float speed);
    void corner(int targetGoalAngle, int ownGoalAngle, int targetGoalDistance, int ownGoalDistance, bool targetGoalPresent, bool ownGoalPresent);
    void sneakAttack(int targetGoalAngle, int ownGoalAngle, int targetGoalDistance, int ownGoalDistance, bool targetGoalPresent, bool ownGoalPresent);
    int ballAproach(int targetGoalAngle, int ownGoalAngle, int targetGoalDistance, int ownGoalDistance, bool targetGoalPresent, bool ownGoalPresent, int maxSpeed = 100);
    void defendLuchse(int targetGoalAngle, int ownGoalAngle, int targetGoalDistance, int ownGoalDistance, bool targetGoalPresent, bool ownGoalPresent);

    Drive_Data follow_Line(bool Line_sensors_active[], float ball_angle,
                          int GoalAngle, int GoalDetected, float LinieWinkel, float Line_distance,
                          bool Line_Detected, float Last_Line_Angle, double ball_distance, bool Cam_SW, bool ball_present, int xRotation);
    
    int kickerTimer = 0;
    int kickerResetTimer = 0;
    int lineTimer = 0;
    int rotateEndTimer = 0;
    bool rotateActive = false;

    bool roleInitialised = false;

    PID xPid = PID(1, 0.1, 0.5, 100);
    PID yPid = PID(1, 0, 0, 100);

    PID pid1 = PID(1, 0, 0, 100);
    PID pid2 = PID(2.5, 0, 0, 100);

    PID ballDistancePid = PID(2.5, 0, 0.5, 1000, 10);
    PID ballDerivativeDistancPid = PID(0.2, 0, 0);

    uint32_t pid_timer = 0;
    float pid1_value = 0;
    float pid2_value = 0;

    SensorManagment *managment;
    SensorData *data;
    PositionData *posData;
    LidarAvoidanceData *lidarAvoidanceData;
    PositionDetection *positionDetection;
    Sensors *sensors;
    RobotCommunication *robotCommunication;
    CommunicationData *communicationData;
    Movement *movement;
    Debug *debug;
};

#endif