#include <TempUniformity.h>

// Replace with the Beta value for the exact 10 kOhm NTC part on the PCB.
// 3950 is only a placeholder until the component datasheet is confirmed.
const float NTC_BETA = 3950.0f;
TempUniformity module;
uint32_t lastSerial = 0;

void setup() {
  Serial.begin(115200);
  module.begin();

  if (!module.setNtcParameters(10000.0f, NTC_BETA, 25.0f,
                               10000.0f, TU::NTC_TO_GND)) {
    Serial.println(F("NTC configuration error."));
    while (true) {}
  }

  // Select physical inputs already wired to the PCB multiplexer.
  module.enableSensor(TU::NTC1, TU::SENSOR_CHAMBER, "Centre");
  module.enableSensor(TU::NTC2, TU::SENSOR_CHAMBER, "Top Left");
  module.enableSensor(TU::NTC3, TU::SENSOR_CHAMBER, "Top Right");
  module.enableSensor(TU::NTC4, TU::SENSOR_CHAMBER, "Bottom Left");
  module.enableSensor(TU::NTC5, TU::SENSOR_CHAMBER, "Bottom Right");
  module.enableSensor(TU::NTC9, TU::SENSOR_AMBIENT, "Ambient");

  module.setTargetTemperature(37.0f, 0.5f);
  module.setSampling(8, 120);
  Serial.println(F("Temperature Uniformity Module ready."));
  Serial.println(F("OLED: OK cycles pages; UP/DOWN changes target on settings page."));
  Serial.println(F("On settings page, OK starts/stops warm-up and SD logging."));
}

void loop() {
  module.update();
  module.updateUserInterface();

  if (millis() - lastSerial >= 1000) {
    lastSerial = millis();
    for (uint8_t i = 0; i < module.sensorCount(); ++i) {
      TU::SensorConfig config;
      TU::SensorReading reading;
      if (!module.getSensorConfig(i, config) || !module.getReading(i, reading)) continue;

      Serial.print(config.location);
      Serial.print(F(" (NTC"));
      Serial.print((uint8_t)config.sensorId + 1);
      Serial.print(F("): "));
      if (reading.valid) {
        Serial.print(reading.temperatureC, 2);
        Serial.println(F(" C"));
      } else {
        Serial.print(F("FAULT "));
        Serial.println((uint8_t)reading.status);
      }
    }

    const TU::ChamberStatistics &s = module.statistics();
    if (s.valid) {
      Serial.print(F("Chamber min=")); Serial.print(s.minimumC, 2);
      Serial.print(F(" max=")); Serial.print(s.maximumC, 2);
      Serial.print(F(" avg=")); Serial.print(s.averageC, 2);
      Serial.print(F(" spread=")); Serial.println(s.spreadC, 2);
    } else {
      Serial.println(F("No valid chamber readings."));
    }

    const TU::WarmupResult &w = module.warmupResult();
    if (w.targetReached) {
      Serial.print(F("First target entry (s): "));
      Serial.println(w.timeToFirstTargetMs / 1000.0f, 1);
    }
    if (w.stable) {
      Serial.print(F("Stable target reached (s): "));
      Serial.println(w.timeToStableMs / 1000.0f, 1);
    }
    Serial.println();
  }
}
