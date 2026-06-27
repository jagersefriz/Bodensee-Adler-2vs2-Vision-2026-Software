#include "mcf8316c-q1.h"

uint32_t MCF8316C_Q1::PIN_CONFIG() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;      //Bit 31 RESERVED
                                     //0h = Reserved

  config = (config << 3) | 0b000;    //Bits 30:28 RESERVED
                                     //0h = Reserved

  config = (config << 1) | 0b1;      //VdcFilterDisable
                                     //0h = Vdc filter Enable
                                     //1h = Vdc filter Disable

  config = (config << 14) | 0x0000;  //Bits 26:13 RESERVED
                                     //0h = Reserved

  config = (config << 2) | 0b00;     //Bits 12:11 RESERVED
                                     //0h = Reserved

  config = (config << 2) | 0b00;     //FG_IDLE_CONFIG
                                     //0h = FG state decided by FG_CONFIG
                                     //1h = FG is pulled to High
                                     //2h = FG is pulled to Low
                                     //3h = FG is pulled to High

  config = (config << 2) | 0b00;     //FG_FAULT_CONFIG
                                     //0h = Use last FG Signal when motor is driven before fault
                                     //1h = FG is pulled to High
                                     //2h = FG is pulled to Low
                                     //3h = FG state decided by FG_CONFIG

  config = (config << 1) | 0b0;      //ALARM_PIN_EN
                                     //0h = Disable
                                     //1h = Enable

  config = (config << 1) | 0b0;      //BRAKE_PIN_MODE
                                     //0h = Low side brake
                                     //1h = Align brake

  config = (config << 1) | 0b0;      //ALIGN_BRAKE_ANGLE_SEL
                                     //0h = Use last commutation angle before entering align braking
                                     //1h = Use ALIGN_ANGLE configuration for align braking

  config = (config << 2) | 0b00;     //BRAKE_INPUT
                                     //0h = Hardware Pin BRAKE
                                     //1h = Override pin and brake/align according to BRAKE_PIN_MODE
                                     //2h = Override pin and do not brake/align
                                     //3h = Hardware Pin BRAKE

  config = (config << 2) | 0x2;     //SPEED_MODE
                                     //0h = Controlled by analog voltage on SPEED pin
                                     //1h = Controlled by duty cycle (PWM) on SPEED pin
                                     //2h = Controlled by DIGITAL_SPEED_CTRL value (I2C)
                                     //3h = Controlled by frequency on SPEED pin

  return config;
}

uint32_t MCF8316C_Q1::DEVICE_CONFIG1() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;      //Bit 31 RESERVED
                                     //0h = Reserved

  config = (config << 1) | 0b0;      //Bit 30 RESERVED
                                     //0h = Reserved

  config = (config << 2) | 0b00;     //DAC_SOx_SEL
                                     //0h = DACOUT2
                                     //1h = SOA
                                     //2h = SOB
                                     //3h = SOC

  config = (config << 1) | 0b0;      //DAC_ENABLE
                                     //0h = DACOUT1 and DACOUT2 on dedicated DAC pins disabled
                                     //1h = DACOUT1 and DACOUT2 on dedicated DAC pins enabled

  config = (config << 7) | 0x01;     //I2C_TARGET_ADDR
                                     //7-bit I2C target address
                                     //0x00 = Reset/default
                                     //0x00-0x7F valid range

  config = (config << 15) | 0x0000;  //Bits 19:5 RESERVED
                                     //0h = Reserved

  config = (config << 2) | 0b00;     //SLEW_RATE_I2C_PINS
                                     //0h = 4.8 mA
                                     //1h = 3.9 mA
                                     //2h = 1.86 mA
                                     //3h = 30.8 mA

  config = (config << 1) | 0b0;      //PULLUP_ENABLE
                                     //0h = Disable
                                     //1h = Enable

  config = (config << 2) | 0x1;     //BUS_VOLT
                                     //0h = 15 V
                                     //1h = 30 V
                                     //2h = 60 V
                                     //3h = Not defined

  return config;
}

uint32_t MCF8316C_Q1::DEVICE_CONFIG2() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;       //Bit 31 RESERVED
                                      //0h = Reserved

  config = (config << 15) | 0x0000;   //INPUT_MAXIMUM_FREQ
                                      //Input frequency on SPEED pin for frequency based motor control
                                      //Corresponds to 100% duty cycle
                                      //
                                      //Input duty cycle = Input frequency / INPUT_MAXIMUM_FREQ
                                      //
                                      //15-bit value
                                      //Range: 0x0000 to 0x7FFF
                                      //0x0000 = Reset/default

  config = (config << 2) | 0x3;       //SLEEP_ENTRY_TIME
                                      //0h = Sleep entry when SPEED pin remains low for 50µs
                                      //1h = Sleep entry when SPEED pin remains low for 200µs
                                      //2h = Sleep entry when SPEED pin remains low for 20ms
                                      //3h = Sleep entry when SPEED pin remains low for 200ms

  config = (config << 1) | 0b1;       //DYNAMIC_CSA_GAIN_EN
                                      //0h = Dynamic CSA gain is disabled
                                      //1h = Dynamic CSA gain is enabled

  config = (config << 1) | 0b1;       //DYNAMIC_VOLTAGE_GAIN_EN
                                      //0h = Dynamic voltage gain is disabled
                                      //1h = Dynamic voltage gain is enabled

  config = (config << 1) | 0b0;       //DEV_MODE
                                      //0h = Standby Mode
                                      //1h = Sleep Mode

  config = (config << 2) | 0b00;      //CLK_SEL
                                      //0h = Internal Oscillator
                                      //1h = Crude Oscillator - WDT
                                      //2h = Not Applicable
                                      //3h = External Clock input

  config = (config << 1) | 0b0;       //EXT_CLK_EN
                                      //0h = Disable
                                      //1h = Enable

  config = (config << 3) | 0b000;     //EXT_CLK_CONFIG
                                      //0h = 8 kHz
                                      //1h = 16 kHz
                                      //2h = 32 kHz
                                      //3h = 64 kHz
                                      //4h = 128 kHz
                                      //5h = 256 kHz
                                      //6h = 512 kHz
                                      //7h = 1024 kHz

  config = (config << 1) | 0b0;       //EXT_WDT_EN
                                      //0h = Disable
                                      //1h = Enable

  config = (config << 2) | 0b00;      //EXT_WDT_CONFIG
                                      //0h = 100ms/1s
                                      //1h = 200ms/2s
                                      //2h = 500ms/5s
                                      //3h = 1000ms/10s

  config = (config << 1) | 0b0;       //EXT_WDT_INPUT_MODE
                                      //0h = Watchdog tickle over I2C
                                      //1h = Watchdog tickle over GPIO

  config = (config << 1) | 0b0;       //EXT_WDT_FAULT_MODE
                                      //0h = Report Only
                                      //1h = Latch with FETs in Hi-Z

  return config;
}

uint32_t MCF8316C_Q1::PERI_CONFIG1() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;   //Bit 31 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b1;   //SPREAD_SPECTRUM_MODULATION_DIS
                                  //0h = SSM is Enabled
                                  //1h = SSM is Disabled

  config = (config << 4) | 0x0;   //Bits 29:26 RESERVED
                                  //0h = Reserved

  config = (config << 4) | 0x9;   //BUS_CURRENT_LIMIT
                                  //0h = 0.125 A
                                  //1h = 0.25 A
                                  //2h = 0.5 A
                                  //3h = 1.0 A
                                  //4h = 1.5 A
                                  //5h = 2.0 A
                                  //6h = 2.5 A
                                  //7h = 3.0 A
                                  //8h = 3.5 A
                                  //9h = 4.0 A
                                  //Ah = 4.5 A
                                  //Bh = 5.0 A
                                  //Ch = 5.5 A
                                  //Dh = 6.0 A
                                  //Eh = 7.0 A
                                  //Fh = 8.0 A

  config = (config << 1) | 0b0;   //BUS_CURRENT_LIMIT_ENABLE
                                  //0h = Disable
                                  //1h = Enable

  config = (config << 2) | 0b00;  //DIR_INPUT
                                  //0h = Hardware Pin DIR
                                  //1h = Override DIR pin with clockwise rotation OUTA-OUTB-OUTC
                                  //2h = Override DIR pin with counter clockwise rotation OUTA-OUTC-OUTB
                                  //3h = Hardware Pin DIR

  config = (config << 1) | 0b0;   //DIR_CHANGE_MODE
                                  //0h = Follow motor stop options and ISD routine on detecting DIR change
                                  //1h = Change the direction through Reverse Drive while continuously driving the motor

  config = (config << 1) | 0b0;   //SELF_TEST_ENABLE
                                  //0h = STL is disabled
                                  //1h = STL is enabled

  config = (config << 4) | 0xA;   //ACTIVE_BRAKE_SPEED_DELTA_LIMIT_ENTRY
                                  //0h = Not Applicable
                                  //1h = 5%
                                  //2h = 10%
                                  //3h = 15%
                                  //4h = 20%
                                  //5h = 25%
                                  //6h = 30%
                                  //7h = 35%
                                  //8h = 40%
                                  //9h = 45%
                                  //Ah = 50%
                                  //Bh = 60%
                                  //Ch = 70%
                                  //Dh = 80%
                                  //Eh = 90%
                                  //Fh = 100%

  config = (config << 3) | 0x2; //ACTIVE_BRAKE_MOD_INDEX_LIMIT
                                  //0h = 0%
                                  //1h = 40%
                                  //2h = 50%
                                  //3h = 60%
                                  //4h = 70%
                                  //5h = 80%
                                  //6h = 90%
                                  //7h = 100%

  config = (config << 1) | 0b0;   //SPEED_RANGE_SEL PWM
                                  //0h = 325Hz to 100kHz
                                  //1h = 10Hz to 325Hz

  config = (config << 1) | 0b0;   //Bit 8 RESERVED
                                  //0h = Reserved

  config = (config << 8) | 0x00;  //Bits 7:0 RESERVED
                                  //0h = Reserved

  return config;
}

uint32_t MCF8316C_Q1::GD_CONFIG1() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;   //PARITY
                                  //0h = Even parity / default
                                  //1h = Set as required by register parity calculation

  config = (config << 2) | 0b00;  //Bits 30:29 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b1;   //Bit 28 RESERVED
                                  //Reset = 1h
                                  //Must be written as 1

  config = (config << 2) | 0b00;  //SLEW_RATE
                                  //0h = Not Applicable
                                  //1h = Not Applicable
                                  //2h = Slew rate is 125 V/µs
                                  //3h = Slew rate is 200 V/µs

  config = (config << 2) | 0b00;  //Bits 25:24 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b0;   //Bit 23 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b0;   //Bit 22 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b1;   //Bit 21 RESERVED
                                  //Reset = 1h
                                  //Must be written as 1

  config = (config << 1) | 0b0;   //Bit 20 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b0;   //OVP_SEL
                                  //0h = VM overvoltage level is 34 V
                                  //1h = VM overvoltage level is 22 V

  config = (config << 1) | 0b0;   //OVP_EN
                                  //0h = Overvoltage protection is disabled
                                  //1h = Overvoltage protection is enabled

  config = (config << 1) | 0b1;   //Bit 17 RESERVED
                                  //Reset = 1h
                                  //Must be written as 1

  config = (config << 1) | 0b1;   //OTW_REP
                                  //0h = Over temperature reporting on nFAULT is disabled
                                  //1h = Over temperature reporting on nFAULT is enabled

  config = (config << 1) | 0b1;   //Bit 15 RESERVED
                                  //Reset = 1h
                                  //Must be written as 1

  config = (config << 1) | 0b0;   //Bit 14 RESERVED
                                  //0h = Reserved

  config = (config << 2) | 0b00;  //OCP_DEG
                                  //0h = OCP deglitch time is 0.2 µs
                                  //1h = OCP deglitch time is 0.6 µs
                                  //2h = OCP deglitch time is 1.1 µs
                                  //3h = OCP deglitch time is 1.6 µs

  config = (config << 1) | 0b0;   //Bit 11 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b0;   //OCP_LVL
                                  //0h = OCP level is 16 A (Typical)
                                  //1h = OCP level is 24 A (Typical)

  config = (config << 2) | 0b01;  //OCP_MODE
                                  //0h = Overcurrent causes a latched fault
                                  //1h = Overcurrent causes an automatic retrying fault after 500ms
                                  //2h = Not Applicable
                                  //3h = Not Applicable

  config = (config << 1) | 0b0;   //Bit 7 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b0;   //Bit 6 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b0;   //Bit 5 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b0;   //Bit 4 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b0;   //Bit 3 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b0;   //Bit 2 RESERVED
                                  //0h = Reserved

  config = (config << 2) | 0x2;  //CSA_GAIN
                                  //0h = CSA gain is 0.15 V/A
                                  //1h = CSA gain is 0.3 V/A
                                  //2h = CSA gain is 0.6 V/A
                                  //3h = CSA gain is 1.2 V/A

  return config;
}

uint32_t MCF8316C_Q1::GD_CONFIG2() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;      //PARITY
                                     //0h = Even parity / default
                                     //1h = Set as required by register parity calculation

  config = (config << 1) | 0b0;      //Bit 30 RESERVED
                                     //0h = Reserved

  config = (config << 4) | 0x0;      //Bits 29:26 RESERVED
                                     //0h = Reserved

  config = (config << 1) | 0b0;      //Bit 25 RESERVED
                                     //0h = Reserved

  config = (config << 1) | 0b1;      //BUCK_PS_DIS
                                     //Reset = 1h
                                     //
                                     //0h = Buck power sequencing is enabled
                                     //1h = Buck power sequencing is disabled

  config = (config << 1) | 0b0;      //BUCK_CL
                                     //0h = Buck regulator current limit is set to 600 mA
                                     //1h = Buck regulator current limit is set to 150 mA

  config = (config << 2) | 0x0;     //BUCK_SEL
                                     //0h = Buck voltage is 3.3 V
                                     //1h = Buck voltage is 5.0 V
                                     //2h = Buck voltage is 4.0 V
                                     //3h = Buck voltage is 5.7 V

  config = (config << 1) | 0b0;      //Bit 20 RESERVED
                                     //0h = Reserved

  config = (config << 3) | 0b000;    //MIN_ON_TIME
                                     //0h = 0 µs
                                     //1h = Automatic based on Slew rate
                                     //2h = 0.5 µs
                                     //3h = 0.75 µs
                                     //4h = 1 µs
                                     //5h = 1.25 µs
                                     //6h = 1.5 µs
                                     //7h = 2 µs

  config = (config << 17) | 0x00000; //Bits 16:0 RESERVED
                                     //0h = Reserved

  return config;
}