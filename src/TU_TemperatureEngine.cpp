#include "TU_TemperatureEngine.h"
#include <math.h>

TU_TemperatureEngine::TU_TemperatureEngine(TU_AnalogMux4067 &multiplexer,
                                           TU_SensorManager &sensors)
  : _mux(multiplexer), _sensors(sensors),
    _samples(5), _settleMicroseconds(80) {}

void TU_TemperatureEngine::setSampling(uint8_t samples,
                                       uint16_t settleMicroseconds) {
  if (samples > 0) _samples = samples;
  _settleMicroseconds = settleMicroseconds;
}

bool TU_TemperatureEngine::convertNtc(uint16_t rawADC, uint16_t adcMax,
                                      const TU::SensorConfig &config,
                                      float &temperatureC,
                                      TU::SensorStatus &status) {
  if (adcMax == 0 || rawADC > adcMax ||
      config.nominalResistanceOhms <= 0.0f || config.beta <= 0.0f ||
      config.nominalTemperatureC <= -273.15f ||
      config.seriesResistanceOhms <= 0.0f ||
      (config.divider != TU::NTC_TO_GND && config.divider != TU::NTC_TO_VCC)) {
    status = TU::SENSOR_INVALID_CONFIGURATION;
    return false;
  }

  // Rail readings indicate an open or short circuit. Which rail means which
  // fault depends on the orientation of the NTC in the divider.
  if (rawADC == 0 || rawADC >= adcMax) {
    const bool lowRail = (rawADC == 0);
    const bool openCircuit =
      (config.divider == TU::NTC_TO_GND) ? !lowRail : lowRail;
    status = openCircuit ? TU::SENSOR_OPEN_CIRCUIT : TU::SENSOR_SHORT_CIRCUIT;
    return false;
  }

  float resistance = 0.0f;
  if (config.divider == TU::NTC_TO_GND) {
    resistance = config.seriesResistanceOhms *
                 ((float)rawADC / (float)(adcMax - rawADC));
  } else {
    resistance = config.seriesResistanceOhms *
                 ((float)(adcMax - rawADC) / (float)rawADC);
  }

  if (resistance <= 0.0f || !isfinite(resistance)) {
    status = TU::SENSOR_INVALID_TEMPERATURE;
    return false;
  }

  const float nominalKelvin = config.nominalTemperatureC + 273.15f;
  const float inverseKelvin = (1.0f / nominalKelvin) +
    (log(resistance / config.nominalResistanceOhms) / config.beta);
  if (inverseKelvin <= 0.0f || !isfinite(inverseKelvin)) {
    status = TU::SENSOR_INVALID_TEMPERATURE;
    return false;
  }

  temperatureC = (1.0f / inverseKelvin) - 273.15f;
  if (!isfinite(temperatureC)) {
    status = TU::SENSOR_INVALID_TEMPERATURE;
    return false;
  }

  status = TU::SENSOR_OK;
  return true;
}

bool TU_TemperatureEngine::update() {
  if (!_mux.isReady()) return false;

  const uint8_t count = _sensors.count();
  if (count == 0) return false;

  bool allReadingsAcquired = true;

  for (uint8_t i = 0; i < count; ++i) {
    TU::SensorConfig config;
    TU::SensorReading reading;

    if (!_sensors.getConfig(i, config)) {
      allReadingsAcquired = false;
      continue;
    }

    uint16_t raw = 0;
    if (!_mux.readChannel(config.muxChannel, raw, _samples, _settleMicroseconds)) {
      reading.rawADC = 0;
      reading.temperatureC = NAN;
      reading.status = TU::SENSOR_INVALID_TEMPERATURE;
      reading.valid = false;
      _sensors.setReading(i, reading);
      allReadingsAcquired = false;
      continue;
    }

    reading.rawADC = raw;
    reading.valid = convertNtc(raw, _mux.adcMaximum(), config,
                               reading.temperatureC, reading.status);
    _sensors.setReading(i, reading);
    if (!reading.valid) allReadingsAcquired = false;
  }

  return allReadingsAcquired;
}
