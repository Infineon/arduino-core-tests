#ifndef CONFIG_H
#define CONFIG_H

#if defined(CY8CKIT_062S2_AI)
#define TEST_PIN_PULSE 5
#define TEST_PIN_SYNC_IO 4
#elif defined(CY8CPROTO_063_BLE)
#define TEST_PIN_PULSE 30
#define TEST_PIN_SYNC_IO 27
#elif defined(ARDUINO_KIT_PSE84_AI)
#define TEST_PIN_PULSE 3
#define TEST_PIN_SYNC_IO 2
#endif 

#if !defined(TEST_PIN_PULSE)
#error "TEST_PIN_PULSE is not defined, please define them before compiling"
#endif

#if !defined(TEST_PIN_SYNC_IO)
#error "TEST_PIN_SYNC_IO is not defined, please define them before compiling"
#endif

#endif // CONFIG_H