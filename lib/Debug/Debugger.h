#ifndef Debugger_H
#define Debugger_H

#include <Arduino.h>
#include <vector>
#include <variant>

#define MAX_DATA_AMOUNT 100.0f

enum class DataType {
  BOOL,
  INT,
  UINT,
  FLOAT,
  DOUBLE,
  STRING
};

struct FieldDefinition {
  String name;
  DataType type;
};

class Debugger {
public:
  Debugger(HardwareSerial& serial);
  void init(unsigned long baud = 9600);
  void defineSchema(const std::vector<FieldDefinition>& schema);
  void sendData(const std::vector<std::variant<bool, int, unsigned int, float, double, String, const char*>>& values);
  void readData();

private:
  HardwareSerial& _serial;
  std::vector<FieldDefinition> _schema;
  int baudRates[9] = {9600, 19200, 38400, 57600, 115200, 4800, 2400, 1200, 230400};
  bool startCond_active = false;
  int lastMessage = 0;
  unsigned int messageIndex = 0;  
};

#endif
