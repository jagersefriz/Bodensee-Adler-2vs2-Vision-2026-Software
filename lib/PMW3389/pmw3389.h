/*
  PMW3366.h - Library for interfacing PMW3389 motion sensor module

  Copyright (c) 2019, Sunjun Kim

  This library is free software; you can redistribute it and/or
  modify it under the terms of the GNU Lesser General Public
  License as published by the Free Software Foundation; either
  version 2.1 of the License, or (at your option) any later version.

  This library is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
  Lesser General Public License for more details.

  You should have received a copy of the GNU Lesser General Public
  License along with this library; if not, write to the Free Software
  Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
*/

#ifndef _PMW3389_H_
#define _PMW3389_H_

#include <Arduino.h>
#include <SPI.h>
#include "io.h"

#include "tca9534.h"

#define REG_Product_ID 0x00
#define REG_Revision_ID 0x01
#define REG_Motion 0x02
#define REG_Delta_X_L 0x03
#define REG_Delta_X_H 0x04
#define REG_Delta_Y_L 0x05
#define REG_Delta_Y_H 0x06
#define REG_SQUAL 0x07
#define REG_Raw_Data_Sum 0x08
#define REG_Maximum_Raw_data 0x09
#define REG_Minimum_Raw_data 0x0A
#define REG_Shutter_Lower 0x0B
#define REG_Shutter_Upper 0x0C
#define REG_Ripple_Control 0x0D
#define REG_Resolution_L 0x0E
#define REG_Resolution_H 0x0F
#define REG_Config2 0x10
#define REG_Angle_Tune 0x11
#define REG_Frame_Capture 0x12
#define REG_SROM_Enable 0x13
#define REG_Run_Downshift 0x14
#define REG_Rest1_Rate_Lower 0x15
#define REG_Rest1_Rate_Upper 0x16
#define REG_Rest1_Downshift 0x17
#define REG_Rest2_Rate_Lower 0x18
#define REG_Rest2_Rate_Upper 0x19
#define REG_Rest2_Downshift 0x1A
#define REG_Rest3_Rate_Lower 0x1B
#define REG_Rest3_Rate_Upper 0x1C
#define REG_Observation 0x24
#define REG_Data_Out_Lower 0x25
#define REG_Data_Out_Upper 0x26
#define REG_SROM_ID 0x2A
#define REG_Min_SQ_Run 0x2B
#define REG_Raw_Data_Threshold 0x2C
#define REG_Control2 0x2D
#define REG_Config5_L 0x2E
#define REG_Config5_H 0x2F
#define REG_Power_Up_Reset 0x3A
#define REG_Shutdown 0x3B
#define REG_Inverse_Product_ID 0x3F
#define REG_LiftCutoff_Cal3 0x41
#define REG_Angle_Snap 0x42
#define REG_LiftCutoff_Cal1 0x4A
#define REG_Motion_Burst 0x50
#define REG_SROM_Load_Burst 0x62
#define REG_Lift_Config 0x63
#define REG_Raw_Data_Burst 0x64
#define REG_LiftCutoff_Cal2 0x65
#define REG_LiftCutoff_Cal_Timeout 0x71
#define REG_LiftCutoff_Cal_Min_Length 0x72
#define REG_PWM_Period_Cnt 0x73
#define REG_PWM_Width_Cnt 0x74

struct PMW3389_DATA {
  bool isMotion;
  bool isOnSurface;
  int16_t dx;
  int16_t dy;
  byte SQUAL;
  byte rawDataSum;
  byte maxRawData;
  byte minRawData;
  unsigned int shutter;
  
  unsigned long deltaTime = 0;
  float deltaX;
  float deltaY;
  float xPos = 0;
  float yPos = 0;
  bool lift;
  bool movement;
  int thresholdDeltaXarray[50];
  int thresholdDeltaYarray[50];
  int thresholdDeltaX = 0;
  int thresholdDeltaY = 0;

  int pmwIndex = 0;
};

class PMW3389 {
  public:
    PMW3389(IO *io, SPIClass *spi, digitalWritePins ChipSelectPin);
    void init();
    void setCPI(uint16_t cpi);
    uint8_t getProductID();
    PMW3389_DATA readBurst();
    uint8_t readReg(byte reg_addr);
    void writeReg(byte reg_addr, byte data);
    void prepareImage();
    byte readImagePixel();
    void endImage();

  private:
    digitalWritePins _ChipSelectPin;
    bool _inBurst = false;
    unsigned long _lastBurst = 0;
    unsigned long lastTime = 0;
    byte adns_read_reg(byte reg_addr);
    void adns_write_reg(byte reg_addr, byte data);
    void adns_upload_firmware();
    SPIClass *spi;
    IO *io;
};

#endif