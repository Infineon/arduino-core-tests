/**
 * @brief   This test is used to verify the functionality of the SPI transfer functions.
 *          2 boards are needed with SPI pins of controller board connected to SPI pins of peripheral board.
 *          Also a sync pin is used to synchronize the transfer between controller and peripheral.
 * 
 * @note    These tests are expected to be executed after peripheral tests are executed.
 *          Make sure no SPI data is being transferred before executing these tests which
 *          may interfere with the test results.
 **/

#include "ottu.hpp"
#include <SPI.h>

/* Include default board configuration */
#if !defined(TEST_PIN_SYNC_IO) || \
    !defined(TEST_PIN_SPI_SSEL)
#include "config.h"
#endif

const uint8_t MAX_BUFFER_SIZE = 20;
const uint8_t MAX_TEST_ITERATION = 10;

#ifdef ARDUINO_ARCH_ZEPHYR
static uint8_t testTransmitBuff[MAX_BUFFER_SIZE+1] = {0};
#else
static uint8_t testTransmitBuff[MAX_BUFFER_SIZE] = {0};
#endif
static uint8_t expectedReceiveBuff[MAX_BUFFER_SIZE] = {0};

#if defined(ARDUINO_ARCH_PSOC6)
SPIClassPSOC SPI1 = SPIClassPSOC(PIN_SPI_MOSI, PIN_SPI_MISO, PIN_SPI_SCK, TEST_PIN_SPI_SSEL, true);
#endif

SPIClass *spi_peripheral = &SPI1; 

OTTUNITY_TEST(spi_synch_setup) {
    pinMode(TEST_PIN_SYNC_IO, INPUT_PULLDOWN);
    spi_peripheral->begin();
}

/**
 * @brief    This test transfers bytes in a loop specified by MAX_TEST_ITERATION to the controller.
 * 
 * @details  Peripheral increments its previously transmitted byte and sends it to the controller.
 *           The controller increments the previously transmitted byte from controller
 *           and sends it to the peripheral.
 * 
 * @note     Peripheral initially waits for the controller to pull the sync pin high.
 */
OTTUNITY_TEST(ping_pong_transfer_byte) {
    uint8_t testTranceiveByte = 0xCC;
    uint8_t testReceiveByte = 0xAA;
    uint8_t expectedReceiveByte = testReceiveByte;
    unsigned long timeout = millis() + 5000;
    
    while (digitalRead(TEST_PIN_SYNC_IO) == LOW) {
        // Wait for the controller to pull the sync pin high
        if (millis() > timeout) {
            Serial.println("Timeout waiting for SYNC");
            TEST_FAIL_MESSAGE("Controller not ready - SYNC pin LOW");
            return;
        }
    }

    for (uint8_t i = 1; i < MAX_TEST_ITERATION + 1; i++) {
        testReceiveByte = spi_peripheral->transfer(testTranceiveByte);
        testTranceiveByte++;

        TEST_ASSERT_EQUAL_UINT8_MESSAGE(expectedReceiveByte, testReceiveByte, "SPI Peripheral PingPong byte transfer failed");

        expectedReceiveByte = testReceiveByte + 1; // controller increments the previously transmitted byte from controller
    }
}

/**
 * @brief    This test transfers words in a loop specified by MAX_TEST_ITERATION to the controller.
 * 
 * @details  Peripheral increments its previously transmitted word and sends it to the controller.
 *           The controller increments the previously transmitted word from controller
 *           and sends it to the peripheral.
 * 
 * @note     Peripheral initially waits for the controller to pull the sync pin high.
 */
OTTUNITY_TEST(ping_pong_transfer_word) {
    uint16_t testTranceiveWord = 0x5522;
    uint16_t testReceiveWord = 0x4433; // first word read from controller
    uint16_t expectedReceiveWord = testReceiveWord;
    unsigned long timeout = millis() + 5000;
    
    while (digitalRead(TEST_PIN_SYNC_IO) == LOW) {
        // Wait for the controller to pull the sync pin high
        if (millis() > timeout) {
            Serial.println("Timeout waiting for SYNC");
            TEST_FAIL_MESSAGE("Controller not ready - SYNC pin LOW");
            return;
        }
    }

    for (uint8_t i = 1; i < MAX_TEST_ITERATION + 1; i++) {
        testReceiveWord = spi_peripheral->transfer16(testTranceiveWord);
        testTranceiveWord++;

        TEST_ASSERT_EQUAL_UINT16_MESSAGE(expectedReceiveWord, testReceiveWord, "SPI Peripheral PingPong word transfer failed");

        expectedReceiveWord = testReceiveWord + 1; // controller increments the previously transmitted word from controller
    }
}

/**
 * @brief    This test transfers a buffer of data specified by MAX_BUFFER_SIZE to the controller.
 * 
 * @note     Peripheral initially waits for the controller to pull the sync pin high.
 */
OTTUNITY_TEST(ping_pong_transfer_buffer) {
    for (uint8_t i = 0; i < MAX_BUFFER_SIZE; i++) {
        testTransmitBuff[i] = 0xBB + i;
        expectedReceiveBuff[i] = 0xAA + i;
    }
    unsigned long timeout = millis() + 5000;

    while (digitalRead(TEST_PIN_SYNC_IO) == LOW) {
        // Wait for the controller to pull the sync pin high
        if (millis() > timeout) {
            Serial.println("Timeout waiting for SYNC");
            TEST_FAIL_MESSAGE("Controller not ready - SYNC pin LOW");
            return;
        }
    }

    #ifdef ARDUINO_ARCH_ZEPHYR
    spi_peripheral->transfer(testTransmitBuff, MAX_BUFFER_SIZE+1);
    #else
    spi_peripheral->transfer(testTransmitBuff, MAX_BUFFER_SIZE);
    #endif

    TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(expectedReceiveBuff, testTransmitBuff, MAX_BUFFER_SIZE, "SPI Controller PingPong transfer buffer failed");
}

OTTUNITY_TEST(spi_teardown) {
    spi_peripheral->end();
}

OTTUNITY_RUN();