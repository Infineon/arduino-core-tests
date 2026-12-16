#ifndef CONFIG_H
#define CONFIG_H

#if defined(CY8CKIT_062S2_AI)
#define TEST_PIN_ANALOG_IO_VREF A0
#define TEST_PIN_ANALOG_IO_DIVIDER A1
#define TEST_ADC_RESOLUTION 11
#define TEST_ADC_MAX_VALUE 2048
#elif defined(CY8CPROTO_063_BLE)
#define TEST_PIN_ANALOG_IO_VREF A0
#define TEST_PIN_ANALOG_IO_DIVIDER A1
#define TEST_ADC_RESOLUTION 11
#define TEST_ADC_MAX_VALUE 2048
#endif 
#if defined(ARDUINO_KIT_PSC3M5_EVK)
#define TEST_PIN_ANALOG_IO_VREF 22
#define TEST_PIN_ANALOG_IO_DIVIDER 23
#define TEST_PIN_ANALOG_IO_GND 24

#define DEFAULT ADC_REF_INTERNAL // Use internal reference for ADC
#define TEST_ADC_MAX_VALUE 1023
#endif

#if !defined(TEST_PIN_ANALOG_IO_VREF)
#error "TEST_PIN_ANALOG_IO_VREF is not defined, please define it before compiling"
#endif

#if !defined(TEST_PIN_ANALOG_IO_DIVIDER)
#error "TEST_PIN_ANALOG_IO_DIVIDER is not defined, please define it before compiling"
#endif

#endif // CONFIG_H