#ifndef TU_ANALOG_MUX_4067_H
#define TU_ANALOG_MUX_4067_H
#include <Arduino.h>
class TU_AnalogMux4067 {
public:
  TU_AnalogMux4067();
  bool begin();
  bool readChannel(uint8_t channel, uint16_t &rawValue, uint8_t samples=5, uint16_t settleMicroseconds=100);
  uint16_t adcMaximum() const;
  bool isReady() const;
private:
  uint8_t _signalPin;
  uint8_t _selectPins[4];
  uint16_t _adcMax;
  bool _ready;
};
#endif
