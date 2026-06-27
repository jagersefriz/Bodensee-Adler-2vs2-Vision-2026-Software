#ifndef _CALCULATIONS_H_
#define _CALCULATIONS_H_

#include <Arduino.h>

namespace calculations
{
  unsigned int getDigits(int number);
  int getAdaptedValue(int raw, int min, int max, bool percentage);
  uint16_t rel2abs(int relative_heading, int offset);
  int16_t angularDeviation(int ist, int soll);
  float calculateGoalAngle(float x_pos, float y_pos);
  float angularDifference(float angle1, float angle2);

  inline bool areEqualFloat(float a, float b, float precision)
  {
    return fabsf(a - b) <= precision;
  }
}

#endif