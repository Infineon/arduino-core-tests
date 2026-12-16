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

#ifndef SPI_TRANSFER_DELAY_US
#define SPI_TRANSFER_DELAY_US 500
#endif
const uint8_t MAX_BUFFER_SIZE = 20;
const uint8_t MAX_TEST_ITERATION = 10;

static uint8_t testTransmitBuff[MAX_BUFFER_SIZE+1] = {0};
static uint8_t expectedReceiveBuff[MAX_BUFFER_SIZE] = {0};

SPIClass *spi_controller = &SPI;

OTTUNITY_TEST(spi_synch_setup) {
    pinMode(TEST_PIN_SPI_SSEL, OUTPUT);
    pinMode(TEST_PIN_SYNC_IO, OUTPUT);

    digitalWrite(TEST_PIN_SPI_SSEL, HIGH);
    digitalWrite(TEST_PIN_SYNC_IO, LOW);
    spi_controller->begin();
    
    /* Let some time for the other to initialize 
    and be ready for the communication. */
    delay(3000);
}

/**
 * @brief    This test transfers bytes in a loop specified by MAX_TEST_ITERATION from controller to peripheral.
 * 
 * @details  The first byte received from peripheral is dummy and ignored.
 *           From the second byte onwards, the peripheral increments its previously
 *           transmitted byte from peripheral and sends it to the controller.
 *           The controller increments the previously transmitted byte from controller
 *           and sends it to the peripheral.
 * 
 * @note     The sync pin is pulled high before the transfer starts and pulled low after the transfer ends.
 *           The test will stop when the sync pin is pulled low.
 */
OTTUNITY_TEST(ping_pong_transfer_byte) {

    uint8_t testTransmitByte = 0xAA;
    uint8_t testReceiveByte = 0xCC;
    uint8_t expectedReceiveByte = testReceiveByte;

    digitalWrite(TEST_PIN_SYNC_IO, HIGH);

    digitalWrite(TEST_PIN_SPI_SSEL, LOW);
    delayMicroseconds(SPI_TRANSFER_DELAY_US);
    testReceiveByte =  spi_controller->transfer(testTransmitByte); // first byte received is dummy and ignored
    delayMicroseconds(SPI_TRANSFER_DELAY_US);
    digitalWrite(TEST_PIN_SPI_SSEL, HIGH);

    for (uint8_t i = 1; i < MAX_TEST_ITERATION; i++) {   
        testTransmitByte++;
        
        digitalWrite(TEST_PIN_SPI_SSEL, LOW);
        delayMicroseconds(SPI_TRANSFER_DELAY_US);
        testReceiveByte = spi_controller->transfer(testTransmitByte);
        delayMicroseconds(SPI_TRANSFER_DELAY_US);
        digitalWrite(TEST_PIN_SPI_SSEL, HIGH);

        TEST_ASSERT_EQUAL_UINT8_MESSAGE(expectedReceiveByte, testReceiveByte, "SPI Controller PingPong transfer byte failed");

        expectedReceiveByte = testReceiveByte + 1; // peripheral increments the previously transmitted byte from peripheral
    }

    digitalWrite(TEST_PIN_SYNC_IO, LOW);
}

/**
 * @brief    This test transfers words in a loop specified by MAX_TEST_ITERATION from controller to peripheral.
 * 
 * @details  The first byte received from peripheral is dummy and ignored.
 *           From the second word onwards, the peripheral increments its previously
 *           transmitted word from peripheral and sends it to the controller.
 *           The controller increments the previously transmitted word from controller
 *           and sends it to the peripheral.
 * 
 * @note     The sync pin is pulled high before the transfer starts and pulled low after the transfer ends.
 *           The test will stop when the sync pin is pulled low.
 */
OTTUNITY_TEST(ping_pong_transfer_word) {

    uint16_t testTransmitWord = 0x4433;
    uint16_t testReceiveWord = 0x5522; // first word read from peripheral
    uint16_t expectedReceiveWord = testReceiveWord;
    uint16_t result = 0;

    digitalWrite(TEST_PIN_SYNC_IO, HIGH);

    digitalWrite(TEST_PIN_SPI_SSEL, LOW);
    delayMicroseconds(SPI_TRANSFER_DELAY_US);
    testReceiveWord =  spi_controller->transfer16(testTransmitWord); // first byte received is dummy and ignored
    delayMicroseconds(SPI_TRANSFER_DELAY_US);
    digitalWrite(TEST_PIN_SPI_SSEL, HIGH);


    for (uint8_t i = 1; i < MAX_TEST_ITERATION; i++) {
        testTransmitWord++;
        result = testReceiveWord << 8;

        digitalWrite(TEST_PIN_SPI_SSEL, LOW);
        delayMicroseconds(SPI_TRANSFER_DELAY_US);
        testReceiveWord = spi_controller->transfer16(testTransmitWord);
        delayMicroseconds(SPI_TRANSFER_DELAY_US);
        digitalWrite(TEST_PIN_SPI_SSEL, HIGH);

        result = result | testReceiveWord >> 8; // combine the two bytes to form a 16-bit word

        TEST_ASSERT_EQUAL_UINT16_MESSAGE(expectedReceiveWord, result, "SPI Controller PingPong transfer word failed");

        expectedReceiveWord = result + 1; // peripheral increments the previously transmitted word from peripheral
    }

    digitalWrite(TEST_PIN_SYNC_IO, LOW);
}

/**
 * @brief    This test transfers buffer of data specified by MAX_BUFFER_SIZE from controller to peripheral.
 * 
 * @details  The first byte received from peripheral is dummy and ignored.
 *           From the second byte onwards, the data received from the peripheral is valid.
 *           In order to receive all the data from peripheral, the controller sends MAX_BUFFER_SIZE+1 bytes to the peripheral.
 * 
 * @note     The sync pin is pulled high before the transfer starts and pulled low after the transfer ends.
 *           The test will stop when the sync pin is pulled low.
 */
OTTUNITY_TEST(ping_pong_transfer_buffer) {

    for (uint8_t i = 0; i < MAX_BUFFER_SIZE; i++) {
        testTransmitBuff[i] = 0xAA + i;
        expectedReceiveBuff[i] = 0xBB + i;
    }

    digitalWrite(TEST_PIN_SYNC_IO, HIGH);

    digitalWrite(TEST_PIN_SPI_SSEL, LOW);
    delayMicroseconds(SPI_TRANSFER_DELAY_US);
    spi_controller->transfer(testTransmitBuff, MAX_BUFFER_SIZE+1); 
    delayMicroseconds(SPI_TRANSFER_DELAY_US);
    digitalWrite(TEST_PIN_SPI_SSEL, HIGH);

    digitalWrite(TEST_PIN_SYNC_IO, LOW);

    TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(expectedReceiveBuff, testTransmitBuff+1, MAX_BUFFER_SIZE, "SPI Controller PingPong transfer buffer failed");
}

OTTUNITY_TEST(spi_synch_teardown) {
    digitalWrite(TEST_PIN_SPI_SSEL, HIGH);
    digitalWrite(TEST_PIN_SYNC_IO, LOW);
    spi_controller->end();
}

OTTUNITY_RUN();
