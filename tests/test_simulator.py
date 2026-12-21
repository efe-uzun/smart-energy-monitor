import unittest

from tools.simulate import generate_samples


class SimulatorTests(unittest.TestCase):
    def test_generates_initial_and_final_samples(self):
        rows = list(generate_samples(10, 3))
        self.assertEqual(rows[0]["time_s"], 0.0)
        self.assertEqual(rows[-1]["time_s"], 10.0)

    def test_energy_is_monotonic_for_positive_load(self):
        rows = list(generate_samples(20, 2))
        energies = [row["energy_wh"] for row in rows]
        self.assertTrue(all(a <= b for a, b in zip(energies, energies[1:])))
        self.assertGreater(energies[-1], 0.0)

    def test_energy_uses_trapezoidal_integration(self):
        rows = list(generate_samples(10, 10))
        expected = (rows[0]["power_w"] + rows[1]["power_w"]) / 2.0 * 10 / 3600
        self.assertAlmostEqual(rows[-1]["energy_wh"], expected, places=10)

    def test_invalid_arguments_raise(self):
        with self.assertRaises(ValueError):
            list(generate_samples(0, 1))
        with self.assertRaises(ValueError):
            list(generate_samples(10, 0))


if __name__ == "__main__":
    unittest.main()
