# Wiring: ESP32 and INA219

## I2C connections

| INA219 pin | ESP32 pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

The default firmware initializes I2C on GPIO 21 (SDA) and GPIO 22 (SCL).

## DC measurement path

Connect the DC source and load to the INA219 screw terminals exactly as labeled on your particular breakout board. On common Adafruit-style boards, the supply side is marked VIN+ and the load side VIN-. Current flows from VIN+ through the shunt to VIN- and then to the load.

Always confirm terminal labels and the board manufacturer's wiring diagram before connecting power. Board layouts and terminal markings can vary.

## Safety checklist

- Use low-voltage DC only for this project.
- Do not connect the INA219 to mains AC or wall-outlet wiring.
- Start with a current-limited DC supply and a small load.
- Do not exceed the voltage, current, or power rating of the breakout board or shunt resistor.
- Disconnect power before changing wiring.
- Avoid short circuits; verify polarity and wiring before powering the circuit.
- Do not assume a module's advertised maximum current is safe for continuous operation without checking its shunt and thermal limits.
