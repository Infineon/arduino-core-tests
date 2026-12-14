#ifndef CONFIG_H
#define CONFIG_H

#if defined(ARDUINO_KIT_PSE84_AI)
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