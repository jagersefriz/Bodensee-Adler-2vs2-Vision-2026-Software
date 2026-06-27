#include "adc108s102.h"

ADC108S102::ADC108S102(SPIClass *spi, IO *io, digitalWritePins cs) {
  this->spi = spi;
  this->io = io;
  this->cs = cs;
}

void ADC108S102::init() { 
  this->io->digitalWrite(cs, 1);
}

void ADC108S102::read() { 
  this->spi->beginTransaction(spi_settings);

  uint8_t high_Byte, low_Byte;

  this->io->digitalWrite(cs, 0);
  
  for(int i = 0; i < 8; i++)
  { 
    high_Byte = this->spi->transfer(message[i]);
    
    low_Byte  = this->spi->transfer(0);

    adcValue[i] = ((high_Byte<<6)|low_Byte);
  }

  this->io->digitalWrite(cs, 1);

  this->spi->endTransaction();
}

uint16_t ADC108S102::getChannel(int channel) {
  return adcValue[channel];
}
