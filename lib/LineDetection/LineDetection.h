#ifndef _LineDetection_h
#define _LineDetection_h

#include <Arduino.h>
#include "adc108s102.h"
#include "settings.h"

#define PRIMARY_RING_SIZE 32

struct LineData {
  float angle = 0;
  float distance = 0;
  float firstAngle = 0;
  float lastAngle = 0;
  bool present = false;
  bool first = true;
  bool outside = false;
  bool lastChange = false;
  int outsideCounter = 0;

  int primaryLineValues[32] = {0};
  int outerLineValues[8] = {0};

  bool activeSensors[32] = {0};
  bool outerActiveSensors[8] = {0};
};

class LineDetection {
  public:
    LineDetection(LineData *lineData, ADC108S102 *primaryAdc_A, ADC108S102 *primaryAdc_B, ADC108S102 *primaryAdc_C, ADC108S102 *primaryAdc_D, ADC108S102 *outerAdc);
    void init();
    void read();
    void calibrate();
    void resetLineThresholds();
    LineData get();

  private:
    void readAdcs();

    LineData *lineData;
    ADC108S102 *primaryAdc_A;
    ADC108S102 *primaryAdc_B;
    ADC108S102 *primaryAdc_C;
    ADC108S102 *primaryAdc_D;
    ADC108S102 *outerAdc;

    int primaryAdcValues[PRIMARY_RING_SIZE] = {0};
    int outerAdcValues[8] = {0};

    int primaryThresholds[PRIMARY_RING_SIZE] = {800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800, 800};
    int outerAdcThresholds[8] = {600, 600, 600, 600, 600, 600, 600, 600};

    int primaryMinThresholds[PRIMARY_RING_SIZE] = {0};
    int outerAdcMinThresholds[8] = {0};

    int primaryMaxThresholds[PRIMARY_RING_SIZE] = {0};
    int outerAdcMaxThresholds[8] = {0};

    float primaryRingXPositions[32] = {0.0000463287, 0.19513, 0.382715, 0.555594, 0.707123, 0.831479, 0.923884, 0.980786, 1, 0.980786, 0.923884, 0.831479, 0.707123, 0.555594, 0.382715, 0.19513, 0.0000463287, -0.195039, -0.38263, -0.555517, -0.707058, -0.831428, -0.923849, -0.980768, -1, -0.980805, -0.923919, -0.831531, -0.707189, -0.555672, -0.382801, -0.195221};
    float primaryRingYPositions[32] = {1, 0.980777, 0.923866, 0.831454, 0.70709, 0.555556, 0.382673, 0.195085, 0, -0.195085, -0.382673, -0.555556, -0.70709, -0.831454, -0.923866, -0.980777, -1, -0.980795, -0.923902, -0.831505, -0.707156, -0.555633, -0.382758, -0.195175, -0.0000926574, 0.194994, 0.382587, 0.555479, 0.707025, 0.831402, 0.923831, 0.980759};

    float outerRingXPositions[8] = {0.2419, 0, -0.2419, -0.9659, -0.9659, -0.2419, 0, 0.2419};
    float outerRingYPositions[8] = {-0.9703, -1, -0.9703, -0.2588, 0.2588, 0.9703, 1, 0.9703};

    bool primaryFaultySensors[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    bool outerFaultySensors[8] = {0, 0, 0, 0, 0, 0, 0, 0};
};

#endif