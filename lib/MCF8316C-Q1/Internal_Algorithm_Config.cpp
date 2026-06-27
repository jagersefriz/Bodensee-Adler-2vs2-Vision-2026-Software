#include "mcf8316c-q1.h"

uint32_t MCF8316C_Q1::INT_ALGO_1() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;   //Bit 31 RESERVED
                                  //0h = Reserved

  config = (config << 2) | 0b00;  //ACTIVE_BRAKE_SPEED_DELTA_LIMIT_EXIT
                                  //0h = 2.5%
                                  //1h = 5%
                                  //2h = 7.5%
                                  //3h = 10%

  config = (config << 2) | 0b00;  //SPEED_PIN_GLITCH_FILTER
                                  //0h = No Glitch Filter
                                  //1h = 0.2 µs
                                  //2h = 0.5 µs
                                  //3h = 1.0 µs

  config = (config << 1) | 0b0;   //FAST_ISD_EN
                                  //0h = Disable Fast ISD
                                  //1h = Enable Fast ISD

  config = (config << 2) | 0x3;  //ISD_STOP_TIME
                                  //0h = 1 ms
                                  //1h = 5 ms
                                  //2h = 50 ms
                                  //3h = 100 ms

  config = (config << 2) | 0x3;  //ISD_RUN_TIME
                                  //0h = 1 ms
                                  //1h = 5 ms
                                  //2h = 50 ms
                                  //3h = 100 ms

  config = (config << 2) | 0x3;  //ISD_TIMEOUT
                                  //0h = 500 ms
                                  //1h = 750 ms
                                  //2h = 1000 ms
                                  //3h = 2000 ms

  config = (config << 3) | 0x2; //AUTO_HANDOFF_MIN_BEMF
                                  //0h = 0 mV
                                  //1h = 50 mV
                                  //2h = 100 mV
                                  //3h = 250 mV
                                  //4h = 500 mV
                                  //5h = 1000 mV
                                  //6h = 1250 mV
                                  //7h = 1500 mV

  config = (config << 2) | 0x2;  //BRAKE_CURRENT_PERSIST
                                  //0h = 50 ms
                                  //1h = 100 ms
                                  //2h = 250 ms
                                  //3h = 500 ms

  config = (config << 2) | 0x2;  //MPET_IPD_CURRENT_LIMIT
                                  //0h = 0.1 A
                                  //1h = 0.5 A
                                  //2h = 1.0 A
                                  //3h = 2.0 A

  config = (config << 2) | 0x2;  //MPET_IPD_FREQ
                                  //0h = 1
                                  //1h = 2
                                  //2h = 4
                                  //3h = 8

  config = (config << 3) | 0x3; //MPET_OPEN_LOOP_CURRENT_REF
                                  //0h = 1 A
                                  //1h = 2 A
                                  //2h = 3 A
                                  //3h = 4 A
                                  //4h = 5 A
                                  //5h = 6 A
                                  //6h = 7 A
                                  //7h = 8 A

  config = (config << 2) | 0x1;  //MPET_OPEN_LOOP_SPEED_REF
                                  //0h = 15%
                                  //1h = 25%
                                  //2h = 35%
                                  //3h = 50%

  config = (config << 3) | 0x5; //MPET_OPEN_LOOP_SLEW_RATE
                                  //0h = 0.1 Hz/s
                                  //1h = 0.5 Hz/s
                                  //2h = 1 Hz/s
                                  //3h = 2 Hz/s
                                  //4h = 3 Hz/s
                                  //5h = 5 Hz/s
                                  //6h = 10 Hz/s
                                  //7h = 20 Hz/s

  config = (config << 3) | 0b000; //REV_DRV_OPEN_LOOP_DEC
                                  //0h = 50%
                                  //1h = 60%
                                  //2h = 70%
                                  //3h = 80%
                                  //4h = 90%
                                  //5h = 100%
                                  //6h = 125%
                                  //7h = 150%

  return config;
}

uint32_t MCF8316C_Q1::INT_ALGO_2() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;       //Bit 31 RESERVED
                                      //0h = Reserved

  config = (config << 21) | 0x000000; //Bits 30:10 RESERVED
                                      //0h = Reserved

  config = (config << 4) | 0xF;       //CL_SLOW_ACC
                                      //0h = 0.1 Hz/s
                                      //1h = 1 Hz/s
                                      //2h = 2 Hz/s
                                      //3h = 3 Hz/s
                                      //4h = 5 Hz/s
                                      //5h = 10 Hz/s
                                      //6h = 20 Hz/s DEf
                                      //7h = 30 Hz/s
                                      //8h = 40 Hz/s
                                      //9h = 50 Hz/s
                                      //Ah = 100 Hz/s
                                      //Bh = 200 Hz/s
                                      //Ch = 500 Hz/s
                                      //Dh = 750 Hz/s
                                      //Eh = 1000 Hz/s
                                      //Fh = 2000 Hz/s

  config = (config << 3) | 0x4;     //ACTIVE_BRAKE_BUS_CURRENT_SLEW_RATE
                                      //0h = 10 A/s
                                      //1h = 50 A/s
                                      //2h = 100 A/s
                                      //3h = 250 A/s
                                      //4h = 500 A/s
                                      //5h = 1000 A/s
                                      //6h = 5000 A/s
                                      //7h = No Limit

  config = (config << 1) | 0b1;       //MPET_IPD_SELECT
                                      //0h = Configured parameters for normal motor operation
                                      //1h = MPET specific parameters

  config = (config << 1) | 0b1;       //MPET_KE_MEAS_PARAMETER_SELECT
                                      //0h = Configured parameters for normal motor operation
                                      //1h = MPET specific parameters

  config = (config << 1) | 0b1;       //IPD_HIGH_RESOLUTION_EN
                                      //0h = Disable
                                      //1h = Enable

  return config;
}