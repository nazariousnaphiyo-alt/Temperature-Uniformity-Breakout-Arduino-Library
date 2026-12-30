#include <TempUniformity.h>

// Example pin assignments only. Match these to the controller wiring.
const uint8_t MUX_SIG = A0;
const uint8_t MUX_S0 = 2;
const uint8_t MUX_S1 = 3;
const uint8_t MUX_S2 = 4;
const uint8_t MUX_S3 = 5;

// Replace the example Beta value with the value from the actual NTC datasheet
// or a calibration process before relying on the reported temperatures.
const float NTC_R0_OHMS = 10000.0f;
const float NTC_BETA = 3950.0f; // illustrative only
const float NTC_T0_C = 25.0f;
const float DIVIDER_RESISTOR_OHMS = 10000.0f;

TempUniformity module;

void setup() {
  Serial.begin(115200);

  if (!module.begin(MUX_SIG, MUX_S0, MUX_S1, MUX_S2, MUX_S3)) {
    Serial.println(F("ERROR: multiplexer initialisation failed."));
    while (true) {}
  }

  // The selected divider orientation must match the actual PCB circuit.
  module.addSensor(0, TU::SENSOR_CHAMBER, "Centre",
                   NTC_R0_OHMS, NTC_BETA, NTC_T0_C,
                   DIVIDER_RESISTOR_OHMS, TU::NTC_TO_GND);

  module.addSensor(1, TU::SENSOR_CHAMBER, "Top Left",
                   NTC_R0_OHMS, NTC_BETA, NTC_T0_C,
                   DIVIDER_RESISTOR_OHMS, TU::NTC_TO_GND);

  module.addSensor(8, TU::SENSOR_AMBIENT, "Room",
                   NTC_R0_OHMS, NTC_BETA, NTC_T0_C,
                   DIVIDER_RESISTOR_OHMS, TU::NTC_TO_GND);

  module.setSampling(5, 80);
}

void loop() {
  module.update();

  for (uint8_t i = 0; i < module.sensorCount(); ++i) {
    TU::SensorConfig config;
    TU::SensorReading reading;

    if (!module.getSensorConfig(i, config) ||
        !module.getReading(i, reading)) {
      continue;
    }

    Serial.print(config.location);
    Serial.print(F(" | "));

    if (reading.valid) {
      Serial.print(reading.temperatureC, 2);
      Serial.println(F(" C"));
    } else {
      Serial.print(F("Sensor error, status="));
      Serial.println((uint8_t)reading.status);
    }
  }

  Serial.println();
  delay(1000);
}
