#ifndef CONFIG_H
#define CONFIG_H

#if defined(ARDUINO_KIT_PSE84_AI)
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