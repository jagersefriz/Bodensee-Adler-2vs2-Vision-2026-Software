#include "mcf8316c-q1.h"

MCF8316C_Q1::MCF8316C_Q1(IO *io, digitalWritePins enablePin, digitalWritePins brakePin, TwoWire *i2c , uint8_t device_address) {
  this->io = io;
  this->enablePin = enablePin;
  this->brakePin = brakePin;
  this->i2c = i2c;
  this->device_address = device_address;
}

void MCF8316C_Q1::init() {
  disable();
  delay(500);
  enable();
  brake(false);
  delay(500);
  loadRecommendedDefaults();
  delay(500);
  clearFaults();
  delay(500);
  triggerEEPROMRead();

  delay(500);
}

bool MCF8316C_Q1::writeRegister64(uint16_t reg, uint32_t value1, uint32_t value2)
{
    uint32_t ctrl =
        (0UL << 23) |        // write
        (0UL << 22) |        // CRC disabled
        (2UL << 20) |        // DLEN = 10b = 64-bit
        (reg & 0x0FFF);

    i2c->beginTransmission(device_address);

    i2c->write((ctrl >> 16) & 0xFF);
    i2c->write((ctrl >> 8) & 0xFF);
    i2c->write(ctrl & 0xFF);

    // First 32-bit register, LSB first
    i2c->write(value1 & 0xFF);
    i2c->write((value1 >> 8) & 0xFF);
    i2c->write((value1 >> 16) & 0xFF);
    i2c->write((value1 >> 24) & 0xFF);

    // Second 32-bit register, LSB first
    i2c->write(value2 & 0xFF);
    i2c->write((value2 >> 8) & 0xFF);
    i2c->write((value2 >> 16) & 0xFF);
    i2c->write((value2 >> 24) & 0xFF);

    return i2c->endTransmission(true) == 0;
}

bool MCF8316C_Q1::ping()
{
    i2c->beginTransmission(device_address);
    return i2c->endTransmission(true) == 0;
}

void MCF8316C_Q1::enable()
{
    io->digitalWrite(enablePin, HIGH);
}

void MCF8316C_Q1::disable()
{
    setSpeed(0);
    delay(20);
    io->digitalWrite(enablePin, LOW);
}

bool MCF8316C_Q1::setSpeed(float percent)
{
    // Clamp input
    if (percent < 0.0f)
        percent = 0.0f;

    if (percent > 100.0f)
        percent = 100.0f;

    uint16_t speed =
        (uint16_t)((percent / 100.0f) * 32767.0f);

    lastSpeedCommand = speed;

    uint32_t cmd =
        (1UL << 31) |                 // OVERRIDE
        ((uint32_t)speed << 16);      // DIGITAL_SPEED_CTRL

    return writeRegister(0xEC, cmd);
}

bool MCF8316C_Q1::runMPETOnly(uint32_t timeoutMs)
{
    setSpeed(0);
    delay(1500);

    clearFaults();
    delay(200);

    // Use your known-good baseline first
    loadRecommendedDefaults();
    delay(200);

    clearFaults();
    delay(200);

    // ALGO_DEBUG2 @ 0xEE:
    // bit5 MPET_CMD
    // bit4 MPET_R
    // bit3 MPET_L
    // bit2 MPET_KE
    // bit1 MPET_MECH
    // bit0 MPET_WRITE_SHADOW
    //
    // Start with R/L/KE only + write shadow.
    // Avoid MPET_MECH first because it is more aggressive.
    uint32_t cmd =
        (1UL << 5) |   // MPET_CMD
        (1UL << 4) |   // MPET_R
        (1UL << 3) |   // MPET_L
        (1UL << 2);   // MPET_KE

    if (!writeRegister(0xEE, cmd)) {
        return false;
    }

    uint32_t start = millis();

    while (millis() - start < timeoutMs)
    {
        uint32_t e0 = readRegister(0xE0);
        uint32_t e2 = readRegister(0xE2);
        uint32_t e4 = readRegister(0xE4);
        uint32_t e6 = readRegister(0xE6);
        uint32_t e8 = readRegister(0xE8);

        Serial.print("E0=0x"); Serial.print(e0, HEX);
        Serial.print(" E2=0x"); Serial.print(e2, HEX);
        Serial.print(" E4=0x"); Serial.print(e4, HEX);
        Serial.print(" E6=0x"); Serial.print(e6, HEX);
        Serial.print(" E8=0x"); Serial.println(e8, HEX);

        if (e0 || e2) {
            printFaults();
            return false;
        }

        // MPET activity/completion usually changes E6/E8/shadow values.
        // Wait until E4 returns to idle-ish state after activity.
        if (e6 != 0 && (e4 & 0xFFFF) == 0x0004) {
            return true;
        }

        delay(500);
    }

    return false;
}

float MCF8316C_Q1::getSpeed() const
{
    return (float)((lastSpeedCommand * 100UL) / 32767UL);
}

bool MCF8316C_Q1::clearFaults()
{
    return writeRegister(0xEA, 0x30000000);
}

uint32_t MCF8316C_Q1::getGateDriverFaultStatus()
{
    return readRegister(0xE0);
}

uint32_t MCF8316C_Q1::getControllerFaultStatus()
{
    return readRegister(0xE2);
}

uint32_t MCF8316C_Q1::getAlgoStatus()
{
    return readRegister(0xE4);
}

bool MCF8316C_Q1::isFaulty()
{
    return getGateDriverFaultStatus() != 0 || getControllerFaultStatus() != 0;
}

bool MCF8316C_Q1::loadRecommendedDefaults()
{
    bool ok = true;

    /*ok &= writeRegister64(0x80, ISD_CONFIG(), REV_DRIVE_CONFIG());
    ok &= writeRegister64(0x84, MOTOR_STARTUP1(), MOTOR_STARTUP2());
    ok &= writeRegister64(0x88, CLOSED_LOOP1(), CLOSED_LOOP2());
    ok &= writeRegister64(0x8C, CLOSED_LOOP3(), CLOSED_LOOP4());
    ok &= writeRegister64(0x90, FAULT_CONFIG1(), FAULT_CONFIG2());
    ok &= writeRegister64(0x94, REF_PROFILES1(), REF_PROFILES2());
    ok &= writeRegister64(0x98, REF_PROFILES3(), REF_PROFILES4());
    ok &= writeRegister64(0x9C, REF_PROFILES5(), REF_PROFILES6());
    ok &= writeRegister64(0xA0, INT_ALGO_1(), INT_ALGO_2());
    ok &= writeRegister64(0xA4, PIN_CONFIG(), DEVICE_CONFIG1());
    ok &= writeRegister64(0xA8, DEVICE_CONFIG2(), PERI_CONFIG1());
    ok &= writeRegister64(0xAC, GD_CONFIG1(), GD_CONFIG2());*/

    ok &= writeRegister64(0x80, ISD_CONFIG(), REV_DRIVE_CONFIG());
    ok &= writeRegister64(0x84, MOTOR_STARTUP1(), MOTOR_STARTUP2());
    ok &= writeRegister64(0x88, CLOSED_LOOP1(), CLOSED_LOOP2());
    ok &= writeRegister64(0x8C, CLOSED_LOOP3(), CLOSED_LOOP4());
    ok &= writeRegister64(0x90, FAULT_CONFIG1(), FAULT_CONFIG2());
    ok &= writeRegister64(0x94, REF_PROFILES1(), REF_PROFILES2());
    ok &= writeRegister64(0x98, REF_PROFILES3(), REF_PROFILES4());
    ok &= writeRegister64(0x9C, REF_PROFILES5(), REF_PROFILES6());
    ok &= writeRegister64(0xA0, INT_ALGO_1(), INT_ALGO_2());
    ok &= writeRegister64(0xA4, PIN_CONFIG(), DEVICE_CONFIG1());
    ok &= writeRegister64(0xA8, DEVICE_CONFIG2(), PERI_CONFIG1());
    ok &= writeRegister64(0xAC, GD_CONFIG1(), GD_CONFIG2());

    return ok;
}

bool MCF8316C_Q1::setRawSpeed(uint16_t raw)
{
    if (raw > 0x7FFF) raw = 0x7FFF;

    lastSpeedCommand = raw;

    uint32_t cmd =
        (1UL << 31) |
        ((uint32_t)raw << 16);

    return writeRegister(0xEC, cmd);
}

bool MCF8316C_Q1::saveToEEPROM()
{
  setSpeed(0);
  delay(500);

  clearFaults();
  delay(20);

  if (!writeRegister(0xEA, 0x8A500000)) {
      return false;
  }

  delay(750);

  uint32_t algoCtrl = readRegister(0xEA);
  return algoCtrl == 0x00000000;
}

void MCF8316C_Q1::brake(bool brake) {
  if (brake) {
    io->digitalWrite(brakePin, HIGH);
  } else {
    io->digitalWrite(brakePin, LOW);
  }
}

uint32_t MCF8316C_Q1::buildReadControlWord(uint16_t addr)
{
    return (1UL << 23) |        // read
           (0UL << 22) |        // CRC disabled
           (1UL << 20) |        // 32-bit read
           (addr & 0x0FFF);
}

uint32_t MCF8316C_Q1::buildWriteControlWord(uint16_t addr)
{
    return (0UL << 23) |        // write
           (0UL << 22) |        // CRC disabled
           (1UL << 20) |        // 32-bit
           (addr & 0x0FFF);
}

bool MCF8316C_Q1::writeRegister(uint16_t reg, uint32_t value)
{
    uint32_t ctrl = buildWriteControlWord(reg);

    i2c->beginTransmission(device_address);

    i2c->write((ctrl >> 16) & 0xFF);
    i2c->write((ctrl >> 8) & 0xFF);
    i2c->write(ctrl & 0xFF);

    // data bytes are LSB first
    i2c->write(value & 0xFF);
    i2c->write((value >> 8) & 0xFF);
    i2c->write((value >> 16) & 0xFF);
    i2c->write((value >> 24) & 0xFF);

    int err = i2c->endTransmission(true);
    return err == 0;
}

uint32_t MCF8316C_Q1::readRegister(uint16_t addr) {
  uint32_t ctrl = buildReadControlWord(addr);

  i2c->beginTransmission(device_address);

  i2c->write((ctrl >> 16) & 0xFF);
  i2c->write((ctrl >> 8) & 0xFF);
  i2c->write(ctrl & 0xFF);

  if (i2c->endTransmission(false) != 0) {
    return 0;
  }

  int n = i2c->requestFrom(device_address, (uint8_t)4);

  if (n != 4) {
    return 0;
  }

  // Device returns LSB first
  uint32_t value =
    ((uint32_t)i2c->read()) |
    ((uint32_t)i2c->read() << 8) |
    ((uint32_t)i2c->read() << 16) |
    ((uint32_t)i2c->read() << 24);

  return value;
}

void MCF8316C_Q1::triggerEEPROMRead() {
  i2c->beginTransmission(device_address);

  i2c->write(0x00);
  i2c->write(0xEA);

  i2c->write(0x40);
  i2c->write(0x00);
  i2c->write(0x00);
  i2c->write(0x00);

  i2c->endTransmission(true);

  delay(150);
}

EEPROMConfig MCF8316C_Q1::readEEPROMConfig()
{
  triggerEEPROMRead();

  EEPROMConfig cfg;

  cfg.isdConfig         = readRegister(0x80);
  cfg.reverseDriveConfig= readRegister(0x82);
  cfg.motorStartup1     = readRegister(0x84);
  cfg.motorStartup2     = readRegister(0x86);
  cfg.closedLoop1       = readRegister(0x88);
  cfg.closedLoop2       = readRegister(0x8A);
  cfg.closedLoop3       = readRegister(0x8C);
  cfg.closedLoop4       = readRegister(0x8E);

  return cfg;
}

void MCF8316C_Q1::dumpRegisters(uint16_t start, uint16_t end)
{
    for(uint16_t reg = start; reg <= end; reg += 2)
    {
        Serial.print("0x");
        Serial.print(reg, HEX);
        Serial.print(" = 0x");
        Serial.println(readRegister(reg), HEX);
    }
}

bool MCF8316C_Q1::bit_Set(uint32_t value, uint8_t bit)
{
    return (value & (1UL << bit)) != 0;
}

void MCF8316C_Q1::printGateFault(uint32_t value, uint8_t bit, const char *name, Stream &out)
{
    if (bit_Set(value, bit)) {
        out.print("GATE: ");
        out.println(name);
    }
}

void MCF8316C_Q1::printControllerFault(uint32_t value, uint8_t bit, const char *name, Stream &out)
{
    if (bit_Set(value, bit)) {
        out.print("CTRL: ");
        out.println(name);
    }
}

bool MCF8316C_Q1::runMPET(uint32_t timeoutMs)
{
    setSpeed(0);
    delay(1000);

    clearFaults();
    delay(100);

    loadRecommendedDefaults();
    delay(100);

    clearFaults();
    delay(100);

    // ALGO_DEBUG2:
    // bit5 MPET_CMD
    // bit4 MPET_R
    // bit3 MPET_L
    // bit2 MPET_KE
    // bit1 MPET_MECH
    // bit0 MPET_WRITE_SHADOW
    if (!writeRegister(0xEE, 0x0000003F)) {
        return false;
    }

    uint32_t start = millis();

    while (millis() - start < timeoutMs) {
        uint32_t e0 = readRegister(0xE0);
        uint32_t e2 = readRegister(0xE2);
        uint32_t e4 = readRegister(0xE4);
        uint32_t e6 = readRegister(0xE6);
        uint32_t e8 = readRegister(0xE8);

        Serial.print("E4=0x"); Serial.print(e4, HEX);
        Serial.print(" E6=0x"); Serial.print(e6, HEX);
        Serial.print(" E8=0x"); Serial.println(e8, HEX);

        if (e0 || e2) {
            printFaults();
            return false;
        }

        if (e8 != 0 || e4 != 0x00000004) {
            return true;
        }

        delay(500);
    }

    return false;
}
bool MCF8316C_Q1::runMPETAndSaveToEEPROM(uint32_t timeoutMs)
{
    if (!runMPET(timeoutMs)) {
        return false;
    }

    setSpeed(0);
    delay(1000);

    return saveToEEPROM();
}

void MCF8316C_Q1::printFaults(Stream &out)
{
    uint32_t g = getGateDriverFaultStatus();
    uint32_t c = getControllerFaultStatus();

    if (g == 0 && c == 0) {
        out.println("No faults");
        return;
    }

    printGateFault(g, 31, "DRIVER_FAULT", out);
    printGateFault(g, 30, "BUCK_FLT", out);
    printGateFault(g, 28, "OCP", out);
    printGateFault(g, 26, "OVP", out);
    printGateFault(g, 25, "OT", out);
    printGateFault(g, 23, "OTW", out);
    printGateFault(g, 22, "OTS", out);
    printGateFault(g, 21, "OCP_HC", out);
    printGateFault(g, 20, "OCP_LC", out);
    printGateFault(g, 19, "OCP_HB", out);
    printGateFault(g, 18, "OCP_LB", out);
    printGateFault(g, 17, "OCP_HA", out);
    printGateFault(g, 16, "OCP_LA", out);
    printGateFault(g, 14, "OTP_ERR", out);
    printGateFault(g, 13, "BUCK_OCP", out);
    printGateFault(g, 12, "BUCK_UV", out);
    printGateFault(g, 11, "VCP_UV", out);

    printControllerFault(c, 31, "CONTROLLER_FAULT", out);
    printControllerFault(c, 29, "IPD_FREQ_FAULT", out);
    printControllerFault(c, 28, "IPD_T1_FAULT", out);
    printControllerFault(c, 27, "IPD_T2_FAULT", out);
    printControllerFault(c, 26, "BUS_CURRENT_LIMIT_STATUS", out);
    printControllerFault(c, 25, "MPET_IPD_FAULT", out);
    printControllerFault(c, 24, "MPET_BEMF_FAULT", out);
    printControllerFault(c, 23, "ABN_SPEED", out);
    printControllerFault(c, 22, "ABN_BEMF", out);
    printControllerFault(c, 21, "NO_MTR", out);
    printControllerFault(c, 20, "MTR_LCK", out);
    printControllerFault(c, 19, "LOCK_LIMIT", out);
    printControllerFault(c, 18, "HW_LOCK_LIMIT", out);
    printControllerFault(c, 17, "DCBUS_UNDER_VOLTAGE", out);
    printControllerFault(c, 16, "DCBUS_OVER_VOLTAGE", out);
    printControllerFault(c, 15, "SPEED_LOOP_SATURATION", out);
    printControllerFault(c, 14, "CURRENT_LOOP_SATURATION", out);
    printControllerFault(c, 3,  "WATCHDOG_FAULT", out);
}

void MCF8316C_Q1::dumpRegisters(uint16_t start, uint16_t end, Stream &out)
{
    for (uint16_t reg = start; reg <= end; reg += 2) {
        out.print("0x");
        out.print(reg, HEX);
        out.print(" = 0x");
        out.println(readRegister(reg), HEX);
    }
}

void MCF8316C_Q1::dumpEEPROM(Stream &out)
{
    dumpRegisters(0x80, 0xAE, out);
}