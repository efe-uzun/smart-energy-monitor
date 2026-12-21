# Smart Energy Monitor

An ESP32-based **low-voltage DC** monitoring project using the INA219 current/power monitor. The firmware samples bus voltage and current, calculates power, and integrates energy over time.

This is an educational embedded-systems project. It is designed for low-voltage DC experiments only, such as USB-powered loads and small DC circuits.

> **Safety:** This project is not designed or rated for direct connection to mains electricity (110/230 V AC). Never connect the INA219 module directly to a wall outlet or mains wiring.

## Features

- Read bus voltage, shunt voltage, current, and power using INA219.
- Calculate load voltage and power.
- Integrate measured power over time to estimate energy in Wh.
- Print measurements to the serial monitor.
- Handle sensor initialization and invalid readings.
- Configurable sampling interval and I2C pins.

## Hardware

- ESP32 development board.
- INA219 breakout module.
- Low-voltage DC source and a suitable DC load.
- Jumper wires and breadboard as appropriate.

Use a current-limited, low-voltage DC supply for initial experiments. Keep the load current within the rating of your specific INA219 breakout board and shunt resistor.

## Wiring

Default ESP32 I2C pins:

| INA219 | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

The load and supply must be connected through the INA219 terminal block in the direction and arrangement specified by the breakout board manufacturer. See [docs/wiring.md](docs/wiring.md) before powering the circuit.

## Software setup

1. Install [Visual Studio Code](https://code.visualstudio.com/).
2. Install the PlatformIO IDE extension.
3. Clone this repository and open it in VS Code.
4. Build the `esp32dev` environment using PlatformIO.
5. Connect an ESP32 and upload when hardware is available.
6. Open the serial monitor at 115200 baud.

PlatformIO installs the library declared in `platformio.ini`.

## Measurements

The firmware reports:

- Bus voltage (V)
- Shunt voltage (mV)
- Load voltage (V), estimated as bus voltage plus shunt voltage
- Current (mA)
- Power (W)
- Accumulated energy (Wh)

Energy is estimated by numerically integrating power samples over elapsed time. It is a session total and resets when the board restarts.

## Project status

**Stage 1 — Firmware foundation:** INA219 sampling, DC power calculation, serial telemetry, and session energy integration.

Planned:
- OLED display.
- Non-volatile energy total.
- Wi-Fi telemetry and MQTT.
- Dashboard and historical charts.
- Calibration and accuracy characterization against a trusted meter.

## License

No license has been selected yet. All rights are reserved by default.
