#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_INA219.h>
#include "energy_accumulator.h"

#ifndef I2C_SDA_PIN
#define I2C_SDA_PIN 21
#endif

#ifndef I2C_SCL_PIN
#define I2C_SCL_PIN 22
#endif

#ifndef SAMPLE_INTERVAL_MS
#define SAMPLE_INTERVAL_MS 1000UL
#endif

Adafruit_INA219 ina219;
EnergyAccumulator energy;
unsigned long lastSampleMs = 0;

static void printMeasurement(float busVoltageV,
                             float shuntVoltageMv,
                             float currentMa,
                             float powerMw,
                             double energyWh,
                             unsigned long timestampMs) {
  const float loadVoltageV = busVoltageV + (shuntVoltageMv / 1000.0f);
  const float powerW = powerMw / 1000.0f;

  // One JSON object per line makes serial output easy to parse and log.
  Serial.printf(
      "{\"type\":\"measurement\",\"uptime_ms\":%lu,"
      "\"bus_voltage_v\":%.3f,\"shunt_voltage_mv\":%.3f,"
      "\"load_voltage_v\":%.3f,\"current_ma\":%.2f,"
      "\"power_w\":%.3f,\"energy_wh\":%.6f}\n",
      timestampMs, busVoltageV, shuntVoltageMv, loadVoltageV,
      currentMa, powerW, energyWh);
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("{\"type\":\"status\",\"message\":\"Smart Energy Monitor starting; low-voltage DC only.\"}");

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  if (!ina219.begin()) {
    Serial.println("{\"type\":\"error\",\"message\":\"INA219 not found; check VCC, GND, SDA and SCL.\"}");
    while (true) {
      delay(1000);
    }
  }

  // This profile is common, but must match the breakout's shunt resistor
  // and operating range. Verify the specifications of the actual module.
  ina219.setCalibration_32V_2A();

  lastSampleMs = millis();
  Serial.println("{\"type\":\"status\",\"message\":\"INA219 initialized.\"}");
}

void loop() {
  const unsigned long now = millis();
  if (now - lastSampleMs < SAMPLE_INTERVAL_MS) {
    delay(5);
    return;
  }
  lastSampleMs = now;

  const float busVoltageV = ina219.getBusVoltage_V();
  const float shuntVoltageMv = ina219.getShuntVoltage_mV();
  const float currentMa = ina219.getCurrent_mA();
  const float powerMw = ina219.getPower_mW();

  if (!isfinite(busVoltageV) || !isfinite(shuntVoltageMv) ||
      !isfinite(currentMa) || !isfinite(powerMw)) {
    Serial.println("{\"type\":\"warning\",\"message\":\"Invalid sensor sample; energy integration baseline reset.\"}");
    energy.reset();
    return;
  }

  const float powerW = powerMw / 1000.0f;
  if (!energy.addSample(powerW, static_cast<uint32_t>(now))) {
    Serial.println("{\"type\":\"warning\",\"message\":\"Negative or invalid power sample; check current direction and wiring.\"}");
    return;
  }

  printMeasurement(busVoltageV, shuntVoltageMv, currentMa,
                   powerMw, energy.energyWh(), now);
}
