#ifndef robot_communication_struct_h
#define robot_communication_struct_h

#include <Arduino.h>

enum RobotStatus {
  Unavailable = 0,
  Idle = 1,
  Attacking = 2,
  Defending = 3,
};

class CommunicationData
{
  public:

    class RxData
    {
      public:
        friend class RobotCommunication;
        
        int messageCounter = 0;
        int startTime = 0;

        int8_t robot_x_position = 0;
        uint8_t robot_y_position = 0;
        
        int8_t enemy_1_x_position = 0;
        uint8_t enemy_1_y_position = 0;
        int8_t enemy_2_x_position = 0;
        uint8_t enemy_2_y_position = 0;
        int8_t enemy_3_x_position = 0;
        uint8_t enemy_3_y_position = 0;

        int8_t ball_x_position = 0;
        uint8_t ball_y_position = 0;
        bool ball_visible = 0;
        bool ball_captured = 0;
        
        uint8_t status = 0;
        bool _available = 0;
    } rx;

    class TxData
    {
      public:
        inline void setStatus(RobotStatus _status) { status =_status; };
        friend class RobotCommunication;
        uint8_t status = 0;

    } tx;
};

#endif