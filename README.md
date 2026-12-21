# Smart Energy Monitor

An ESP32 + INA219 project for monitoring **low-voltage DC** electrical loads. It measures bus voltage and current, reports power, and estimates energy consumption over time.

The firmware is designed around a small, testable energy-calculation module. A deterministic Python simulator and native C++ unit tests make the core software testable without physical hardware.

> **Electrical safety:** This project is for low-voltage DC experiments only. It is not designed, isolated, or rated for mains electricity. Never connect an INA219 breakout directly to 110/230 V AC, a wall outlet, or mains wiring.

## Features

- INA219 sensor integration over I2C.
- Bus voltage, shunt voltage, load voltage, current, and power measurements.
- Session energy estimation in Wh using trapezoidal numerical integration.
- JSON Lines telemetry over the serial port (115200 baud).
- Invalid/reverse-power sample handling and `millis()` rollover-safe integration.
- Native C++ unit tests for the energy calculation module.
- Hardware-free Python telemetry simulator with CSV output.
- GitHub Actions for ESP32 compilation and automated tests.

## Hardware target

- ESP32 DevKit-compatible board.
- INA219 breakout module with a known shunt-resistor/current rating.
- Current-limited low-voltage DC source and a suitable DC load.
- Jumper wires.

### I2C wiring

| INA219 | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

Connect the source and load through the INA219's VIN+ and VIN- terminals following the documentation for the exact breakout board. See [docs/wiring.md](docs/wiring.md). Start with a low-voltage, current-limited supply and a small load.

## Repository structure

```text
.
├── .github/workflows/build.yml
├── docs/
│   ├── calculations.md
│   ├── testing.md
│   └── wiring.md
├── include/
│   └── energy_accumulator.h
├── src/
│   └── main.cpp
├── test/
│   └── test_energy_accumulator/
│       └── test_main.cpp
├── tests/
│   └── test_simulator.py
├── tools/
│   └── simulate.py
└── platformio.ini
```

## Build the ESP32 firmware

1. Install [Visual Studio Code](https://code.visualstudio.com/) and the PlatformIO IDE extension, or install PlatformIO Core.
2. Clone this repository.
3. Open the repository folder.
4. Build the `esp32dev` environment:

```bash
pio run -e esp32dev
```

5. When an ESP32 and INA219 are available, connect the board, upload the firmware, and open the serial monitor at 115200 baud.

The firmware uses the common INA219 32 V / 2 A calibration profile. Confirm that this is appropriate for the specific breakout board before use.

## Run without hardware

Generate example CSV measurements using Python 3:

```bash
python tools/simulate.py --duration 60 --interval 1
```

The simulator produces synthetic values for a nominal 12 V load. These are demonstration data, not sensor readings.

## Tests

Run native C++ unit tests without an ESP32:

```bash
pio test -e native
```

Run Python simulator tests:

```bash
python -m unittest discover -s tests -v
```

See [docs/testing.md](docs/testing.md) for details. GitHub Actions runs the ESP32 build and both test suites automatically on pushes to `main`.

## Measurement model and limitations

- Load voltage is estimated from bus voltage and shunt voltage; sign conventions depend on current direction and module wiring.
- Power is taken from the INA219 library's power register calculation.
- Energy is integrated between valid samples using the trapezoidal rule.
- The energy total is held in RAM and resets when the ESP32 restarts.
- Accuracy depends on the breakout's shunt resistor, calibration, wiring, temperature, and sampling behavior.
- Native tests and simulation validate software calculations; they do not validate physical sensor accuracy or electrical safety.

More detail: [docs/calculations.md](docs/calculations.md).

## Project status

**Software implementation:** firmware source, energy calculation module, native unit tests, Python simulator, documentation, and CI configuration are in the repository.

**Hardware validation:** pending a physical ESP32 + INA219 setup. No physical measurements or hardware test results are claimed.

## License

No open-source license has been selected. All rights reserved by default.
