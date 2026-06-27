#include "circularFunction.h"

void CircularFunction::getIntersection(std::vector<double> v, float *x1, float *y1, float *x2, float *y2) {
  float x0 = v[0];
  float y0 = v[1];
  float dx = v[2];
  float dy = v[3];

  float ox = x0 - cx;
  float oy = y0 - cy;

  float a = dx*dx + dy*dy;
  float b = 2.0f * (ox*dx + oy*dy);
  float c = ox*ox + oy*oy - r*r;

  float discriminant = b*b - 4*a*c;

  if (discriminant < 0) {
    *x1 = *y1 = *x2 = *y2 = NAN;
    return;
  }

  float sqrtD = std::sqrt(discriminant);

  float t1 = (-b - sqrtD) / (2*a);
  float t2 = (-b + sqrtD) / (2*a);

  *x1 = x0 + t1 * dx;
  *y1 = y0 + t1 * dy;

  *x2 = x0 + t2 * dx;
  *y2 = y0 + t2 * dy;
}

bool CircularFunction::isIntersecting(std::vector<double> v)
{
  float x1, y1, x2, y2;

  getIntersection(v, &x1, &y1, &x2, &y2);

  bool firstValid = x1 != NULL && !y1 == NULL && x1 >= xMin && x1 <= xMax && y1 >= yMin && y1 <= yMax;

  bool secondValid = !x2 == NULL && !y2 == NULL && x2 >= xMin && x2 <= xMax && y2 >= yMin && y2 <= yMax;

  return firstValid || secondValid;
}