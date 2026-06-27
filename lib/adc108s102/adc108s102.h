#ifndef ADC108S102_H
#define ADC108S102_H

#include <Arduino.h>
#include <SPI.h>
#include "TCA9534.h"
#include "io.h"

class ADC108S102
{
  public:
    ADC108S102(SPIClass *spi, IO *io, digitalWritePins cs);
    void init();
    void read();
    uint16_t getChannel(int channel);

  private:
    IO *io;
    uint16_t adcValue[8];
    SPISettings spi_settings = SPISettings(16000000, MSBFIRST, SPI_MODE3);
    SPIClass *spi;
    digitalWritePins cs;
    uint8_t message[8] = {8, 16, 24, 32, 40, 48, 56, 0};
    uint8_t portexpanderMessage[8] = {0b11111110, 0b11111101, 0b11111011, 0b11110111, 0b11101111, 0b11011111, 0b10111111, 0b01111111};
};

#endif
