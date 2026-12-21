# Testing and hardware-free demo

The repository contains two independent validation paths:

## 1. Native C++ unit tests

The energy integration logic is isolated in `include/energy_accumulator.h`, so it can be compiled and tested on a desktop without an ESP32 or INA219 sensor.

From the repository root, run:

```bash
pio test -e native
```

The tests cover constant power, a changing load, multiple intervals, `millis()` rollover, rejected reverse/invalid power, and reset behavior.

## 2. Python telemetry simulator

Python 3 is sufficient; no third-party packages are required.

```bash
python tools/simulate.py --duration 60 --interval 1
```

The simulator emits CSV telemetry for a synthetic 12 V DC load. These values are generated examples, not physical measurements.

Run the simulator tests:

```bash
python -m unittest discover -s tests -v
```

## 3. ESP32 firmware build

Compile the actual target firmware:

```bash
pio run -e esp32dev
```

A successful compile verifies firmware compilation and dependency resolution, but does not prove sensor wiring, measurement accuracy, or real-hardware behavior.
