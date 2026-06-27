#include "LineDetection.h"

LineDetection::LineDetection(LineData *lineData, ADC108S102 *primaryAdc_A, ADC108S102 *primaryAdc_B, ADC108S102 *primaryAdc_C, ADC108S102 *primaryAdc_D, ADC108S102 *outerAdc) {
  this->lineData = lineData;
  this->primaryAdc_A = primaryAdc_A;
  this->primaryAdc_B = primaryAdc_B;
  this->primaryAdc_C = primaryAdc_C;
  this->primaryAdc_D = primaryAdc_D;
  this->outerAdc = outerAdc;
}

void LineDetection::init() {
  primaryAdc_A->init();
  primaryAdc_B->init();
  primaryAdc_C->init();
  primaryAdc_D->init();
  outerAdc->init();
  
  
  
}

void LineDetection::read() {
  #if(ENABLE_LINE)
    readAdcs();
    
    lineData->present = false;

    for(int i = 0; i < 32; i++) {
      lineData->activeSensors[i] = false;
    }

    #if(ENABLE_OUTER_RING)
      bool outerActivatedSensors[8] = {0, 0, 0, 0, 0, 0, 0, 0};
      for(int i = 0; i < 8; i++) {
        lineData->outerActiveSensors[i] = false;
      }
      for(int i = 0; i < 8; i++) {
        Serial.print(outerFaultySensors[i]);
        if(outerAdcValues[i] > outerAdcThresholds[i] && !outerFaultySensors[i]) {
          outerActivatedSensors[i] = true;
          lineData->outerActiveSensors[i] = true;
          lineData->present = true;
        }
      }
    #endif
    #if(ENABLE_MAIN_RING)
      bool primaryActivatedSensors[PRIMARY_RING_SIZE] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      for(int i = 0; i < PRIMARY_RING_SIZE; i++) {
        if(primaryAdcValues[i] > primaryThresholds[i] && !primaryFaultySensors[i]) {
          primaryActivatedSensors[i] = true;
          lineData->activeSensors[i] = true;
          lineData->present = true;
        }
        
      }
    #endif

    if(lineData->present == true) {
      
      

      int firstActive = -1;
      int lastActive = -1;
      float Line_Angle = 0.0;
      
  
      
      for (int i = 0; i < PRIMARY_RING_SIZE; i++) {
        if (primaryActivatedSensors[i])
        {
          
          if (firstActive == -1)
          {
            firstActive = i;
          }
          lastActive = i;
        }
      }
      #if(ENABLE_OUTER_RING)
      if(firstActive == -1 && ENABLE_OUTER_RING) {
        int Counter = 0;
        float xSum = 0;
        float ySum = 0;
        for(int i = 0; i < 8; i++) {
          if(outerActivatedSensors[i]) {
            xSum += outerRingXPositions[i];
            ySum += outerRingYPositions[i];
            Counter++; 
          }
        }
        if(Counter > 0) {
          Line_Angle = atan2(ySum, xSum);
          Line_Angle = Line_Angle * 180.0 / PI + 180.0;
          if(Line_Angle > 180) {Line_Angle -= 360;}
          Serial.print("-------Angle: "); Serial.println(Line_Angle);
          lineData->angle = Line_Angle;
          return;
        }
      }
      #endif

      if(lastActive - firstActive == 16)
      {
        Line_Angle = lineData->lastAngle;
        lineData->angle = Line_Angle;
      }

      if(firstActive == 0 && lastActive == 31)
      {
        bool last_sensor_active = true;
        for(int i=30; i>=0; i--)
        {
          bool sensor_active = primaryAdcValues[i] > primaryThresholds[i];

          if(!last_sensor_active && sensor_active)
          {
            lastActive = i;
            break;
          }

          last_sensor_active = sensor_active;
        }
      }

      
      float x_sum = primaryRingXPositions[firstActive] + primaryRingXPositions[lastActive];
      float y_sum = primaryRingYPositions[firstActive] + primaryRingYPositions[lastActive];

      Line_Angle = atan2(y_sum, x_sum);
      Line_Angle = Line_Angle * 180.0 / PI + 180.0;
      if(Line_Angle > 180) {Line_Angle -= 360;}
      
      if(lineData->lastAngle != -999.9)
      {
        float line_angle_diff = fabsf(Line_Angle - lineData->lastAngle);
        
        if(line_angle_diff > 200) {line_angle_diff = 360 - line_angle_diff;}
        if(line_angle_diff > 120 && line_angle_diff < 990.F)
        {
          lineData->outside = !lineData->outside;
        }
      }
      lineData->lastAngle = Line_Angle;
      if(lineData->outside) {
        Line_Angle += 180;
        if(Line_Angle > 180) {Line_Angle -= 360;}
        lineData->angle = Line_Angle;
      }else {
        lineData->angle = Line_Angle;
      }
      
    }else {
      if(lineData->outside) { 
        lineData->present = true;
      }
      lineData->lastAngle = -999.9;
      
      lineData->first = true;
      
      
      
      
    }
  #else
    lineData->angle = 0;
    lineData->distance = 0;
    lineData->firstAngle = 0;
    lineData->lastAngle = 0;
    lineData->present = false;
    lineData->first = true;
    lineData->outside = false;
    lineData->lastChange = false;
    lineData->outsideCounter = 0;
  #endif
}

LineData LineDetection::get() {
  return *lineData;
}

void LineDetection::calibrate() {
  readAdcs();
  for(int i = 0; i < 32; i++) {
    if(primaryAdcValues[i] > primaryMaxThresholds[i]) {
      primaryMaxThresholds[i] = primaryAdcValues[i];
    }else if(primaryAdcValues[i] < primaryMinThresholds[i] || primaryMinThresholds[i] == 0) {
      primaryMinThresholds[i] = primaryAdcValues[i];
    }
    primaryThresholds[i] = (primaryMaxThresholds[i] + primaryMinThresholds[i]) / 1.8;  ;
    primaryFaultySensors[i] = primaryMaxThresholds[i] - primaryMinThresholds[i] < LINE_SENSOR_FAULT_THRESHOLD;
    
  }

  for(int i = 0; i < 8; i++) {
    if(outerAdcValues[i] > outerAdcMaxThresholds[i]) {
      outerAdcMaxThresholds[i] = outerAdcValues[i];
    }else if(outerAdcValues[i] < outerAdcMinThresholds[i] || outerAdcMinThresholds[i] == 0) {
      outerAdcMinThresholds[i] = outerAdcValues[i];
    }
    outerAdcThresholds[i] = (outerAdcMinThresholds[i] + outerAdcMaxThresholds[i]) / 2;
    outerFaultySensors[i] = outerAdcMaxThresholds[i] - outerAdcMinThresholds[i] < LINE_SENSOR_FAULT_THRESHOLD;
    
  }
}

void LineDetection::resetLineThresholds(){
  for(int i = 0; i < 32; i++){
    primaryThresholds[i] = 800;
    primaryFaultySensors[i] = false;
  }

  for(int i = 0; i < 8; i++){
    outerAdcThresholds[i] = 600;
    outerFaultySensors[i] = false;
  }
}

void LineDetection::readAdcs() {
  primaryAdc_A->read();
  primaryAdc_B->read();
  primaryAdc_C->read();
  primaryAdc_D->read();
  outerAdc->read();

  for(int i = 0; i < 8; i++) {
    primaryAdcValues[i] = primaryAdc_A->getChannel(i);
    primaryAdcValues[i + 8] = primaryAdc_B->getChannel(i);
    primaryAdcValues[i + 16] = primaryAdc_C->getChannel(i);
    primaryAdcValues[i + 24] = primaryAdc_D->getChannel(i);
    outerAdcValues[i] = outerAdc->getChannel(i);
  }
  for(int i = 0; i < 32; i++) {
    lineData->primaryLineValues[i] = primaryAdcValues[i];
    if(i % 8 == 7) {
    }
  }
  for(int i = 0; i < 8; i++) {
    lineData->outerLineValues[i] = outerAdcValues[i];
  }
}