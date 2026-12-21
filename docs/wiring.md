# Wiring: ESP32 and INA219

## I2C connections

| INA219 pin | ESP32 pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

The default firmware initializes I2C on GPIO 21 (SDA) and GPIO 22 (SCL).

## DC current path

Use only a low-voltage DC source. On common INA219 breakout boards, the source positive lead connects to VIN+ and the load positive lead connects to VIN-. The load negative lead returns to the source negative terminal. Confirm the terminal labels and current direction using the documentation for the exact breakout board.

Do not infer terminal placement from a photograph or from another manufacturer's module; layouts can differ.

## Safety checklist

- Never connect this module to mains AC, wall outlets, or mains wiring.
- Use a current-limited low-voltage DC supply for initial tests.
- Start with a small load.
- Verify polarity and terminal labels before applying power.
- Do not exceed the voltage, current, power, or thermal limits of the breakout and shunt resistor.
- Disconnect the supply before changing wiring.
- Stop if the module or wiring becomes unexpectedly hot.
