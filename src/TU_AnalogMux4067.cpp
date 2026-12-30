#include "TU_AnalogMux4067.h"

TU_AnalogMux4067::TU_AnalogMux4067()
  : _signalPin(0), _adcMax(1023), _ready(false) {
  for (uint8_t i = 0; i < 4; ++i) _selectPins[i] = 0;
}

bool TU_AnalogMux4067::begin(uint8_t signalPin, uint8_t s0Pin,
                             uint8_t s1Pin, uint8_t s2Pin,
                             uint8_t s3Pin, uint16_t adcMax) {
  if (adcMax == 0 || signalPin == s0Pin || signalPin == s1Pin ||
      signalPin == s2Pin || signalPin == s3Pin ||
      s0Pin == s1Pin || s0Pin == s2Pin || s0Pin == s3Pin ||
      s1Pin == s2Pin || s1Pin == s3Pin || s2Pin == s3Pin) {
    _ready = false;
    return false;
  }

  _signalPin = signalPin;
  _selectPins[0] = s0Pin;
  _selectPins[1] = s1Pin;
  _selectPins[2] = s2Pin;
  _selectPins[3] = s3Pin;
  _adcMax = adcMax;

  for (uint8_t i = 0; i < 4; ++i) {
    pinMode(_selectPins[i], OUTPUT);
    digitalWrite(_selectPins[i], LOW);
  }

  pinMode(_signalPin, INPUT);
  _ready = true;
  return true;
}

bool TU_AnalogMux4067::readChannel(uint8_t channel, uint16_t &rawValue,
                                   uint8_t samples, uint16_t settleMicroseconds) {
  if (!_ready || channel > 15 || samples == 0) return false;

  for (uint8_t bit = 0; bit < 4; ++bit) {
    digitalWrite(_selectPins[bit], (channel >> bit) & 0x01);
  }

  delayMicroseconds(settleMicroseconds);

  // Discard the first conversion after switching channels to reduce mux settling artefacts.
  analogRead(_signalPin);

  uint32_t total = 0;
  for (uint8_t i = 0; i < samples; ++i) {
    total += (uint16_t)analogRead(_signalPin);
  }

  rawValue = (uint16_t)(total / samples);
  return rawValue <= _adcMax;
}

uint16_t TU_AnalogMux4067::adcMaximum() const {
  return _adcMax;
}

bool TU_AnalogMux4067::isReady() const {
  return _ready;
}
