#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_INA219.h>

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

unsigned long lastSampleMs = 0;
unsigned long previousEnergyMs = 0;
double accumulatedEnergyWh = 0.0;\nfloat previousPowerW = 0.0f;\nbool hasPreviousPower = false;

void printMeasurement(float busVoltageV,
                      float shuntVoltageMv,
                      float currentMa,
                      float powerMw,
                      double energyWh) {
  const float loadVoltageV = busVoltageV + (shuntVoltageMv / 1000.0f);
  const float powerW = powerMw / 1000.0f;

  Serial.println("----- DC Energy Monitor -----");
  Serial.printf("Bus voltage:   %.3f V\n", busVoltageV);
  Serial.printf("Shunt voltage: %.3f mV\n", shuntVoltageMv);
  Serial.printf("Load voltage:  %.3f V\n", loadVoltageV);
  Serial.printf("Current:       %.2f mA\n", currentMa);
  Serial.printf("Power:         %.3f W\n", powerW);
  Serial.printf("Energy:        %.6f Wh\n", energyWh);
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("Smart Energy Monitor starting...");
  Serial.println("Low-voltage DC measurements only.");

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  if (!ina219.begin()) {
    Serial.println("ERROR: INA219 not found. Check power, SDA, SCL and GND.");
    while (true) {
      delay(1000);
    }
  }

  // Default INA219 calibration is suitable for many breakout boards.
  // Verify the shunt value and current rating of your specific module.
  ina219.setCalibration_32V_2A();

  previousEnergyMs = millis();
  lastSampleMs = previousEnergyMs;

  Serial.println("INA219 initialized.");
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
    Serial.println("WARNING: Invalid INA219 measurement; sample skipped.");
    previousEnergyMs = now;
    return;
  }

  const float powerW = powerMw / 1000.0f;
  const unsigned long elapsedMs = now - previousEnergyMs;
  previousEnergyMs = now;

  // Trapezoidal integration estimates the average power between samples.
  if (hasPreviousPower) {
    const double averagePowerW =
        (static_cast<double>(previousPowerW) + static_cast<double>(powerW)) / 2.0;
    accumulatedEnergyWh +=
        (averagePowerW * static_cast<double>(elapsedMs)) / 3600000.0;
  }
  previousPowerW = powerW;
  hasPreviousPower = true;

  printMeasurement(busVoltageV, shuntVoltageMv, currentMa,
                   powerMw, accumulatedEnergyWh);
}
