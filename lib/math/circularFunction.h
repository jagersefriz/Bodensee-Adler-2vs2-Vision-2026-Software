#ifndef _circularFunction_h_
#define _circularFunction_h_

#include <Arduino.h>
#include <vector>
#include <cmath>


class CircularFunction {
  public:
    CircularFunction(float cx = 0, float cy = 0, float r = 1, float xMin = 0, float xMax = 1, float yMin = 0, float yMax = 1) {
      this->cx = cx;
      this->cy = cy;
      this->r = r;
      this->xMin = xMin;
      this->xMax = xMax;
      this->yMin = yMin;
      this->yMax = yMax;
    };

    bool isIntersecting(std::vector<double> v);
    void getIntersection(std::vector<double> v, float *x1, float *y1, float *x2, float *y2);

  private:
    float xMax, xMin, yMax, yMin;
    float cx, cy, r;
};

#endif