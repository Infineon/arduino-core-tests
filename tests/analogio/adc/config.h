#ifndef CONFIG_H
#define CONFIG_H

#if defined(CY8CKIT_062S2_AI)
#define TEST_PIN_ANALOG_IO_VREF A0
#define TEST_PIN_ANALOG_IO_DIVIDER A1
#define TEST_ADC_RESOLUTION 11
#define TEST_ADC_MAX_VALUE 2048
#define ADC_REFERENCE DEFAULT
#elif defined(CY8CPROTO_063_BLE)
#define TEST_PIN_ANALOG_IO_VREF A0
#define TEST_PIN_ANALOG_IO_DIVIDER A1
#define TEST_ADC_RESOLUTION 11
#define TEST_ADC_MAX_VALUE 2048
#define ADC_REFERENCE DEFAULT
#elif defined(ARDUINO_KIT_PSC3M5_EVK)
#define TEST_PIN_ANALOG_IO_VREF A0
#define TEST_PIN_ANALOG_IO_DIVIDER A1
#define TEST_ADC_RESOLUTION 10
#define ADC_REFERENCE ADC_REF_INTERNAL
#define TEST_ADC_MAX_VALUE 1023
#endif

#if !defined(TEST_PIN_ANALOG_IO_VREF)
#error "TEST_PIN_ANALOG_IO_VREF is not defined, please define it before compiling"
#endif

#if !defined(TEST_PIN_ANALOG_IO_DIVIDER)
#error "TEST_PIN_ANALOG_IO_DIVIDER is not defined, please define it before compiling"
#endif

#if !defined(TEST_ADC_MAX_VALUE)
#error "TEST_ADC_MAX_VALUE is not defined, please define it before compiling"
#endif

#if !defined(TEST_ADC_RESOLUTION)
#error "TEST_ADC_RESOLUTION is not defined, please define it before compiling"
#endif

#if !defined(ADC_REFERENCE)
#error "ADC_REFERENCE is not defined, please define it before compiling"
#endif

#endif // CONFIG_H