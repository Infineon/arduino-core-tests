#ifndef CONFIG_H
#define CONFIG_H

#if defined(ARDUINO_KIT_PSC3M5_EVK)
#define PWM_PIN_OUTPUT PIN_D3
#define PWM_PIN_FEEDBACK PIN_D2
#elif defined(ARDUINO_KIT_PSE84_AI)
#define PWM_PIN_OUTPUT 3
#define PWM_PIN_FEEDBACK 2
#elif defined(KIT_XMC47_RELAX)
#define PWM_PIN_OUTPUT 48 // P14.9 (Pin 29) on X1 header
#define PWM_PIN_FEEDBACK A0
#define EXTENDED_FEATURES 1 // Enable extended features for KIT_XMC47_RELAX
#endif // KIT_XMC47_RELAX

#if !defined(PWM_PIN_OUTPUT)
#error "PWM_PIN_OUTPUT is not defined, please define them before compiling"
#endif

#if !defined(PWM_PIN_FEEDBACK)
#error "PWM_PIN_FEEDBACK is not defined, please define them before compiling"
#endif

#endif // CONFIG_H