#define ENABLE_BNO true
#define ENABLE_CAM true
#define ENABLE_SWITCHES true
#define ENABLE_INA true
#define ENABLE_TOFS false
#define ENABLE_LIGHTBARRIER true
#define ENABLE_PMW3389 true

#define BNO_VERSION 55

    #define FIELD_LENGTH_CM 245
    #define FIELD_WIDTH_CM 180

  #define GOAL_WIDTH 60
  #define ENEMY_GOALPOST_Y 240
  #define GOAL_THRESHOLD 2

#define LINE_KEEPOUT_CM 15

  #define ENABLE_LINE true
  #define ENABLE_LIDAR_Avoidance false
  #define ENABLE_OUTER_RING true
  #define ENABLE_MAIN_RING true
  #define LINE_SENSOR_FAULT_THRESHOLD 200

  #define MAX_LINE_ASSISTANCE_SPEED 60
  #define BUFFER_ZONE 25

  #define ROLE_BALL_DISTANCE_HYSTERESIS_CM 20
  #define ROLE_GOALSIDE_MAX_DIST_DIFF_CM 25

  #define DEFENDER_MAX_Y 70
  #define DEFENDER_MIN_Y 0
