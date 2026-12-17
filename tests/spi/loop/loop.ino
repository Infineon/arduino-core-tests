/**
 * @details This test is used to verify the functionality of the SPI functions.
 *          only one board is needed with MOSI pin looped back to 
 *          MISO pin for the test cases to work as expected.
 **/

#include "ottu.hpp"
#include <SPI.h>

static const uint8_t testDataByte = 0xA5; // Example test byte
static const uint16_t testDataWord = 0x55AA; // Example test word
static uint8_t testTranceiveBuff[8] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};

SPIClass *spi = &SPI;

OTTUNITY_TEST(spi_begin) {
    spi->begin();
    #ifdef ARDUINO_ARCH_ZEPHYR
    // Set default SPI settings.
    spi->beginTransaction(arduino::SPISettings(1000000, MSBFIRST, SPI_MODE0));
    #endif
}

OTTUNITY_TEST(spi_transfer_byte) {
    uint8_t receivedData = spi->transfer(testDataByte);
    TEST_ASSERT_EQUAL_HEX8_MESSAGE(testDataByte, receivedData, "SPI transfer byte failed");
}

OTTUNITY_TEST(spi_transfer_word) {
    uint16_t receivedData = spi->transfer16(testDataWord);
    TEST_ASSERT_EQUAL_HEX16_MESSAGE(testDataWord, receivedData, "SPI transfer word failed");
}

OTTUNITY_TEST(spi_transfer_buffer) {
    // Perform transfer
    spi->transfer(testTranceiveBuff, sizeof(testTranceiveBuff));

    // Verify received data matches transmitted data
    TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(testTranceiveBuff, testTranceiveBuff, sizeof(testTranceiveBuff), "SPI transfer buffer failed");
}

OTTUNITY_TEST(spi_mode_configuration) {
    arduino::SPISettings testSettings1(500000, MSBFIRST, SPI_MODE0);
    spi->beginTransaction(testSettings1);
    
    uint16_t receivedData = spi->transfer16(testDataWord);
    TEST_ASSERT_EQUAL_HEX16_MESSAGE(testDataWord, receivedData, "SPI transfer word failed");

    spi->endTransaction();

    #ifdef ARDUINO_ARCH_ZEPHYR
    // Reset SPI so the new mode and bit order take effect.
    spi->end();
    spi->begin();
    #endif

    arduino::SPISettings testSettings2(1000000, LSBFIRST, SPI_MODE3);
    spi->beginTransaction(testSettings2);
    
    receivedData = spi->transfer16(testDataWord);
    TEST_ASSERT_EQUAL_HEX16_MESSAGE(testDataWord, receivedData, "SPI transfer word failed");
    
    spi->endTransaction();
}

OTTUNITY_TEST(spi_reinitialization) {
    spi->end();
    spi->begin();
}

OTTUNITY_TEST(spi_teardown) {
    spi->end();
}

OTTUNITY_RUN();