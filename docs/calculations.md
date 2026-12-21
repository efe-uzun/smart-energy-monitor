# Measurement and energy calculations

## Load voltage

The INA219 measures bus voltage and shunt voltage. The firmware estimates load-side voltage as:

`V_load = V_bus + V_shunt`

The sign convention depends on current direction and the module wiring. Confirm the result against a trusted meter during calibration.

## Power

The INA219 library reports power in milliwatts. Firmware converts it to watts:

`P(W) = P(mW) / 1000`

## Energy

Energy is the time integral of power. The firmware approximates it using rectangular integration per sample:

`E(Wh) += P(W) × elapsed_ms / 3,600,000`

This is a session estimate and resets after a restart. For higher accuracy, use calibrated measurements, a stable sampling interval, and persistent storage. The current implementation uses the most recent power sample over the elapsed interval; a future improvement can retain the previous sample and apply trapezoidal integration.

## Accuracy notes

- INA219 accuracy depends on the breakout board's shunt resistor, calibration, layout, and temperature.
- The default 32 V / 2 A calibration is common but may not match every module.
- Compare readings against a trusted meter and never exceed the module's ratings.
- Energy accuracy depends on sampling interval and load dynamics.
