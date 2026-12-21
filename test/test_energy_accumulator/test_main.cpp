#include <unity.h>
#include "energy_accumulator.h"

void test_constant_power_integration() {
  EnergyAccumulator meter;
  TEST_ASSERT_TRUE(meter.addSample(10.0f, 0U));
  TEST_ASSERT_TRUE(meter.addSample(10.0f, 3600000U));
  TEST_ASSERT_FLOAT_WITHIN(0.00001f, 10.0f, static_cast<float>(meter.energyWh()));
}

void test_linear_ramp_uses_trapezoidal_average() {
  EnergyAccumulator meter;
  TEST_ASSERT_TRUE(meter.addSample(0.0f, 0U));
  TEST_ASSERT_TRUE(meter.addSample(20.0f, 3600000U));
  TEST_ASSERT_FLOAT_WITHIN(0.00001f, 10.0f, static_cast<float>(meter.energyWh()));
}

void test_multiple_intervals_accumulate() {
  EnergyAccumulator meter;
  TEST_ASSERT_TRUE(meter.addSample(4.0f, 0U));
  TEST_ASSERT_TRUE(meter.addSample(4.0f, 1800000U));
  TEST_ASSERT_TRUE(meter.addSample(8.0f, 3600000U));
  TEST_ASSERT_FLOAT_WITHIN(0.00001f, 5.0f, static_cast<float>(meter.energyWh()));
}

void test_millis_rollover_is_handled() {
  EnergyAccumulator meter;
  TEST_ASSERT_TRUE(meter.addSample(2.0f, 0xFFFFFF00UL));
  TEST_ASSERT_TRUE(meter.addSample(2.0f, 0x00000E00UL));
  TEST_ASSERT_FLOAT_WITHIN(0.000001f, static_cast<float>(2.0 * 3840.0 / 3600000.0),
                            static_cast<float>(meter.energyWh()));
}

void test_negative_power_is_rejected_and_baseline_cleared() {
  EnergyAccumulator meter;
  TEST_ASSERT_TRUE(meter.addSample(5.0f, 0U));
  TEST_ASSERT_FALSE(meter.addSample(-1.0f, 1000U));
  TEST_ASSERT_TRUE(meter.addSample(5.0f, 2000U));
  TEST_ASSERT_FLOAT_WITHIN(0.00001f, 0.0f, static_cast<float>(meter.energyWh()));
}

void test_reset_clears_total_and_baseline() {
  EnergyAccumulator meter;
  TEST_ASSERT_TRUE(meter.addSample(3.0f, 0U));
  TEST_ASSERT_TRUE(meter.addSample(3.0f, 3600000U));
  meter.reset();
  TEST_ASSERT_FLOAT_WITHIN(0.00001f, 0.0f, static_cast<float>(meter.energyWh()));
  TEST_ASSERT_TRUE(meter.addSample(7.0f, 7200000U));
  TEST_ASSERT_TRUE(meter.addSample(7.0f, 10800000U));
  TEST_ASSERT_FLOAT_WITHIN(0.00001f, 7.0f, static_cast<float>(meter.energyWh()));
}

void setup() {
  UNITY_BEGIN();
  RUN_TEST(test_constant_power_integration);
  RUN_TEST(test_linear_ramp_uses_trapezoidal_average);
  RUN_TEST(test_multiple_intervals_accumulate);
  RUN_TEST(test_millis_rollover_is_handled);
  RUN_TEST(test_negative_power_is_rejected_and_baseline_cleared);
  RUN_TEST(test_reset_clears_total_and_baseline);
  UNITY_END();
}

void loop() {}
