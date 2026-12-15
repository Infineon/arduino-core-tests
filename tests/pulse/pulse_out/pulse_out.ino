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

volatile unsigned long measured_pulse_us = 0;

OTTUNITY_TEST_TEAR_DOWN() {
    digitalWrite(TEST_PIN_PULSE, LOW);
    digitalWrite(TEST_PIN_SYNC_IO, LOW);
}

OTTUNITY_TEST(pulse_pins_setup) {
    pinMode(TEST_PIN_PULSE, OUTPUT);
    digitalWrite(TEST_PIN_PULSE, LOW);

    pinMode(TEST_PIN_SYNC_IO, INPUT_PULLDOWN);
}

OTTUNITY_TEST(high_pulse_duration) {
    const unsigned long test_duration_us = 1000;

    
    while (digitalRead(TEST_PIN_SYNC_IO) == LOW) {}

    delay(100);

    // Generate a HIGH pulse
    digitalWrite(TEST_PIN_PULSE, HIGH);
    delayMicroseconds(test_duration_us);
    digitalWrite(TEST_PIN_PULSE, LOW);

    while (digitalRead(TEST_PIN_SYNC_IO) == HIGH) {}
}

OTTUNITY_TEST(low_pulse_duration) {
    const unsigned long test_duration_us = 2000;

    // Generate a LOW pulse
    digitalWrite(TEST_PIN_PULSE, HIGH);
    delayMicroseconds(1000); // Add a HIGH pulse before LOW

    while (digitalRead(TEST_PIN_SYNC_IO) == LOW) {}
    delay(100);

    digitalWrite(TEST_PIN_PULSE, LOW);
    delayMicroseconds(test_duration_us);
    digitalWrite(TEST_PIN_PULSE, HIGH);


    while (digitalRead(TEST_PIN_SYNC_IO) == HIGH) {}
    digitalWrite(TEST_PIN_PULSE, LOW);
}

OTTUNITY_TEST(high_pulse_long_duration) {
    const unsigned long test_duration_us = 1000;

    
    while (digitalRead(TEST_PIN_SYNC_IO) == LOW) {}

    delay(100);

    // Generate a HIGH pulse
    digitalWrite(TEST_PIN_PULSE, HIGH);
    delayMicroseconds(test_duration_us);
    digitalWrite(TEST_PIN_PULSE, LOW);

    while (digitalRead(TEST_PIN_SYNC_IO) == HIGH) {}
}

OTTUNITY_TEST(low_pulse_long_duration) {
    const unsigned long test_duration_us = 2000;

    // Generate a LOW pulse
    digitalWrite(TEST_PIN_PULSE, HIGH);
    delayMicroseconds(1000); // Add a HIGH pulse before LOW

    while (digitalRead(TEST_PIN_SYNC_IO) == LOW) {}
    delay(100);

    digitalWrite(TEST_PIN_PULSE, LOW);
    delayMicroseconds(test_duration_us);
    digitalWrite(TEST_PIN_PULSE, HIGH);


    while (digitalRead(TEST_PIN_SYNC_IO) == HIGH) {}
}

OTTUNITY_TEST(pulse_timeout) {

    // Ensure no pulse is generated
    digitalWrite(TEST_PIN_PULSE, LOW);

    while (digitalRead(TEST_PIN_SYNC_IO) == LOW) {}
    delay(100);

    while (digitalRead(TEST_PIN_SYNC_IO) == HIGH) {}
}

OTTUNITY_TEST(short_pulse_duration) {
    const unsigned long test_duration_us = 10;

    while (digitalRead(TEST_PIN_SYNC_IO) == LOW) {}
    delay(100);

    // Generate a very short HIGH pulse
    digitalWrite(TEST_PIN_PULSE, HIGH);
    delayMicroseconds(test_duration_us);
    digitalWrite(TEST_PIN_PULSE, LOW);

    while (digitalRead(TEST_PIN_SYNC_IO) == HIGH) {}
}

OTTUNITY_TEST(long_pulse_duration) {
    const unsigned long test_duration_us = 3000000;

    while (digitalRead(TEST_PIN_SYNC_IO) == LOW) {}
    delay(100);

    // Generate a long HIGH pulse
    digitalWrite(TEST_PIN_PULSE, HIGH);
    delayMicroseconds(test_duration_us);
    digitalWrite(TEST_PIN_PULSE, LOW);

    while (digitalRead(TEST_PIN_SYNC_IO) == HIGH) {}
}

OTTUNITY_TEST(overlapping_pulses) {
    const unsigned long test_duration_us = 1000;
    const unsigned long overlap_delay_us = 500;

    while (digitalRead(TEST_PIN_SYNC_IO) == LOW);
    delay(100);

    // Generate overlapping pulses
    digitalWrite(TEST_PIN_PULSE, HIGH);
    delayMicroseconds(test_duration_us);
    digitalWrite(TEST_PIN_PULSE, LOW);

    delayMicroseconds(overlap_delay_us); // Overlap period

    digitalWrite(TEST_PIN_PULSE, HIGH);
    delayMicroseconds(test_duration_us);
    digitalWrite(TEST_PIN_PULSE, LOW);

    while (digitalRead(TEST_PIN_SYNC_IO) == HIGH);
}

OTTUNITY_RUN();