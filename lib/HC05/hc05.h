#ifndef _BLUETOOTH_H_
#define _BLUETOOTH_H_

#include <Arduino.h>
#include <string>
#include "io.h"

enum BluetoothRole
{
  role_slave = 0,
  role_master = 1,
  role_slave_loop = 2
};

enum ConnectMode
{
  cmode_fixed_address = 0,
  cmode_any_address = 1,
  cmode_slave_loop = 2
};

class HC05
{
  public:
    HC05(HardwareSerialIMXRT *Serial);
    void init(uint32_t serial_baudrate);
    template <typename t> inline void send(t data) { uart->print(data); }
    template <typename t> inline void sendln(t data) { uart->println(data); }
    template <typename t> inline void sendln(t data1, t data2) { uart->print(data1); uart->println(data2); }
    inline void sendByte(uint8_t data) { uart->write(data); };
    inline bool dataAvailable() { return uart->available(); };
    inline uint8_t receiveByte() { return uart->read(); };
    int8_t receiveString(std::string *output);
    void reset();
    void restoreDefaults();
    void setName(const char* name);
    void setRole(BluetoothRole role);
    void setClass(uint32_t device_class);
    void setPassword(const char* password);
    void setSerialParameters(uint32_t baudrate, uint8_t stop_bit, uint8_t parity);
    void setConnectMode(ConnectMode mode);
    void bind(const char* address);
  private:
    HardwareSerialIMXRT *uart;
    std::string rx_data;
};

#endif