# Measurement model and energy calculation

## Voltage

The INA219 exposes bus voltage and shunt voltage. The firmware estimates load voltage as:

`V_load = V_bus + V_shunt`

The sign convention depends on current direction and breakout-board wiring. Validate it against a trusted meter before relying on the displayed load voltage.

## Current and power

The Adafruit INA219 library provides current in milliamps and power in milliwatts. Firmware converts units as follows:

`I(A) = I(mA) / 1000`

`P(W) = P(mW) / 1000`

The current calibration profile is `setCalibration_32V_2A()`. It is a common profile, not a guarantee that every third-party module has a matching shunt resistor or safe continuous-current rating.

## Energy integration

Energy is the time integral of power. The implementation uses the trapezoidal rule between adjacent valid samples:

`E_new = E_old + ((P_previous + P_current) / 2) × Δt_hours`

For milliseconds:

`Δt_hours = elapsed_ms / 3,600,000`

The first sample establishes the baseline and contributes no energy until a second sample arrives. Unsigned timestamp subtraction handles the ESP32 `millis()` counter rollover. Invalid or negative power samples are rejected and clear the integration baseline.

The reported total is a session value stored in RAM; it resets on restart. Persistent storage and calibration against a reference meter are possible future extensions.

## Accuracy and limitations

- Accuracy depends on the INA219 silicon, breakout shunt resistor, calibration, wiring resistance, temperature, and load profile.
- Fast-changing loads can be under-sampled at a one-second interval.
- The load-voltage estimate depends on the current direction and correct VIN+/VIN- orientation.
- Software tests validate the numerical algorithm, not the sensor's physical accuracy.
