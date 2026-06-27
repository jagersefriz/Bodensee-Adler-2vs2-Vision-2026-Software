#ifndef calculations_h
#define calculations_h

#include <Arduino.h>
#include <stdio.h>

namespace Calculations {
  double angularDifference(double a, double b) {
    double diff = std::fmod(a - b + 180.0, 360.0);
    if (diff < 0)
        diff += 360.0;
    return diff - 180.0;
  };
};

#endif