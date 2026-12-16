#ifndef CONFIG_H
#define CONFIG_H

#if defined(CY8CKIT_062S2_AI)
#define TEST_PIN_SYNC_IO 4
#define TEST_PIN_SPI_SSEL 3 
#elif defined(CY8CPROTO_063_BLE)
#define TEST_PIN_SYNC_IO 27
#define TEST_PIN_SPI_SSEL 3
#endif 

#if !defined(TEST_PIN_SYNC_IO)
#error "TEST_PIN_SYNC_IO is not defined, please define them before compiling"
#endif

#if !defined(TEST_PIN_SPI_SSEL)
#error "TEST_PIN_SPI_SSEL is not defined, please define them before compiling"
#endif

#endif // CONFIG_H