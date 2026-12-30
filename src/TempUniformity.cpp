#include "TempUniformity.h"

TempUniformity::TempUniformity()
  : _temperatureEngine(_multiplexer, _sensors) {}

bool TempUniformity::begin(uint8_t signalPin, uint8_t s0Pin, uint8_t s1Pin,
                           uint8_t s2Pin, uint8_t s3Pin, uint16_t adcMax) {
  _sensors.clear();
  return _multiplexer.begin(signalPin, s0Pin, s1Pin, s2Pin, s3Pin, adcMax);
}

bool TempUniformity::addSensor(uint8_t muxChannel, TU::SensorRole role,
                               const char *location, float nominalResistanceOhms,
                               float beta, float nominalTemperatureC,
                               float seriesResistanceOhms,
                               TU::DividerOrientation divider) {
  return _sensors.addSensor(muxChannel, role, location,
                            nominalResistanceOhms, beta,
                            nominalTemperatureC, seriesResistanceOhms,
                            divider);
}

void TempUniformity::setSampling(uint8_t samples, uint16_t settleMicroseconds) {
  _temperatureEngine.setSampling(samples, settleMicroseconds);
}

bool TempUniformity::update() {
  return _temperatureEngine.update();
}

uint8_t TempUniformity::sensorCount() const {
  return _sensors.count();
}

bool TempUniformity::getSensorConfig(uint8_t index, TU::SensorConfig &config) const {
  return _sensors.getConfig(index, config);
}

bool TempUniformity::getReading(uint8_t index, TU::SensorReading &reading) const {
  return _sensors.getReading(index, reading);
}
