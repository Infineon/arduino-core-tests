#include "ottu.hpp"


#define TOLERANCE_MS 10 // Tolerance for delay in milliseconds
#define TOLERANCE_US 100 // Tolerance for delay in microseconds


OTTUNITY_TEST(delay)
{
    unsigned long start_time, end_time;
    unsigned long expected_delay_ms = 1000; 

    start_time = millis();
    delay(expected_delay_ms);
    end_time = millis();

    unsigned long actual_delay = end_time - start_time;
    
    TEST_ASSERT_UINT32_WITHIN(TOLERANCE_MS, expected_delay_ms, actual_delay);
}

OTTUNITY_TEST(delay_microseconds)
{
    unsigned long start_time, end_time;
    unsigned long expected_delay_us = 500; 

    start_time = micros();
    delayMicroseconds(expected_delay_us);
    end_time = micros();
    
    unsigned long actual_delay_us = end_time - start_time;
    
    TEST_ASSERT_UINT32_WITHIN(TOLERANCE_US, expected_delay_us, actual_delay_us);
}

OTTUNITY_TEST(small_delay)
{
    unsigned long start_time, end_time;
    unsigned long expected_delay_ms = 1; 

    start_time = millis();
    delay(expected_delay_ms);
    end_time = millis();
    
    unsigned long actual_delay = end_time - start_time;
    
    TEST_ASSERT_UINT32_WITHIN(TOLERANCE_MS, expected_delay_ms, actual_delay);
}

OTTUNITY_TEST(small_delay_microseconds) 
{
    unsigned long start_time, end_time;
    unsigned long expected_delay_us = 1; 

    start_time = micros();
    delayMicroseconds(expected_delay_us);
    end_time = micros();
    
    unsigned long actual_delay_us = end_time - start_time;
    
    TEST_ASSERT_UINT32_WITHIN(TOLERANCE_US, expected_delay_us, actual_delay_us);
}

OTTUNITY_TEST(long_delay)
{
    unsigned long start_time, end_time;
    unsigned long expected_delay_ms = 10000;

    start_time = millis();
    delay(expected_delay_ms);
    end_time = millis();
    
    unsigned long actual_delay = end_time - start_time;
    
    TEST_ASSERT_UINT32_WITHIN(TOLERANCE_MS * 10, expected_delay_ms, actual_delay);
}

OTTUNITY_TEST(print_millis)
{
    unsigned long current_millis = millis();
    Serial.print("Current millis: ");
    Serial.println(current_millis);
}

OTTUNITY_TEST(print_micros)
{
    unsigned long current_micros = micros();
    Serial.print("Current micros: ");
    Serial.println(current_micros);
}

OTTUNITY_RUN();

