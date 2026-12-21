#!/usr/bin/env python3
"""Deterministic, hardware-free INA219 telemetry simulator."""

import argparse
import csv
import math
import sys


def sample_at(second: float) -> dict:
    """Return a repeatable low-voltage DC load sample at a given second."""
    voltage_v = 12.0
    current_a = 0.45 + 0.15 * math.sin(second * math.pi / 10.0)
    power_w = voltage_v * current_a
    return {
        "time_s": second,
        "bus_voltage_v": voltage_v,
        "current_ma": current_a * 1000.0,
        "power_w": power_w,
    }


def generate_samples(duration_s: int, interval_s: int):
    if duration_s <= 0 or interval_s <= 0:
        raise ValueError("duration and interval must be positive integers")
    times = list(range(0, duration_s + 1, interval_s))
    if times[-1] != duration_s:
        times.append(duration_s)

    energy_wh = 0.0
    previous = None
    for second in times:
        sample = sample_at(float(second))
        if previous is not None:
            elapsed_s = second - previous["time_s"]
            average_power = (previous["power_w"] + sample["power_w"]) / 2.0
            energy_wh += average_power * elapsed_s / 3600.0
        sample["energy_wh"] = energy_wh
        yield sample
        previous = sample


def main():
    parser = argparse.ArgumentParser(
        description="Generate simulated low-voltage DC energy-monitor readings."
    )
    parser.add_argument("--duration", type=int, default=60,
                        help="simulation duration in seconds (default: 60)")
    parser.add_argument("--interval", type=int, default=1,
                        help="sample interval in seconds (default: 1)")
    args = parser.parse_args()

    writer = csv.DictWriter(
        sys.stdout,
        fieldnames=["time_s", "bus_voltage_v", "current_ma", "power_w", "energy_wh"],
    )
    writer.writeheader()
    for row in generate_samples(args.duration, args.interval):
        writer.writerow({
            key: (f"{value:.6f}" if isinstance(value, float) else value)
            for key, value in row.items()
        })


if __name__ == "__main__":
    main()
