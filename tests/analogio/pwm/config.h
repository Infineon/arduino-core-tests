#ifndef CONFIG_H
#define CONFIG_H

#if defined(CY8CKIT_062S2_AI)
#define PWM_PIN_OUTPUT 7
#define PWM_PIN_FEEDBACK 6
#define EXTENDED_FEATURES
#elif defined(CY8CPROTO_063_BLE)
#define PWM_PIN_OUTPUT 15
#define PWM_PIN_FEEDBACK 14
#define EXTENDED_FEATURES
#elif defined(ARDUINO_KIT_PSC3M5_EVK)
#define PWM_PIN_OUTPUT PIN_D3
#define PWM_PIN_FEEDBACK PIN_D2
#elif defined(ARDUINO_KIT_PSE84_AI)
#define PWM_PIN_OUTPUT 3
#define PWM_PIN_FEEDBACK 2
#elif defined(KIT_XMC47_RELAX)
#define PWM_PIN_OUTPUT 3
#define PWM_PIN_FEEDBACK 2
#define EXTENDED_FEATURES
#endif

#if !defined(PWM_PIN_OUTPUT)
#error "PWM_PIN_OUTPUT is not defined, please define them before compiling"
#endif

#if !defined(PWM_PIN_FEEDBACK)
#error "PWM_PIN_FEEDBACK is not defined, please define them before compiling"
#endif

#endif // CONFIG_H