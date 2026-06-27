#ifndef _object_h
#define _object_h

#include <Arduino.h>

class Object {
  public:
    Object() {};

    Object(float x = 0, float y = 0, float s = 0, float dx = 0, float dy = 0) {
      xPos = x;
      yPos = y;
      speed = s;
      deltaX = dx;
      deltaY = dy;
    };

    float xPos = 0;
    float yPos = 0;

    float lastXPos = 0;
    float lastYPos = 0;

    float speed = 0;
    float deltaX = 0;
    float deltaY = 0;
    float movement[2] = {0, 0};
    

  private:

};

class Robot : public Object {
  public:
    Robot(float x = 0, float y = 0, float s = 0, float dx = 0, float dy = 0) : Object(x, y, s, dx, dy) {};
    bool present = false;

  private:

};

#endif