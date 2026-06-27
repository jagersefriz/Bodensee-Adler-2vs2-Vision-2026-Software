#ifndef TEENSY_CODE_ROBOT_COMMUNICATION_H
#define TEENSY_CODE_ROBOT_COMMUNICATION_H

#include <Arduino.h>
#include "hc05.h"
#include "SensorManagment.h"
#include "positionDetection.h"
#include "robot_communication_struct.h"

class RobotCommunication
{
  public:
    RobotCommunication(SensorData *data, PositionData *posData, HC05 *bt, CommunicationData *com_data) : data(data), posData(posData), bt(bt), com_data(com_data) {};
    void init();
    void update();
    void sendData();
    int8_t receiveData();
  private:
    int8_t parseData(std::vector<uint8_t> &in, CommunicationData::RxData &out);
    
    SensorData *data;
    PositionData *posData;
    HC05 *bt;
    CommunicationData *com_data;
    
    std::vector<uint8_t> rx_data;
    uint32_t next_bt_send_time = 0;
    uint32_t last_bluetooth_receive_time = 0;
};

#endif
