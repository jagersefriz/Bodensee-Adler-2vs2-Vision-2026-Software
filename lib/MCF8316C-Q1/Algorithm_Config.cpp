#include "mcf8316c-q1.h"

uint32_t MCF8316C_Q1::ISD_CONFIG() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0; //Reserved

  config = (config << 1) | 0b0; //ISD(Initial Speed Detection) Enable
                                //0h = Disable
                                //1h = Enable 

  config = (config << 1) | 0b0; //Brake enable
                                //0h = Disable
                                //1h = Enable

  config = (config << 1) | 0b1; //HI-Z(High Impedance) enable
                                //0h = Disable
                                //1h = Enable

  config = (config << 1) | 0b1; //Reverse enable
                                //0h = Disable
                                //1h = Enable

  config = (config << 1) | 0b1; //Resynchronization enable
                                //0h = Disable
                                //1h = Enable

  config = (config << 4) | 0x9; //Minimum Speed threshold to resynchronize to close loop (% of MAX_SPEED)
                                //0h = 5%
                                //1h = 10%
                                //2h = 15%
                                //3h = 20%
                                //4h = 25%
                                //5h = 30%
                                //6h = 35%
                                //7h = 40%
                                //8h = 45%
                                //9h = 50%
                                //Ah = 55%
                                //Bh = 60%
                                //Ch = 70%
                                //Dh = 80%
                                //Eh = 90%
                                //Fh = 100%
                                
  config = (config << 1) | 0b1; //Brake mode
                                //0h = All three high side FETs turned ON
                                //1h = All three low side FETs turned ON                               

  config = (config << 1) | 0b1; //Brake configuration
                                //0h = Brake time is used to exit Brake state
                                //1h = Brake current threshold and Brake time are used to exit Brake state    
                                
   config = (config << 3) | 0x5; //Brake current threshold
                                  //0h = 0.1 A
                                  //1h = 0.2 A
                                  //2h = 0.3 A
                                  //3h = 0.5 A
                                  //4h = 1.0 A
                                  //5h = 2.0 A
                                  //6h = 4.0 A
                                  //7h = 8.0 A

  config = (config << 4) | 0x8;   //Brake time
                                  //0h = 10 ms
                                  //1h = 50 ms
                                  //2h = 100 ms
                                  //3h = 200 ms
                                  //4h = 300 ms
                                  //5h = 400 ms
                                  //6h = 500 ms
                                  //7h = 750 ms
                                  //8h = 1 s
                                  //9h = 2 s
                                  //Ah = 3 s
                                  //Bh = 4 s
                                  //Ch = 5 s
                                  //Dh = 7.5 s
                                  //Eh = 10 s
                                  //Fh = 15 s

  config = (config << 4) | 0x5;   //Hi-Z time
                                  //0h = 10 ms
                                  //...
                                  //Fh = 15 s

  config = (config << 3) | 0x4; //BEMF threshold to detect if motor is stationary
                                  //0h = 50 mV
                                  //1h = 75 mV
                                  //2h = 100 mV
                                  //3h = 250 mV
                                  //4h = 500 mV
                                  //5h = 750 mV
                                  //6h = 1000 mV
                                  //7h = 1500 mV

  config = (config << 4) | 0x9;   //Speed threshold used to transition to open loop
                                  //during reverse drive (% of MAX_SPEED)
                                  //0h = 2.5%
                                  //...
                                  //Fh = 100%

  config = (config << 2) | 0x2;  //Open loop current limit during reverse drive
                                  //0h = 1.5 A
                                  //1h = 2.5 A
                                  //2h = 3.5 A
                                  //3h = 5.0 A                              
  return config;
}

uint32_t MCF8316C_Q1::REV_DRIVE_CONFIG() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;   //Bit 31 RESERVED
                                  //0h = Reserved

  config = (config << 4) | 0x4;   //REV_DRV_OPEN_LOOP_ACCEL_A1
                                  //0h = 0.01 Hz/s
                                  //1h = 0.05 Hz/s
                                  //2h = 1 Hz/s
                                  //3h = 2.5 Hz/s
                                  //4h = 5 Hz/s
                                  //5h = 10 Hz/s
                                  //6h = 25 Hz/s
                                  //7h = 50 Hz/s
                                  //8h = 75 Hz/s
                                  //9h = 100 Hz/s
                                  //Ah = 250 Hz/s
                                  //Bh = 500 Hz/s
                                  //Ch = 750 Hz/s
                                  //Dh = 1000 Hz/s
                                  //Eh = 5000 Hz/s
                                  //Fh = 10000 Hz/s

  config = (config << 4) | 0x4;   //REV_DRV_OPEN_LOOP_ACCEL_A2
                                  //0h = 0.0 Hz/s2
                                  //1h = 0.05 Hz/s2
                                  //2h = 1 Hz/s2
                                  //3h = 2.5 Hz/s2
                                  //4h = 5 Hz/s2
                                  //5h = 10 Hz/s2
                                  //6h = 25 Hz/s2
                                  //7h = 50 Hz/s2
                                  //8h = 75 Hz/s2
                                  //9h = 100 Hz/s2
                                  //Ah = 250 Hz/s2
                                  //Bh = 500 Hz/s2
                                  //Ch = 750 Hz/s2
                                  //Dh = 1000 Hz/s2
                                  //Eh = 5000 Hz/s2
                                  //Fh = 10000 Hz/s2

  config = (config << 3) | 0x4; //ACTIVE_BRAKE_CURRENT_LIMIT
                                  //0h = 0.5 A
                                  //1h = 1 A
                                  //2h = 2 A
                                  //3h = 3 A
                                  //4h = 4 A
                                  //5h = 5 A
                                  //6h = 6 A
                                  //7h = 7 A

  config = (config << 10) | 0x000; //ACTIVE_BRAKE_KP
                                   //10-bit value for active braking loop Kp
                                   //Kp = ACTIVE_BRAKE_KP / 2^7

  config = (config << 10) | 0x000; //ACTIVE_BRAKE_KI
                                   //10-bit value for active braking loop Ki
                                   //Ki = ACTIVE_BRAKE_KI / 2^9

  return config;
}

uint32_t MCF8316C_Q1::MOTOR_STARTUP1() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;   //Bit 31 RESERVED
                                  //0h = Reserved

  config = (config << 2) | 0x0;  //MTR_STARTUP
                                  //0h = Align
                                  //1h = Double Align
                                  //2h = IPD
                                  //3h = Slow first cycle

  config = (config << 4) | 0x1;   //ALIGN_SLOW_RAMP_RATE
                                  //0h = 0.1 A/s
                                  //1h = 1 A/s
                                  //2h = 5 A/s
                                  //3h = 10 A/s
                                  //4h = 15 A/s
                                  //5h = 25 A/s
                                  //6h = 50 A/s
                                  //7h = 100 A/s
                                  //8h = 150 A/s
                                  //9h = 200 A/s
                                  //Ah = 250 A/s
                                  //Bh = 500 A/s
                                  //Ch = 1000 A/s
                                  //Dh = 2000 A/s
                                  //Eh = 5000 A/s
                                  //Fh = No Limit A/s

  config = (config << 4) | 0x6;   //ALIGN_TIME
                                  //0h = 10 ms
                                  //1h = 50 ms
                                  //2h = 100 ms
                                  //3h = 200 ms
                                  //4h = 300 ms
                                  //5h = 400 ms
                                  //6h = 500 ms
                                  //7h = 750 ms
                                  //8h = 1 s
                                  //9h = 1.5 s
                                  //Ah = 2 s
                                  //Bh = 3 s
                                  //Ch = 4 s
                                  //Dh = 5 s
                                  //Eh = 7.5 s
                                  //Fh = 10 s

  config = (config << 4) | 0x9;   //ALIGN_OR_SLOW_CURRENT_ILIMIT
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

  config = (config << 3) | 0x4; //IPD_CLK_FREQ
                                  //0h = 50 Hz
                                  //1h = 100 Hz
                                  //2h = 250 Hz
                                  //3h = 500 Hz
                                  //4h = 1000 Hz
                                  //5h = 2000 Hz
                                  //6h = 5000 Hz
                                  //7h = 10000 Hz

  config = (config << 5) | 0xA;  //IPD_CURR_THR
                                  //0h = 0.25 A
                                  //1h = 0.5 A
                                  //2h = 0.75 A
                                  //3h = 1.0 A
                                  //4h = 1.25 A
                                  //5h = 1.5 A
                                  //6h = 2.0 A
                                  //7h = 2.5 A
                                  //8h = 3.0 A
                                  //9h = 3.667 A
                                  //Ah = 4.0 A
                                  //Bh = 4.667 A
                                  //Ch = 5.0 A
                                  //Dh = 5.333 A
                                  //Eh = 6.0 A
                                  //Fh = 6.667 A
                                  //10h = 7.333 A
                                  //11h = 8.0 A
                                  //12h-1Fh = Not Applicable

  config = (config << 1) | 0b1;   //IPD_RLS_MODE
                                  //0h = Brake
                                  //1h = Tristate

  config = (config << 2) | 0x0;  //IPD_ADV_ANGLE
                                  //0h = 0°
                                  //1h = 30°
                                  //2h = 60°
                                  //3h = 90°

  config = (config << 2) | 0x0;  //IPD_REPEAT
                                  //0h = 1 time
                                  //1h = 2 times
                                  //2h = 3 times
                                  //3h = 4 times

  config = (config << 1) | 0b0;   //OL_ILIMIT_CONFIG
                                  //0h = Open loop current limit defined by OL_ILIMIT
                                  //1h = Open loop current limit defined by ILIMIT

  config = (config << 1) | 0b1;   //IQ_RAMP_EN
                                  //0h = Disable Iq ramp down
                                  //1h = Enable Iq ramp down

  config = (config << 1) | 0b0;   //ACTIVE_BRAKE_EN
                                  //0h = Disable Active Brake
                                  //1h = Enable Active Brake

  config = (config << 1) | 0b0;   //REV_DRV_CONFIG
                                  //0h = Open loop current, A1, A2 based on forward drive
                                  //1h = Open loop current, A1, A2 based on reverse drive

  return config;
}

uint32_t MCF8316C_Q1::MOTOR_STARTUP2() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;   //Bit 31 RESERVED
                                  //0h = Reserved

  config = (config << 4) | 0x9;   //OL_ILIMIT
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

  config = (config << 4) | 0x4;   //OL_ACC_A1
                                  //0h = 0.01 Hz/s
                                  //1h = 0.05 Hz/s
                                  //2h = 1 Hz/s
                                  //3h = 2.5 Hz/s
                                  //4h = 5 Hz/s
                                  //5h = 10 Hz/s
                                  //6h = 25 Hz/s
                                  //7h = 50 Hz/s
                                  //8h = 75 Hz/s
                                  //9h = 100 Hz/s
                                  //Ah = 250 Hz/s
                                  //Bh = 500 Hz/s
                                  //Ch = 750 Hz/s
                                  //Dh = 1000 Hz/s
                                  //Eh = 5000 Hz/s
                                  //Fh = 10000 Hz/s

  config = (config << 4) | 0x4;   //OL_ACC_A2
                                  //0h = 0.0 Hz/s²
                                  //1h = 0.05 Hz/s²
                                  //2h = 1 Hz/s²
                                  //3h = 2.5 Hz/s²
                                  //4h = 5 Hz/s²
                                  //5h = 10 Hz/s²
                                  //6h = 25 Hz/s²
                                  //7h = 50 Hz/s²
                                  //8h = 75 Hz/s²
                                  //9h = 100 Hz/s²
                                  //Ah = 250 Hz/s²
                                  //Bh = 500 Hz/s²
                                  //Ch = 750 Hz/s²
                                  //Dh = 1000 Hz/s²
                                  //Eh = 5000 Hz/s²
                                  //Fh = 10000 Hz/s²

  config = (config << 1) | 0b1;   //AUTO_HANDOFF_EN
                                  //0h = Disable Auto Handoff
                                  //1h = Enable Auto Handoff

  config = (config << 5) | 0x13;  //OPN_CL_HANDOFF_THR
                                  //0h = 1%
                                  //1h = 2%
                                  //2h = 3%
                                  //3h = 4%
                                  //4h = 5%
                                  //5h = 6%
                                  //6h = 7%
                                  //7h = 8%
                                  //8h = 9%
                                  //9h = 10%
                                  //Ah = 11%
                                  //Bh = 12%
                                  //Ch = 13%
                                  //Dh = 14%
                                  //Eh = 15%
                                  //Fh = 16%
                                  //10h = 17%
                                  //11h = 18%
                                  //12h = 19%
                                  //13h = 20%
                                  //14h = 22.5%
                                  //15h = 25%
                                  //16h = 27.5%
                                  //17h = 30%
                                  //18h = 32.5%
                                  //19h = 35%
                                  //1Ah = 37.5%
                                  //1Bh = 40%
                                  //1Ch = 42.5%
                                  //1Dh = 45%
                                  //1Eh = 47.5%
                                  //1Fh = 50%

  config = (config << 5) | 0x00;  //ALIGN_ANGLE
                                  //0h = 0 deg
                                  //1h = 10 deg
                                  //2h = 20 deg
                                  //3h = 30 deg
                                  //4h = 45 deg
                                  //5h = 60 deg
                                  //6h = 70 deg
                                  //7h = 80 deg
                                  //8h = 90 deg
                                  //9h = 110 deg
                                  //Ah = 120 deg
                                  //Bh = 135 deg
                                  //Ch = 150 deg
                                  //Dh = 160 deg
                                  //Eh = 170 deg
                                  //Fh = 180 deg
                                  //10h = 190 deg
                                  //11h = 210 deg
                                  //12h = 225 deg
                                  //13h = 240 deg
                                  //14h = 250 deg
                                  //15h = 260 deg
                                  //16h = 270 deg
                                  //17h = 280 deg
                                  //18h = 290 deg
                                  //19h = 315 deg
                                  //1Ah = 330 deg
                                  //1Bh = 340 deg
                                  //1Ch = 350 deg
                                  //1Dh = Reserved
                                  //1Eh = Reserved
                                  //1Fh = Reserved

  config = (config << 4) | 0x9;   //SLOW_FIRST_CYC_FREQ
                                  //0h = 1%
                                  //1h = 2%
                                  //2h = 3%
                                  //3h = 5%
                                  //4h = 7.5%
                                  //5h = 10%
                                  //6h = 12.5%
                                  //7h = 15%
                                  //8h = 17.5%
                                  //9h = 20%
                                  //Ah = 25%
                                  //Bh = 30%
                                  //Ch = 35%
                                  //Dh = 40%
                                  //Eh = 45%
                                  //Fh = 50%

  config = (config << 1) | 0b1;   //FIRST_CYCLE_FREQ_SEL
                                  //0h = 0 Hz
                                  //1h = Defined by SLOW_FIRST_CYC_FREQ

  config = (config << 3) | 0x7; //THETA_ERROR_RAMP_RATE
                                  //0h = 0.01 deg/ms
                                  //1h = 0.05 deg/ms
                                  //2h = 0.1 deg/ms
                                  //3h = 0.15 deg/ms
                                  //4h = 0.2 deg/ms
                                  //5h = 0.5 deg/ms
                                  //6h = 1 deg/ms
                                  //7h = 2 deg/ms

  return config;
}

uint32_t MCF8316C_Q1::CLOSED_LOOP1() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;   //Bit 31 RESERVED
                                  //0h = Reserved

  config = (config << 1) | 0b0;   //OVERMODULATION_ENABLE
                                  //0h = Disable overmodulation
                                  //1h = Enable overmodulation

  config = (config << 5) | 0x0;  //CL_ACC
                                  //0h = 0.5 Hz/s
                                  //1h = 1 Hz/s
                                  //2h = 2.5 Hz/s
                                  //3h = 5 Hz/s
                                  //4h = 7.5 Hz/s
                                  //5h = 10 Hz/s
                                  //6h = 20 Hz/s
                                  //7h = 40 Hz/s
                                  //8h = 60 Hz/s
                                  //9h = 80 Hz/s
                                  //Ah = 100 Hz/s
                                  //Bh = 200 Hz/s
                                  //Ch = 300 Hz/s
                                  //Dh = 400 Hz/s
                                  //Eh = 500 Hz/s
                                  //Fh = 600 Hz/s
                                  //10h = 700 Hz/s
                                  //11h = 800 Hz/s
                                  //12h = 900 Hz/s
                                  //13h = 1000 Hz/s
                                  //14h = 2000 Hz/s
                                  //15h = 4000 Hz/s
                                  //16h = 6000 Hz/s
                                  //17h = 8000 Hz/s
                                  //18h = 10000 Hz/s
                                  //19h = 20000 Hz/s
                                  //1Ah = 30000 Hz/s
                                  //1Bh = 40000 Hz/s
                                  //1Ch = 50000 Hz/s
                                  //1Dh = 60000 Hz/s
                                  //1Eh = 70000 Hz/s
                                  //1Fh = No limit

  config = (config << 1) | 0b0;   //CL_DEC_CONFIG
                                  //0h = Closed loop deceleration defined by CL_DEC
                                  //1h = Closed loop deceleration defined by CL_ACC

  config = (config << 5) | 0x0;  //CL_DEC
                                  //0h = 0.5 Hz/s
                                  //1h = 1 Hz/s
                                  //2h = 2.5 Hz/s
                                  //3h = 5 Hz/s
                                  //4h = 7.5 Hz/s
                                  //5h = 10 Hz/s
                                  //6h = 20 Hz/s
                                  //7h = 40 Hz/s
                                  //8h = 60 Hz/s
                                  //9h = 80 Hz/s
                                  //Ah = 100 Hz/s
                                  //Bh = 200 Hz/s
                                  //Ch = 300 Hz/s
                                  //Dh = 400 Hz/s
                                  //Eh = 500 Hz/s
                                  //Fh = 600 Hz/s
                                  //10h = 700 Hz/s
                                  //11h = 800 Hz/s
                                  //12h = 900 Hz/s
                                  //13h = 1000 Hz/s
                                  //14h = 2000 Hz/s
                                  //15h = 4000 Hz/s
                                  //16h = 6000 Hz/s
                                  //17h = 8000 Hz/s
                                  //18h = 10000 Hz/s
                                  //19h = 20000 Hz/s
                                  //1Ah = 30000 Hz/s
                                  //1Bh = 40000 Hz/s
                                  //1Ch = 50000 Hz/s
                                  //1Dh = 60000 Hz/s
                                  //1Eh = 70000 Hz/s
                                  //1Fh = No limit

  config = (config << 4) | 0x1;   //PWM_FREQ_OUT
                                  //0h = 10 kHz
                                  //1h = 15 kHz
                                  //2h = 20 kHz
                                  //3h = 25 kHz
                                  //4h = 30 kHz
                                  //5h = 35 kHz
                                  //6h = 40 kHz
                                  //7h = 45 kHz
                                  //8h = 50 kHz
                                  //9h = 55 kHz
                                  //Ah = 60 kHz
                                  //Bh = Not Applicable
                                  //Ch = Not Applicable
                                  //Dh = Not Applicable
                                  //Eh = Not Applicable
                                  //Fh = Not Applicable

  config = (config << 1) | 0b0;   //PWM_MODE
                                  //0h = Continuous Space Vector Modulation
                                  //1h = Discontinuous Space Vector Modulation

  config = (config << 2) | 0x0;  //FG_SEL
                                  //0h = Output FG in open loop and closed loop
                                  //1h = Output FG in only closed loop
                                  //2h = Output FG in open loop for the first motor run after power-up/wake-up
                                  //3h = Not Applicable

  config = (config << 4) | 0x2;   //FG_DIV
                                  //0h = Divide by 1 (2-pole motor mechanical speed)
                                  //1h = Divide by 1 (2-pole motor mechanical speed)
                                  //2h = Divide by 2 (4-pole motor mechanical speed)
                                  //3h = Divide by 3 (6-pole motor mechanical speed)
                                  //4h = Divide by 4 (8-pole motor mechanical speed)
                                  //5h = Divide by 5 (10-pole motor mechanical speed)
                                  //6h = Divide by 6 (12-pole motor mechanical speed)
                                  //7h = Divide by 7 (14-pole motor mechanical speed)
                                  //8h = Divide by 8 (16-pole motor mechanical speed)
                                  //9h = Divide by 9 (18-pole motor mechanical speed)
                                  //Ah = Divide by 10 (20-pole motor mechanical speed)
                                  //Bh = Divide by 11 (22-pole motor mechanical speed)
                                  //Ch = Divide by 12 (24-pole motor mechanical speed)
                                  //Dh = Divide by 13 (26-pole motor mechanical speed)
                                  //Eh = Divide by 14 (28-pole motor mechanical speed)
                                  //Fh = Divide by 15 (30-pole motor mechanical speed)

  config = (config << 1) | 0b1;   //FG_CONFIG
                                  //0h = FG active as long as motor is driven
                                  //1h = FG active till BEMF drops below BEMF threshold defined by FG_BEMF_THR

  config = (config << 3) | 0b011; //FG_BEMF_THR
                                  //0h = +/- 1mV
                                  //1h = +/- 2mV
                                  //2h = +/- 5mV
                                  //3h = +/- 10mV
                                  //4h = +/- 20mV
                                  //5h = +/- 30mV
                                  //6h = Not Applicable
                                  //7h = Not Applicable

  config = (config << 1) | 0b1;   //AVS_EN (Anti-voltage surge)
                                  //0h = Disable
                                  //1h = Enable

  config = (config << 1) | 0b0;   //DEADTIME_COMP_EN
                                  //0h = Disable
                                  //1h = Enable

  config = (config << 1) | 0b0;   //SPEED_LOOP_DIS
                                  //0h = Speed loop enable (Torque mode disable)
                                  //1h = Speed loop disable (Torque mode enable)

  config = (config << 1) | 0b0;   //Bit 0 RESERVED
                                  //0h = Reserved

  return config;
}

uint32_t MCF8316C_Q1::CLOSED_LOOP2() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;   //Bit 31 RESERVED
                                  //0h = Reserved

  config = (config << 3) | 0x2; //MTR_STOP
                                  //0h = Hi-Z
                                  //1h = Not Applicable
                                  //2h = Low side braking
                                  //3h = High side braking
                                  //4h = Active spin down
                                  //5h = Align braking
                                  //6h = Not Defined
                                  //7h = Not Defined

  config = (config << 4) | 0xb;   //MTR_STOP_BRK_TIME
                                  //0h = 1 ms
                                  //1h = 1 ms
                                  //2h = 1 ms
                                  //3h = 1 ms
                                  //4h = 1 ms
                                  //5h = 5 ms
                                  //6h = 10 ms
                                  //7h = 50 ms
                                  //8h = 100 ms
                                  //9h = 250 ms
                                  //Ah = 500 ms
                                  //Bh = 1000 ms
                                  //Ch = 2500 ms
                                  //Dh = 5000 ms
                                  //Eh = 10000 ms
                                  //Fh = 15000 ms

  config = (config << 4) | 0x5;   //ACT_SPIN_THR
                                  //0h = 100 %
                                  //1h = 90 %
                                  //2h = 80 %
                                  //3h = 70 %
                                  //4h = 60 %
                                  //5h = 50 %
                                  //6h = 45 %
                                  //7h = 40 %
                                  //8h = 35 %
                                  //9h = 30 %
                                  //Ah = 25 %
                                  //Bh = 20 %
                                  //Ch = 15 %
                                  //Dh = 10 %
                                  //Eh = 5 %
                                  //Fh = 2.5 %

  config = (config << 4) | 0x5;   //BRAKE_SPEED_THRESHOLD
                                  //0h = 100 %
                                  //1h = 90 %
                                  //2h = 80 %
                                  //3h = 70 %
                                  //4h = 60 %
                                  //5h = 50 %
                                  //6h = 45 %
                                  //7h = 40 %
                                  //8h = 35 %
                                  //9h = 30 %
                                  //Ah = 25 %
                                  //Bh = 20 %
                                  //Ch = 15 %
                                  //Dh = 10 %
                                  //Eh = 5 %
                                  //Fh = 2.5 %

  config = (config << 8) | 0x1B;  //MOTOR_RES
                                  //8-bit values for motor phase resistance
                                  //See Table 7-2 for values of phase resistance

  config = (config << 8) | 0x14;  //MOTOR_IND
                                  //8-bit values for motor phase inductance
                                  //See Table 7-3 for values of phase inductance

  return config;
}

uint32_t MCF8316C_Q1::CLOSED_LOOP3() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;     //Bit 31 RESERVED
                                    //0h = Reserved

  config = (config << 8) | 0x02;    //MOTOR_BEMF_CONST
                                    //8-bit value for motor BEMF Constant
                                    //See Table 7-4 for BEMF constant mapping
                                    //0x00 = Reset/default
                                    //0x01-0xFF = Refer to Table 7-4

  config = (config << 10) | 0x000;  //CURR_LOOP_KP
                                    //10-bit value for current Iq and Id loop Kp
                                    //Bits[9:8] = SCALE
                                    //Bits[7:0] = VALUE
                                    //
                                    //Kp = VALUE / 10^SCALE
                                    //
                                    //Examples:
                                    //SCALE=0, VALUE=100 -> Kp = 100
                                    //SCALE=1, VALUE=100 -> Kp = 10
                                    //SCALE=2, VALUE=100 -> Kp = 1
                                    //SCALE=3, VALUE=100 -> Kp = 0.1
                                    //
                                    //0x000 = Auto calculation of current Kp and Ki

  config = (config << 10) | 0x000;  //CURR_LOOP_KI
                                    //10-bit value for current Iq and Id loop Ki
                                    //Bits[9:8] = SCALE
                                    //Bits[7:0] = VALUE
                                    //
                                    //Ki = 1000 * VALUE / 10^SCALE
                                    //
                                    //Examples:
                                    //SCALE=0, VALUE=100 -> Ki = 100000
                                    //SCALE=1, VALUE=100 -> Ki = 10000
                                    //SCALE=2, VALUE=100 -> Ki = 1000
                                    //SCALE=3, VALUE=100 -> Ki = 100
                                    //
                                    //0x000 = Auto calculation of current Kp and Ki

  config = (config << 3) | 0b000;   //SPD_LOOP_KP[9:7]
                                    //Upper 3 bits of the 10-bit speed loop Kp value
                                    //
                                    //SPD_LOOP_KP is divided into:
                                    //Bits[9:8] = SCALE
                                    //Bits[7:0] = VALUE
                                    //
                                    //Kp = 0.01 * VALUE / 10^SCALE
                                    //
                                    //Only bits [9:7] are stored in this register.
                                    //Bits [6:0] are located in CLOSED_LOOP4.

  return config;
}

uint32_t MCF8316C_Q1::CLOSED_LOOP4() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;      //Bit 31 RESERVED
                                     //0h = Reserved

  config = (config << 7) | 0x00;     //SPD_LOOP_KP[6:0]
                                     //Lower 7 bits of the 10-bit speed loop Kp value
                                     //
                                     //SPD_LOOP_KP is divided into:
                                     //Bits[9:8] = SCALE
                                     //Bits[7:0] = VALUE
                                     //
                                     //Kp = 0.01 * VALUE / 10^SCALE
                                     //
                                     //Bits[9:7] are stored in CLOSED_LOOP3
                                     //Bits[6:0] are stored in CLOSED_LOOP4
                                     //
                                     //0x00 = Reset/default

  config = (config << 10) | 0x000;   //SPD_LOOP_KI
                                     //10-bit value for speed loop Ki
                                     //
                                     //Bits[9:8] = SCALE
                                     //Bits[7:0] = VALUE
                                     //
                                     //Ki = 0.1 * VALUE / 10^SCALE
                                     //
                                     //Examples:
                                     //SCALE=0, VALUE=100 -> Ki = 10
                                     //SCALE=1, VALUE=100 -> Ki = 1
                                     //SCALE=2, VALUE=100 -> Ki = 0.1
                                     //SCALE=3, VALUE=100 -> Ki = 0.01
                                     //
                                     //0x000 = Reset/default

  config = (config << 14) | 0b00010010110000;  //MAX_SPEED
                                     //14-bit value for maximum electrical speed
                                     //
                                     //Maximum motor electrical speed (Hz)
                                     //= MOTOR_SPEED / 6
                                     //
                                     //Examples:
                                     //0x0006 = 1 Hz
                                     //0x003C = 10 Hz
                                     //0x0258 = 100 Hz
                                     //0x1770 = 1000 Hz
                                     //0x2710 = 1666 Hz
                                     //
                                     //Range:
                                     //0x0000 - 0x3FFF
                                     //
                                     //0x0000 = Reset/default

  return config;
}

uint32_t MCF8316C_Q1::REF_PROFILES1() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;      //Bit 31 RESERVED
                                     //0h = Reserved

  config = (config << 2) | 0x1;     //REF_PROFILE_CONFIG
                                     //0h = Reference/Equation
                                     //1h = Linear Profile
                                     //2h = Staircase Profile
                                     //3h = Forward-Reverse Profile

  config = (config << 8) | 0x88;     //DUTY_ON1
                                     //Turn On Duty Cycle (%)
                                     //Duty Cycle = (DUTY_ON1 / 255) * 100
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 8) | 0x88;     //DUTY_OFF1
                                     //Turn Off Duty Cycle (%)
                                     //Duty Cycle = (DUTY_OFF1 / 255) * 100
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 8) | 0x88;     //DUTY_CLAMP1
                                     //Duty Cycle for clamping Duty Input (%)
                                     //Duty Cycle = (DUTY_CLAMP1 / 255) * 100
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 5) | 0x00;     //DUTY_A[12:8]
                                     //5 MSB bits of Duty Cycle A
                                     //
                                     //DUTY_A is split across registers.
                                     //This register contains bits [12:8].
                                     //Remaining bits are in the next register.

  return config;
}

uint32_t MCF8316C_Q1::REF_PROFILES2() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;      //Bit 31 RESERVED
                                     //0h = Reserved

  config = (config << 3) | 0x0;      //DUTY_A[2:0]
                                     //3 LSB bits of Duty Cycle A
                                     //
                                     //Duty Cycle A (%) =
                                     //((DUTY_A / 255) * 100)
                                     //
                                     //DUTY_A is split across registers:
                                     //REF_PROFILES1 contains bits [12:8]
                                     //REF_PROFILES2 contains bits [2:0]

  config = (config << 8) | 0x00;     //DUTY_B
                                     //Duty Cycle B (%)
                                     //((DUTY_B / 255) * 100)
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 8) | 0x00;     //DUTY_C
                                     //Duty Cycle C (%)
                                     //((DUTY_C / 255) * 100)
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 8) | 0x00;     //DUTY_D
                                     //Duty Cycle D (%)
                                     //((DUTY_D / 255) * 100)
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 4) | 0x0;      //DUTY_E[11:8]
                                     //4 MSB bits of Duty Cycle E
                                     //
                                     //Duty Cycle E (%) =
                                     //((DUTY_E / 255) * 100)
                                     //
                                     //DUTY_E is split across registers.
                                     //This register contains bits [11:8].
                                     //Remaining bits are in REF_PROFILES3.

  return config;
}

uint32_t MCF8316C_Q1::REF_PROFILES3() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;      //Bit 31 RESERVED
                                     //0h = Reserved

  config = (config << 4) | 0x0;      //DUTY_E[3:0]
                                     //4 LSB bits of Duty Cycle E
                                     //
                                     //Duty Cycle E (%) =
                                     //((DUTY_E / 255) * 100)
                                     //
                                     //DUTY_E is split across registers:
                                     //REF_PROFILES2 contains bits [7:4]
                                     //REF_PROFILES3 contains bits [3:0]
                                     //
                                     //Combined DUTY_E is 8 bits (0x00-0xFF)

  config = (config << 8) | 0x00;     //DUTY_ON2
                                     //Turn On Duty Cycle (%)
                                     //((DUTY_ON2 / 255) * 100)
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 8) | 0x00;     //DUTY_OFF2
                                     //Turn Off Duty Cycle (%)
                                     //((DUTY_OFF2 / 255) * 100)
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 8) | 0x00;     //DUTY_CLAMP2
                                     //Duty Cycle for clamping Duty Input (%)
                                     //((DUTY_CLAMP2 / 255) * 100)
                                     //
                                     //Note:
                                     //Datasheet appears to contain a typo:
                                     //Description references DUTY_CLAMP1
                                     //Formula should likely use DUTY_CLAMP2
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 2) | 0b00;     //DUTY_HYS
                                     //0h = 0%
                                     //1h = 0.5%
                                     //2h = 1%
                                     //3h = 2%

  config = (config << 1) | 0b0;      //Bit 0 RESERVED
                                     //0h = Reserved

  return config;
}

uint32_t MCF8316C_Q1::REF_PROFILES4() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;      //Bit 31 RESERVED
                                     //0h = Reserved

  config = (config << 8) | 0x00;     //REF_OFF1
                                     //Turn off reference
                                     //(% of Maximum Reference)
                                     //
                                     //REF_OFF1 (%) =
                                     //((REF_OFF1 / 255) * 100)
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 8) | 0x00;     //REF_CLAMP1
                                     //Clamp Ref 1
                                     //(% of Maximum Reference)
                                     //
                                     //REF_CLAMP1 (%) =
                                     //((REF_CLAMP1 / 255) * 100)
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 8) | 0x00;     //REF_A
                                     //Reference A
                                     //(% of Maximum Reference)
                                     //
                                     //REF_A (%) =
                                     //((REF_A / 255) * 100)
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 7) | 0x00;     //REF_B[7:1]
                                     //7 MSB bits of REF_B
                                     //
                                     //REF_B (% of Maximum Reference)
                                     //= ((REF_B / 255) * 100)
                                     //
                                     //REF_B is split across registers:
                                     //REF_PROFILES4 contains bits [7:1]
                                     //REF_PROFILES5 contains bit [0]
                                     //
                                     //Combined REF_B is 8 bits (0x00-0xFF)

  return config;
}

uint32_t MCF8316C_Q1::REF_PROFILES5() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;      //Bit 31 RESERVED
                                     //0h = Reserved

  config = (config << 1) | 0b0;      //REF_B[0]
                                     //1 LSB of REF_B
                                     //
                                     //REF_B (% of Maximum Reference)
                                     //= ((REF_B / 255) * 100)
                                     //
                                     //REF_B is split across registers:
                                     //REF_PROFILES4 contains bits [7:1]
                                     //REF_PROFILES5 contains bit [0]
                                     //
                                     //Combined REF_B is 8 bits (0x00-0xFF)

  config = (config << 8) | 0x00;     //REF_C
                                     //Ref C (% of Maximum Reference)
                                     //REF_C (%) =
                                     //((REF_C / 255) * 100)
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 8) | 0x00;     //REF_D
                                     //Ref D (% of Maximum Reference)
                                     //REF_D (%) =
                                     //((REF_D / 255) * 100)
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 8) | 0x00;     //REF_E
                                     //Ref E (% of Maximum Reference)
                                     //REF_E (%) =
                                     //((REF_E / 255) * 100)
                                     //
                                     //Range:
                                     //0x00 = 0.000 %
                                     //0xFF = 100.000 %

  config = (config << 6) | 0x00;     //Bits [5:0] RESERVED
                                     //0h = Reserved

  return config;
}

uint32_t MCF8316C_Q1::REF_PROFILES6() {
  uint32_t config = 0b0;

  config = (config << 1) | 0b0;       //Bit 31 RESERVED
                                      //0h = Reserved

  config = (config << 8) | 0x00;      //REF_OFF2
                                      //Turn off Ref
                                      //(% of Maximum Reference)
                                      //
                                      //REF_OFF2 (%) =
                                      //((REF_OFF2 / 255) * 100)
                                      //
                                      //Range:
                                      //0x00 = 0.000 %
                                      //0x01 = 0.392 %
                                      //...
                                      //0xFE = 99.608 %
                                      //0xFF = 100.000 %

  config = (config << 8) | 0x00;      //REF_CLAMP2
                                      //Clamp Ref 2
                                      //(% of Maximum Reference)
                                      //
                                      //REF_CLAMP2 (%) =
                                      //((REF_CLAMP2 / 255) * 100)
                                      //
                                      //Range:
                                      //0x00 = 0.000 %
                                      //0x01 = 0.392 %
                                      //...
                                      //0xFE = 99.608 %
                                      //0xFF = 100.000 %

  config = (config << 15) | 0x0000;   //Bits [14:0] RESERVED
                                      //0h = Reserved

  return config;
}