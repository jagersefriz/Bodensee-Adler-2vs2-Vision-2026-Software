#include "linearFunction.h"

bool LinearFunction::isIntersecting(std::vector<double> v) {
  float x, y;
  getIntersection(v, &x, &y);

  if (x == NULL || x == NULL) {
    return false;
  }

  return (x >= xMin && x <= xMax && y >= yMin && y <= yMax);
}

void LinearFunction::getIntersection(std::vector<double> v, float *x, float *y) {
  float x0 = v[0];
  float y0 = v[1];
  float dx = v[2];
  float dy = v[3];

  float denominator = dy - m * dx;

  if (std::abs(denominator) < 1e-6) {
    *x = NULL;
    *y = NULL;
    return;
  }

  float t = (m * x0 + b - y0) / denominator;

  *x = x0 + t * dx;
  *y = y0 + t * dy;
}