#include <TempUniformity.h>

// Illustrative only. Replace this with the Beta value for the actual NTC part.
const float NTC_BETA = 3950.0f;
TempUniformity module;

void setup() {
  Serial.begin(115200);
  if (!module.begin()) {
    Serial.println(F("Board initialisation failed."));
    while (true) {}
  }

  // PCB: 10 kOhm NTC + 10 kOhm fixed resistor, NTC connected to GND.
  // The schematic does not specify Beta; confirm it from the NTC datasheet.
  if (!module.setNtcParameters(10000.0f, NTC_BETA, 25.0f,
                               10000.0f, TU::NTC_TO_GND)) {
    Serial.println(F("Invalid NTC model."));
    while (true) {}
  }

  module.enableSensor(TU::NTC1, TU::SENSOR_CHAMBER, "Centre");
  module.enableSensor(TU::NTC2, TU::SENSOR_CHAMBER, "Top Left");
  module.enableSensor(TU::NTC3, TU::SENSOR_CHAMBER, "Top Right");
  module.enableSensor(TU::NTC9, TU::SENSOR_AMBIENT, "Ambient");
  module.setTargetTemperature(37.0f, 0.5f);
  module.setSampling(8, 100);
}

void loop() {
  module.update();
  for (uint8_t i=0; i<module.sensorCount(); ++i) {
    TU::SensorConfig config;
    TU::SensorReading reading;
    if (!module.getSensorConfig(i,config) || !module.getReading(i,reading)) continue;
    Serial.print(config.location);
    Serial.print(F(" (NTC"));
    Serial.print((uint8_t)config.sensorId+1);
    Serial.print(F("): "));
    if (reading.valid) {
      Serial.print(reading.temperatureC,2);
      Serial.println(F(" C"));
    } else {
      Serial.print(F("FAULT status="));
      Serial.println((uint8_t)reading.status);
    }
  }
  Serial.println();
  delay(1000);
}
