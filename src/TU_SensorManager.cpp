#include "TU_SensorManager.h"
#include <string.h>
#include <math.h>

TU_SensorManager::TU_SensorManager() : _count(0) {
  clear();
}

void TU_SensorManager::clear() {
  _count = 0;
  for (uint8_t i = 0; i < TU::MAX_SENSORS; ++i) {
    _configs[i].muxChannel = 0;
    _configs[i].role = TU::SENSOR_CHAMBER;
    _configs[i].location[0] = '\0';
    _configs[i].nominalResistanceOhms = 0.0f;
    _configs[i].beta = 0.0f;
    _configs[i].nominalTemperatureC = 25.0f;
    _configs[i].seriesResistanceOhms = 0.0f;
    _configs[i].divider = TU::NTC_TO_GND;

    _readings[i].rawADC = 0;
    _readings[i].temperatureC = NAN;
    _readings[i].status = TU::SENSOR_NOT_CONFIGURED;
    _readings[i].valid = false;
  }
}

bool TU_SensorManager::addSensor(uint8_t muxChannel, TU::SensorRole role,
                                 const char *location, float nominalResistanceOhms,
                                 float beta, float nominalTemperatureC,
                                 float seriesResistanceOhms,
                                 TU::DividerOrientation divider) {
  if (_count >= TU::MAX_SENSORS || muxChannel > 15 || location == nullptr ||
      location[0] == '\\0' || !isfinite(nominalResistanceOhms) ||
      !isfinite(beta) || !isfinite(nominalTemperatureC) ||
      !isfinite(seriesResistanceOhms) || nominalResistanceOhms <= 0.0f ||
      beta <= 0.0f || nominalTemperatureC <= -273.15f ||
      seriesResistanceOhms <= 0.0f ||
      (role != TU::SENSOR_CHAMBER && role != TU::SENSOR_AMBIENT) ||
      (divider != TU::NTC_TO_GND && divider != TU::NTC_TO_VCC)) {
    return false;
  }

  for (uint8_t i = 0; i < _count; ++i) {
    if (_configs[i].muxChannel == muxChannel) return false;
  }

  TU::SensorConfig &cfg = _configs[_count];
  cfg.muxChannel = muxChannel;
  cfg.role = role;
  strncpy(cfg.location, location, TU::LABEL_LENGTH);
  cfg.location[TU::LABEL_LENGTH] = '\0';
  cfg.nominalResistanceOhms = nominalResistanceOhms;
  cfg.beta = beta;
  cfg.nominalTemperatureC = nominalTemperatureC;
  cfg.seriesResistanceOhms = seriesResistanceOhms;
  cfg.divider = divider;

  _readings[_count].rawADC = 0;
  _readings[_count].temperatureC = NAN;
  _readings[_count].status = TU::SENSOR_NOT_CONFIGURED;
  _readings[_count].valid = false;

  ++_count;
  return true;
}

uint8_t TU_SensorManager::count() const {
  return _count;
}

bool TU_SensorManager::getConfig(uint8_t index, TU::SensorConfig &config) const {
  if (index >= _count) return false;
  config = _configs[index];
  return true;
}

bool TU_SensorManager::setReading(uint8_t index, const TU::SensorReading &reading) {
  if (index >= _count) return false;
  _readings[index] = reading;
  return true;
}

bool TU_SensorManager::getReading(uint8_t index, TU::SensorReading &reading) const {
  if (index >= _count) return false;
  reading = _readings[index];
  return true;
}
