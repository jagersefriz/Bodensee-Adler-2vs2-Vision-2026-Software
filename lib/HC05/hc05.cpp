#include "hc05.h"

HC05::HC05(HardwareSerialIMXRT *Serial)
{
  this->uart = Serial;
}

void HC05::init(uint32_t serial_baudrate)
{
  uart->begin(serial_baudrate);
  uart->flush();
  uart->clear();
  pinMode(BT2_EN, OUTPUT);
  digitalWrite(BT2_EN, HIGH);
  pinMode(BT_State, OUTPUT);
  digitalWrite(BT_State, LOW);
}

int8_t HC05::receiveString(std::string *output)
{
  while(uart->available())
  {
    char buffer = uart->read();
    if(buffer == '\n')
    {
      *output = rx_data;
      rx_data.clear();
      return 1;
    }
    rx_data.push_back(buffer);
  }
  return -1;
}

void HC05::reset()
{
  uart->print("AT+RESET");
}

void HC05::restoreDefaults()
{
  uart->print("AT+ORGL");
}

void HC05::setName(const char* name)
{
  uart->print("AT+NAME=");
  uart->print(name);
}

void HC05::setRole(BluetoothRole role)
{
  uart->print("AT+ROLE=");
  uart->print(role);
}

void HC05::setClass(uint32_t device_class)
{
  uart->print("AT+CLASS=");
  uart->print(device_class);
}

void HC05::setPassword(const char* password)
{
  uart->print("AT+PSWD=");
  uart->print(password);
}

void HC05::setSerialParameters(uint32_t baudrate, uint8_t stop_bit, uint8_t parity)
{
  uart->print("AT+UART=");
  uart->print(baudrate);
  uart->print(",");
  uart->print(stop_bit);
  uart->print(",");
  uart->print(parity);
  uart->print("\n");
}

void HC05::setConnectMode(ConnectMode mode)
{
  uart->print("AT+CMODE=");
  uart->print(mode);
}

void HC05::bind(const char* address)
{
  uart->print("AT+BIND=");
  uart->print(address);
}