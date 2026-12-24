/**
 * @brief ADC tests using the default analog reference.
 *
 * Checks reference-voltage and half-supply voltage-divider inputs at the
 * default resolution and at 8, 10, and 12 bits, plus a grounded input.
 * Readings must be within TOLERANCE counts of their expected values.
 * Each test is enabled by its corresponding TEST_PIN_ANALOG_IO_* definition.
 */


#include "ottu.hpp"
#include <stdio.h>

#define TOLERANCE 100

#if !defined(TEST_ADC_MAX_VALUE) || \
    !defined(TEST_ADC_RESOLUTION) || \
    !defined(ADC_REFERENCE)
#include "config.h"
#endif

/**
 * @brief Validates if the actual ADC value is within the acceptable range of
 * the expected value.
 *
 * @param expected_value The expected ADC value.
 * @param actual_value The ADC value read by the system.
 * @return true if the actual value is within the acceptable range, false
 * otherwise.
 */
static bool validate_adc_raw_value(int expected_value, int actual_value) {
    return (expected_value - TOLERANCE) < actual_value &&
           (expected_value + TOLERANCE) > actual_value;
}

OTTUNITY_TEST_TEAR_DOWN() {
    analogReadResolution(TEST_ADC_RESOLUTION);
}

#ifdef TEST_PIN_ANALOG_IO_VREF

OTTUNITY_TEST(read_default_adc_reference_vdda_vref_pin) {
    analogReference(ADC_REFERENCE);
    int adc_value = analogRead(TEST_PIN_ANALOG_IO_VREF);
    int expected_value = TEST_ADC_MAX_VALUE;
    char error_message[80];

    snprintf(error_message, sizeof(error_message),
             "Expected: %d, measured: %d", expected_value, adc_value);
    TEST_ASSERT_TRUE_MESSAGE(validate_adc_raw_value(expected_value, adc_value),
                             error_message);

    const int resolutions[] = {8, 10, 12};
    const int num_resolutions = sizeof(resolutions) / sizeof(resolutions[0]);

    for (int i = 0; i < num_resolutions; i++) {
        int resolution = resolutions[i];
        analogReadResolution(resolution);

        adc_value = analogRead(TEST_PIN_ANALOG_IO_VREF);

        int expected_value = (1 << resolution) - 1; // 2^resolution - 1
        snprintf(error_message, sizeof(error_message),
                 "Expected: %d, measured: %d", expected_value, adc_value);
        TEST_ASSERT_TRUE_MESSAGE(
            validate_adc_raw_value(expected_value, adc_value),
            error_message);
    }
}

#endif // TEST_PIN_ANALOG_IO_VREF

#ifdef TEST_PIN_ANALOG_IO_DIVIDER

OTTUNITY_TEST(read_default_vdda_divider_pin) {
    analogReference(ADC_REFERENCE);
    int adc_value = analogRead(TEST_PIN_ANALOG_IO_DIVIDER);
    int expected_value = TEST_ADC_MAX_VALUE / 2;
    char error_message[80];

    snprintf(error_message, sizeof(error_message),
             "Expected: %d, measured: %d", expected_value, adc_value);
    TEST_ASSERT_TRUE_MESSAGE(validate_adc_raw_value(expected_value, adc_value),
                             error_message);

    const int resolutions[] = {8, 10, 12};
    const int num_resolutions = sizeof(resolutions) / sizeof(resolutions[0]);

    for (int i = 0; i < num_resolutions; i++) {
        int resolution = resolutions[i];
        analogReadResolution(resolution);

        adc_value = analogRead(TEST_PIN_ANALOG_IO_DIVIDER);

        int expected_value = (1 << resolution) - 1; // 2^resolution - 1
        expected_value /= 2;

        snprintf(error_message, sizeof(error_message),
                 "Expected: %d, measured: %d", expected_value, adc_value);
        TEST_ASSERT_TRUE_MESSAGE(
            validate_adc_raw_value(expected_value, adc_value),
            error_message);
    }
}

#endif // TEST_PIN_ANALOG_IO_DIVIDER

#ifdef TEST_PIN_ANALOG_IO_GND

OTTUNITY_TEST(read_default_gnd_pin) {
    analogReference(ADC_REFERENCE);
    int adc_value = analogRead(TEST_PIN_ANALOG_IO_GND);
    int expected_value = 0;
    char error_message[80];
    snprintf(error_message, sizeof(error_message),
             "Expected: %d, measured: %d", expected_value, adc_value);
    TEST_ASSERT_TRUE_MESSAGE(validate_adc_raw_value(expected_value, adc_value),
                             error_message);
}

#endif // TEST_PIN_ANALOG_IO_GND

OTTUNITY_RUN();
