#ifndef mcf8316c_q1_h
#define mcf8316c_q1_h

#include <Arduino.h>
#include <Wire.h>
#include "io.h"

struct EEPROMConfig {
  uint32_t isdConfig;
  uint32_t reverseDriveConfig;
  uint32_t motorStartup1;
  uint32_t motorStartup2;
  uint32_t closedLoop1;
  uint32_t closedLoop2;
  uint32_t closedLoop3;
  uint32_t closedLoop4;
};

enum class GateDriverFault : uint8_t {
  DRIVER_FAULT,
  BUCK_FAULT,
  OCP,
  OVP,
  OT,
  OTW,
  OTS,
  OCP_HC,
  OCP_LC,
  OCP_HB,
  OCP_LB,
  OCP_HA,
  OCP_LA,
  OTP_ERR,
  BUCK_OCP,
  BUCK_UV,
  VCP_UV
};

enum class ControllerFault : uint8_t {
  CONTROLLER_FAULT,
  IPD_FREQ_FAULT,
  IPD_T1_FAULT,
  IPD_T2_FAULT,
  BUS_CURRENT_LIMIT_STATUS,
  MPET_IPD_FAULT,
  MPET_BEMF_FAULT,
  ABN_SPEED,
  ABN_BEMF,
  NO_MTR,
  MTR_LCK,
  LOCK_LIMIT,
  HW_LOCK_LIMIT,
  DCBUS_UNDER_VOLTAGE,
  DCBUS_OVER_VOLTAGE,
  SPEED_LOOP_SATURATION,
  CURRENT_LOOP_SATURATION,
  WATCHDOG_FAULT
};

class MCF8316C_Q1 {
  public:
    MCF8316C_Q1(IO *io, digitalWritePins enablePin, digitalWritePins brakePin, TwoWire *i2c = &Wire, uint8_t device_address = 0x01);

    void init();


    void enable();
    void disable();

    bool isFaulty();
    void brake(bool brake);

    uint32_t readRegister(uint16_t reg);
    bool writeRegister(uint16_t reg, uint32_t value);
    bool writeRegister64(uint16_t reg, uint32_t value1, uint32_t value2);

    void triggerEEPROMRead();

    EEPROMConfig readEEPROMConfig();

    void dumpRegisters(uint16_t start, uint16_t end);

    uint32_t getGateDriverFaultStatus();
    uint32_t getControllerFaultStatus();
    uint32_t getAlgoStatus();

    bool ping();

    bool setSpeed(float speed);
    bool setRawSpeed(uint16_t raw);
    float getSpeed() const;

    bool clearFaults();
    bool saveToEEPROM();

    void printFaults(Stream &out = Serial);
    void dumpRegisters(uint16_t start, uint16_t end, Stream &out = Serial);
    void dumpEEPROM(Stream &out = Serial);

    bool loadRecommendedDefaults();
    bool runMPET(uint32_t timeoutMs);
    bool runMPETAndSaveToEEPROM(uint32_t timeoutMs);
    bool runMPETOnly(uint32_t timeoutMs);

  private:
    IO *io;
    digitalWritePins enablePin;
    digitalWritePins brakePin;
    TwoWire *i2c;
    uint8_t device_address;

    uint32_t buildReadControlWord(uint16_t addr);
    uint32_t buildWriteControlWord(uint16_t addr);

    uint16_t lastSpeedCommand = 0;

    static bool bit_Set(uint32_t value, uint8_t bit);
    void printGateFault(uint32_t value, uint8_t bit, const char *name, Stream &out);
    void printControllerFault(uint32_t value, uint8_t bit, const char *name, Stream &out);

    uint32_t ISD_CONFIG();
    uint32_t REV_DRIVE_CONFIG();
    uint32_t MOTOR_STARTUP1();
    uint32_t MOTOR_STARTUP2();
    uint32_t CLOSED_LOOP1();
    uint32_t CLOSED_LOOP2();
    uint32_t CLOSED_LOOP3();
    uint32_t CLOSED_LOOP4();
    uint32_t FAULT_CONFIG1();
    uint32_t FAULT_CONFIG2();
    uint32_t REF_PROFILES1();
    uint32_t REF_PROFILES2();
    uint32_t REF_PROFILES3();
    uint32_t REF_PROFILES4();
    uint32_t REF_PROFILES5();
    uint32_t REF_PROFILES6();
    uint32_t INT_ALGO_1();
    uint32_t INT_ALGO_2();
    uint32_t PIN_CONFIG();
    uint32_t DEVICE_CONFIG1();
    uint32_t DEVICE_CONFIG2();
    uint32_t PERI_CONFIG1();
    uint32_t GD_CONFIG1();
    uint32_t GD_CONFIG2();

};

#endif