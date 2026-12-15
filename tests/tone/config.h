#ifndef CONFIG_H
#define CONFIG_H

#if defined(CY8CKIT_062S2_AI)
#define TONE_PIN_OUTPUT 7
#define TONE_PIN_FEEDBACK 6
#elif defined(CY8CPROTO_063_BLE)
#define TONE_PIN_OUTPUT 15
#define TONE_PIN_FEEDBACK 14
#elif defined(ARDUINO_KIT_PSE84_AI)
#define TONE_PIN_OUTPUT 3
#define TONE_PIN_FEEDBACK 2
#endif 

#if !defined(TONE_PIN_OUTPUT)
#error "TONE_PIN_OUTPUT is not defined, please define it before compiling"
#endif

#if !defined(TONE_PIN_FEEDBACK)
#error "TONE_PIN_FEEDBACK is not defined, please define it before compiling"
#endif

#endif // CONFIG_H