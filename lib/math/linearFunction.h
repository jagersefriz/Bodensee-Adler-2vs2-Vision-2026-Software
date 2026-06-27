#ifndef _linearFunction_h_
#define _linearFunction_h_

#include <Arduino.h>
#include <vector>
#include <cmath>


class LinearFunction {
  public:
    LinearFunction(float m = 1, float b = 0, float xMin = 0, float xMax = 1, float yMin = 0, float yMax = 1) {
      this->m = m;
      this->b = b;
      this->xMin = xMin;
      this->xMax = xMax;
      this->yMin = yMin;
      this->yMax = yMax;
    };

    bool isIntersecting(std::vector<double> v);
    void getIntersection(std::vector<double> v, float *x, float *y);

  private:
    float xMax, xMin, yMax, yMin;
    float m, b;
};

#endif