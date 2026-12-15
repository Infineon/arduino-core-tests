/**
 * @details This test suite verifies the functionality of the `pulseIn` and `pulseInLong` APIs.
 *      The test requires TEST_PIN_PULSE of the pulse_out board connected to the TEST_PIN_PULSE board2 and additionally 
 *      TEST_PIN_SYNC_IO of the pulse_out board connected to the TEST_PIN_PULSE board2 inorder to synchronize the pulse 
 *      generation and measurement.
 * 
 * @note The pulse_out test shall be started first before the pulse_in tests for proper synchronization.
 *       The pulse_out test will generate the pulses and the pulse_in test will measure them using PulseIn APIs.
 */

#include "ottu.hpp"

/* Include default board configuration */
#if !defined(TEST_PIN_PULSE) || \
    !defined(TEST_PIN_SYNC_IO)
#include "config.h"
#endif

#if defined(KIT_XMC11_BOOT_001)
#define TOLERANCE_DURATION_PERCENTAGE 30  // Due to pulse generating 12.5 micro seconds
#else
#define TOLERANCE_DURATION_PERCENTAGE 10
#endif
#define TIMEOUT_MICROSECONDS 10000000

volatile unsigned long measured_pulse_us = 0;

OTTUNITY_TEST_SETUP() {
    delay(100); // Allow time for setup to stabilize
}

OTTUNITY_TEST(pulse_pins_setup) {
    pinMode(TEST_PIN_PULSE, INPUT);

    pinMode(TEST_PIN_SYNC_IO, OUTPUT);
    digitalWrite(TEST_PIN_SYNC_IO, LOW);
}

OTTUNITY_TEST(high_pulse_duration) {
    const unsigned long test_duration_us = 1000;

    digitalWrite(TEST_PIN_SYNC_IO, HIGH);

    // Measure the pulse duration
    measured_pulse_us = pulseIn(TEST_PIN_PULSE, HIGH);

    digitalWrite(TEST_PIN_SYNC_IO, LOW);

    // Validate the pulse duration within tolerance
    float tolerance = TOLERANCE_DURATION_PERCENTAGE * test_duration_us / 100.0f;
    TEST_ASSERT_FLOAT_WITHIN(tolerance, test_duration_us, measured_pulse_us);
}

OTTUNITY_TEST(low_pulse_duration) {
    const unsigned long test_duration_us = 2000;

    digitalWrite(TEST_PIN_SYNC_IO, HIGH);

    // Measure the LOW pulse duration
    measured_pulse_us = pulseIn(TEST_PIN_PULSE, LOW, TIMEOUT_MICROSECONDS);

    digitalWrite(TEST_PIN_SYNC_IO, LOW);

    float tolerance = TOLERANCE_DURATION_PERCENTAGE * test_duration_us / 100.0f;
    TEST_ASSERT_FLOAT_WITHIN(tolerance, test_duration_us, measured_pulse_us);
}

OTTUNITY_TEST(high_pulse_long_duration) {
    const unsigned long test_duration_us = 1000;

    digitalWrite(TEST_PIN_SYNC_IO, HIGH);

    // Measure the pulse duration
    measured_pulse_us = pulseInLong(TEST_PIN_PULSE, HIGH);

    digitalWrite(TEST_PIN_SYNC_IO, LOW);

    // Validate the pulse duration within tolerance
    float tolerance = TOLERANCE_DURATION_PERCENTAGE * test_duration_us / 100.0f;
    TEST_ASSERT_FLOAT_WITHIN(tolerance, test_duration_us, measured_pulse_us);  
}

OTTUNITY_TEST(low_pulse_long_duration) {
    const unsigned long test_duration_us = 2000;

    digitalWrite(TEST_PIN_SYNC_IO, HIGH);

    // Measure the LOW pulse duration
    measured_pulse_us = pulseInLong(TEST_PIN_PULSE, LOW, TIMEOUT_MICROSECONDS);

    digitalWrite(TEST_PIN_SYNC_IO, LOW);

    float tolerance = TOLERANCE_DURATION_PERCENTAGE * test_duration_us / 100.0f;
    TEST_ASSERT_FLOAT_WITHIN(tolerance, test_duration_us, measured_pulse_us);
}

OTTUNITY_TEST(pulse_timeout) {
    digitalWrite(TEST_PIN_SYNC_IO, HIGH);

    // Measure pulse duration (expect timeout)
    measured_pulse_us = pulseIn(TEST_PIN_PULSE, HIGH, TIMEOUT_MICROSECONDS);

    digitalWrite(TEST_PIN_SYNC_IO, LOW);

    // Validate that no pulse is detected
    TEST_ASSERT_EQUAL(0, measured_pulse_us);
}

OTTUNITY_TEST(short_pulse_duration) {
    const unsigned long test_duration_us = 10;

    digitalWrite(TEST_PIN_SYNC_IO, HIGH);

    // Measure the pulse duration
    measured_pulse_us = pulseIn(TEST_PIN_PULSE, HIGH, TIMEOUT_MICROSECONDS);

    digitalWrite(TEST_PIN_SYNC_IO, LOW);

    float tolerance = TOLERANCE_DURATION_PERCENTAGE * test_duration_us / 100.0f;
    TEST_ASSERT_FLOAT_WITHIN(tolerance, test_duration_us, measured_pulse_us);
}

OTTUNITY_TEST(long_pulse_duration) {
    const unsigned long test_duration_us = 3000000;

    digitalWrite(TEST_PIN_SYNC_IO, HIGH);

    // Measure the pulse duration
    measured_pulse_us = pulseIn(TEST_PIN_PULSE, HIGH, TIMEOUT_MICROSECONDS);

    digitalWrite(TEST_PIN_SYNC_IO, LOW);

    float tolerance = TOLERANCE_DURATION_PERCENTAGE * test_duration_us / 100.0f;
    TEST_ASSERT_FLOAT_WITHIN(tolerance, test_duration_us, measured_pulse_us);
}

OTTUNITY_TEST(overlapping_pulses) {
    const unsigned long test_duration_us = 1000;

    digitalWrite(TEST_PIN_SYNC_IO, HIGH);

    // Measure the first pulse duration
    measured_pulse_us = pulseIn(TEST_PIN_PULSE, HIGH, TIMEOUT_MICROSECONDS);

    digitalWrite(TEST_PIN_SYNC_IO, LOW);

    float tolerance = TOLERANCE_DURATION_PERCENTAGE * test_duration_us / 100.0f;
    TEST_ASSERT_FLOAT_WITHIN(tolerance, test_duration_us, measured_pulse_us);
}

OTTUNITY_TEST(sync_signal_teardown) {
    digitalWrite(TEST_PIN_SYNC_IO, LOW);
}

OTTUNITY_RUN();