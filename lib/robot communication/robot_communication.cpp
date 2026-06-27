
  #include "robot_communication.h"

  #define BT_TIMEOUT 2000

  void RobotCommunication::init()
  {
    bt->init(9600);
  }

  void RobotCommunication::update()
{
  if(millis() >= next_bt_send_time)
  {
    sendData();
    next_bt_send_time = millis() + 10;
  }

  int8_t res = receiveData();

  if(res == 1)
    last_bluetooth_receive_time = millis();

  this->com_data->rx._available = ((millis() - last_bluetooth_receive_time) < BT_TIMEOUT);
  if(!this->com_data->rx._available) {
    this->com_data->rx.status = Unavailable;
  }
}

void RobotCommunication::sendData()
{
  auto toByte = [](float data) -> uint8_t
  {
    if (roundf(data) == 0)
      data = 1;

    return (uint8_t)min(roundf(fabsf(data)), 255);
  };

  uint8_t start_byte = 1;

  if(posData->ball.xPos < 0)
    start_byte |= 2;
  if(data->rpiCam_data->ballPresent)
    start_byte |= 4;
  if(data->lightBarrier_data->ballCaptured)
    start_byte |= 8;
  if(posData->ownRobot.xPos < 0)
    start_byte |= 16;
  if(posData->ownRobot.xPos < 0)
    start_byte |= 32;
  if(posData->ownRobot.xPos < 0)
    start_byte |= 64;
  if(posData->ownRobot.xPos < 0)
    start_byte |= 128;

  this->bt->sendByte(start_byte);


  this->bt->sendByte(toByte(posData->ball.xPos));
  this->bt->sendByte(toByte(posData->ball.yPos));

  this->bt->sendByte(toByte(posData->ownRobot.xPos));
  this->bt->sendByte(toByte(posData->ownRobot.yPos));
  
  this->bt->sendByte(toByte(12));
  this->bt->sendByte(toByte(34));

  this->bt->sendByte(toByte(56));
  this->bt->sendByte(toByte(78));

  this->bt->sendByte(toByte(90));
  this->bt->sendByte(toByte(12));

  this->bt->sendByte(toByte(this->com_data->tx.status));
  
  this->bt->sendByte(0);
}

int8_t RobotCommunication::receiveData()
{
  while(bt->dataAvailable())
  {
    uint8_t buf = bt->receiveByte();

    if(buf == 0)
    {
      int8_t res = parseData(this->rx_data, this->com_data->rx);
      this->rx_data.clear();

      return res;
    }

    this->rx_data.push_back(buf);
  }

  return -1;
}

int8_t RobotCommunication::parseData(std::vector<uint8_t> &in, CommunicationData::RxData &out)
{
  if(this->com_data->rx.startTime == 0) {
    this->com_data->rx.startTime = millis();
  }
  if(in.size() != 12)
    return -1;

  uint8_t start_byte = in.at(0);

  int16_t data[11] = {0};

  for(int_fast8_t i=0; i<11; i++)
    data[i] = in.at(i+1);

  if(start_byte & 2)
    data[0] *= -1;

  if(start_byte & 16)
    data[2] *= -1;

  if(start_byte & 32)
    data[4] *= -1;

  if(start_byte & 64)
    data[6] *= -1;

  if(start_byte & 128)
    data[8] *= -1;

  out.ball_visible = start_byte&4;
  out.ball_captured = start_byte&8;
  out.ball_x_position = data[0];
  out.ball_y_position = data[1];
  out.robot_x_position = data[2];
  out.robot_y_position = data[3];
  out.enemy_1_x_position = data[4];
  out.enemy_1_y_position = data[5];
  out.enemy_2_x_position = data[6];
  out.enemy_2_y_position = data[7];
  out.enemy_3_x_position = data[8];
  out.enemy_3_y_position = data[9];

  out.status = data[10];
  posData->otherRobot.lastXPos = posData->otherRobot.xPos;
  posData->otherRobot.lastYPos = posData->otherRobot.yPos;
  posData->otherRobot.xPos = data[2];
  posData->otherRobot.yPos = data[3];
  posData->otherRobot.deltaX = posData->otherRobot.xPos - posData->otherRobot.lastXPos;
  posData->otherRobot.deltaY = posData->otherRobot.yPos - posData->otherRobot.lastYPos;

  this->com_data->rx.messageCounter++;
  return 1;
}