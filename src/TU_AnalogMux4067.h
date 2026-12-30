#ifndef TU_ANALOG_MUX_4067_H
#define TU_ANALOG_MUX_4067_H

#include <Arduino.h>

class TU_AnalogMux4067 {
public:
  TU_AnalogMux4067();

  // Connect SIG to the Arduino analogue input and S0-S3 to four digital pins.
  bool begin(uint8_t signalPin, uint8_t s0Pin, uint8_t s1Pin,
             uint8_t s2Pin, uint8_t s3Pin, uint16_t adcMax = 1023);

  // Select one of the CD74HC4067's sixteen channels and return an averaged ADC reading.
  bool readChannel(uint8_t channel, uint16_t &rawValue,
                   uint8_t samples = 5, uint16_t settleMicroseconds = 80);

  uint16_t adcMaximum() const;
  bool isReady() const;

private:
  uint8_t _signalPin;
  uint8_t _selectPins[4];
  uint16_t _adcMax;
  bool _ready;
};

#endif
