#include "mcf8316c-q1.h"

uint32_t MCF8316C_Q1::FAULT_CONFIG1() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;   //Bit 31 RESERVED
                                  //0h = Reserved

  config = (config << 4) | 0x9;   //ILIMIT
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

  config = (config << 4) | 0x9;   //HW_LOCK_ILIMIT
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

  config = (config << 4) | 0x9;   //LOCK_ILIMIT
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

  config = (config << 4) | 0x3;   //LOCK_ILIMIT_MODE
                                  //0h = Ilimit lock detection causes latched fault; nFAULT active; Gate driver is tristated
                                  //1h = Ilimit lock detection causes latched fault; nFAULT active; Gate driver is tristated
                                  //2h = Ilimit lock detection causes latched fault; nFAULT active; Gate driver is in high side brake mode
                                  //3h = Ilimit lock detection causes latched fault; nFAULT active; Gate driver is in low side brake mode
                                  //4h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver tristated; nFAULT active
                                  //5h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver tristated; nFAULT active
                                  //6h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver high side brake; nFAULT active
                                  //7h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver low side brake; nFAULT active
                                  //8h = Ilimit lock detection current limit is in report only but no action is taken; nFAULT active
                                  //9h = ILIMIT LOCK is disabled
                                  //Ah = ILIMIT LOCK is disabled
                                  //Bh = ILIMIT LOCK is disabled
                                  //Ch = ILIMIT LOCK is disabled
                                  //Dh = ILIMIT LOCK is disabled
                                  //Eh = ILIMIT LOCK is disabled
                                  //Fh = ILIMIT LOCK is disabled

  config = (config << 4) | 0xC;   //LOCK_ILIMIT_DEG
                                  //0h = Not Applicable
                                  //1h = Not Applicable
                                  //2h = 0.2 ms
                                  //3h = 0.5 ms
                                  //4h = 1 ms
                                  //5h = 2.5 ms
                                  //6h = 5 ms
                                  //7h = 7.5 ms
                                  //8h = 10 ms
                                  //9h = 25 ms
                                  //Ah = 50 ms
                                  //Bh = 75 ms
                                  //Ch = 100 ms
                                  //Dh = 200 ms
                                  //Eh = 500 ms
                                  //Fh = 1000 ms

  config = (config << 4) | 0x6;   //LCK_RETRY
                                  //0h = 300 ms
                                  //1h = 500 ms
                                  //2h = 1 s
                                  //3h = 2 s
                                  //4h = 3 s
                                  //5h = 4 s
                                  //6h = 5 s
                                  //7h = 6 s
                                  //8h = 7 s
                                  //9h = 8 s
                                  //Ah = 9 s
                                  //Bh = 10 s
                                  //Ch = 11 s
                                  //Dh = 12 s
                                  //Eh = 13 s
                                  //Fh = 14 s

  config = (config << 4) | 0x3;   //MTR_LCK_MODE
                                  //0h = Motor lock detection causes latched fault; nFAULT active; Gate driver is tristated
                                  //1h = Motor lock detection causes latched fault; nFAULT active; Gate driver is tristated
                                  //2h = Motor lock detection causes latched fault; nFAULT active; Gate driver is in high side brake mode
                                  //3h = Motor lock detection causes latched fault; nFAULT active; Gate driver is in low side brake mode
                                  //4h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver tristated; nFAULT active
                                  //5h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver tristated; nFAULT active
                                  //6h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver high side brake; nFAULT active
                                  //7h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver low side brake; nFAULT active
                                  //8h = Motor lock detection current limit is in report only but no action is taken; nFAULT active
                                  //9h = Motor lock detection is disabled
                                  //Ah = Motor lock detection is disabled
                                  //Bh = Motor lock detection is disabled
                                  //Ch = Motor lock detection is disabled
                                  //Dh = Motor lock detection is disabled
                                  //Eh = Motor lock detection is disabled
                                  //Fh = Motor lock detection is disabled

  config = (config << 1) | 0b0;   //IPD_TIMEOUT_FAULT_EN
                                  //0h = Disable
                                  //1h = Enable

  config = (config << 1) | 0b0;   //IPD_FREQ_FAULT_EN
                                  //0h = Disable
                                  //1h = Enable

  config = (config << 1) | 0b0;   //SATURATION_FLAGS_EN
                                  //0h = Disable
                                  //1h = Enable

  return config;
}

uint32_t MCF8316C_Q1::FAULT_CONFIG2() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;   //Bit 31 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b0;   //LOCK1_EN
                                  //0h = Disable
                                  //1h = Enable

  config = (config << 1) | 0b0;   //LOCK2_EN
                                  //0h = Disable
                                  //1h = Enable

  config = (config << 1) | 0b0;   //LOCK3_EN
                                  //0h = Disable
                                  //1h = Enable

  config = (config << 3) | 0b000; //LOCK_ABN_SPEED
                                  //0h = 130%
                                  //1h = 140%
                                  //2h = 150%
                                  //3h = 160%
                                  //4h = 170%
                                  //5h = 180%
                                  //6h = 190%
                                  //7h = 200%

  config = (config << 3) | 0b000; //ABNORMAL_BEMF_THR
                                  //0h = 40%
                                  //1h = 45%
                                  //2h = 50%
                                  //3h = 55%
                                  //4h = 60%
                                  //5h = 65%
                                  //6h = 67.5%
                                  //7h = 70%

  config = (config << 3) | 0b000; //NO_MTR_THR
                                  //0h = 0.075 A
                                  //1h = 0.075 A
                                  //2h = 0.1 A
                                  //3h = 0.125 A
                                  //4h = 0.25 A
                                  //5h = 0.5 A
                                  //6h = 0.75 A
                                  //7h = 1.0 A

  config = (config << 4) | 0x0;   //HW_LOCK_ILIMIT_MODE
                                  //0h = Hardware Ilimit lock detection causes latched fault; nFAULT active; Gate driver is tristated
                                  //1h = Hardware Ilimit lock detection causes latched fault; nFAULT active; Gate driver is tristated
                                  //2h = Hardware Ilimit lock detection causes latched fault; nFAULT active; Gate driver is in high side brake mode
                                  //3h = Hardware Ilimit lock detection causes latched fault; nFAULT active; Gate driver is in low side brake mode
                                  //4h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver tristated; nFAULT active
                                  //5h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver tristated; nFAULT active
                                  //6h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver high side brake; nFAULT active
                                  //7h = Fault automatically cleared after LCK_RETRY time; retries limited to AUTO_RETRY_TIMES; then latched; Gate driver low side brake; nFAULT active
                                  //8h = Hardware ILIMIT lock detection is in report only but no action is taken
                                  //9h = Hardware ILIMIT lock detection is disabled
                                  //Ah = Hardware ILIMIT lock detection is disabled
                                  //Bh = Hardware ILIMIT lock detection is disabled
                                  //Ch = Hardware ILIMIT lock detection is disabled
                                  //Dh = Hardware ILIMIT lock detection is disabled
                                  //Eh = Hardware ILIMIT lock detection is disabled
                                  //Fh = Hardware ILIMIT lock detection is disabled

  config = (config << 3) | 0b000; //HW_LOCK_ILIMIT_DEG
                                  //0h = No deglitch
                                  //1h = 1 µs
                                  //2h = 2 µs
                                  //3h = 3 µs
                                  //4h = 4 µs
                                  //5h = 5 µs
                                  //6h = 6 µs
                                  //7h = 7 µs

  config = (config << 1) | 0b0;   //Bit 11 RESERVED
                                  //0h = Reserved

  config = (config << 3) | 0b000; //MIN_VM_MOTOR
                                  //0h = No Limit
                                  //1h = 4.5 V
                                  //2h = 5 V
                                  //3h = 5.5 V
                                  //4h = 6 V
                                  //5h = 7.5 V
                                  //6h = 10 V
                                  //7h = 12.5 V

  config = (config << 1) | 0b0;   //MIN_VM_MODE
                                  //0h = Latch on undervoltage
                                  //1h = Automatic clear if voltage in bounds

  config = (config << 3) | 0b000; //MAX_VM_MOTOR
                                  //0h = No Limit
                                  //1h = 20 V
                                  //2h = 22.5 V
                                  //3h = 25 V
                                  //4h = 27.5 V
                                  //5h = 30 V
                                  //6h = 32.5 V
                                  //7h = 35 V

  config = (config << 1) | 0b0;   //MAX_VM_MODE
                                  //0h = Latch on overvoltage
                                  //1h = Automatic clear if voltage in bounds

  config = (config << 3) | 0b000; //AUTO_RETRY_TIMES
                                  //0h = No Limit
                                  //1h = 2
                                  //2h = 3
                                  //3h = 5
                                  //4h = 7
                                  //5h = 10
                                  //6h = 15
                                  //7h = 20

  return config;
}