#include "Debugger.h"

Debugger::Debugger(HardwareSerial& serial) : _serial(serial) {}

void Debugger::init(unsigned long baud) {
  for(int i = 0; i < 9; i++) {
    _serial.begin(baudRates[i]);
    _serial.println("AT+RENEW");
    delay(200);
    _serial.println("AT+RESET");
    delay(200);
    _serial.println("AT+BAUD4");
    delay(200);
    _serial.println("AT+RESET");
    delay(200);
    _serial.end();
  }

  _serial.begin(115200);

  delay(200);
  _serial.println("AT+NAMEHM-11");
  delay(200);
  _serial.println("AT+UUID0xABCD");
  delay(200);
  _serial.println("AT+CHAR0xAAAA");
  delay(200);
  _serial.println("AT+CLEAR"); 
  delay(200);
  _serial.println("AT+ERASE"); 
  delay(200);
  _serial.println("AT+RESET");
  delay(200);
  lastMessage = micros();
}

void Debugger::defineSchema(const std::vector<FieldDefinition>& schema) {
  _schema = schema;
}

void Debugger::sendData(const std::vector<std::variant<
  bool, int, unsigned int, float, double, String, const char*>>& values) {

  if(float(micros()) < lastMessage + 1000000.0 / MAX_DATA_AMOUNT) {
    return;
  }

  float amount = (micros() - lastMessage) / 1000000.0 * MAX_DATA_AMOUNT;

  for(int i = 0; i < amount; i++) {
    String message = "%";
    message += _schema[messageIndex].name + ":";
    std::visit([&message](const auto& value) {
      if constexpr (std::is_same_v<std::decay_t<decltype(value)>, String>) {
        message += value;
      } else if constexpr (std::is_same_v<std::decay_t<decltype(value)>, const char*>) {
        message += value;
      } else {
        message += String(value);
      }
    }, values[messageIndex]);
    message += '$';

    _serial.print(message);

    messageIndex++;
    if(messageIndex >= values.size()) {
      messageIndex = 0;
    }
  }

  lastMessage = micros();
}

void Debugger::readData() {
  if(_serial.available() > 0){
    char x = char(_serial.read());
    if(x == '$'){
      Serial.println("");
      startCond_active = false;
    }
    if(startCond_active){
      Serial.print(x);
    }
    if(x == '%'){
      startCond_active = true;
    }
  }
}
