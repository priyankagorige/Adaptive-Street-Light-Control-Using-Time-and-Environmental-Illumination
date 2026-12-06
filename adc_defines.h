
/* adc_defines.h
 * Description : ADC configuration macros and register bit definitions
 * Controller  : LPC2148
 * Module      : Analog to Digital Converter (ADC)
 */

#ifndef ADC_DEFINES_H                              // Checks whether ADC_DEFINES_H is already defined
#define ADC_DEFINES_H                              // Defines ADC_DEFINES_H to prevent multiple inclusions

#define FOSC                 12000000              // External crystal oscillator frequency (12 MHz)
#define CCLK                 (FOSC*5)              // CPU clock frequency (60 MHz)
#define PCLK                 (CCLK/4)              // Peripheral clock frequency (15 MHz)
#define ADC_CLK              3000000               // Required ADC operating clock frequency (3 MHz)

// Defines for ADCR (ADC Control Register)
#define CLKDIV_BITS          8                     // Starting bit position of clock divider field (8-15)
#define PDN_BIT              21                    // Power-down control bit position
#define ADC_CONV_START_BIT   24                    // ADC conversion start control bit position
#define CLKDIV_VAL           ((PCLK/ADC_CLK)-1)    // Calculates ADC clock divider value

// Defines for ADC Data Register
#define DIGITAL_DATA_BITS    6                     // Starting bit position of 10-bit digital result (6-15)
#define DONE_BIT             31                    // ADC conversion completion status bit position

#define AIN0_FUNC            0x00400000            // Selects ADC channel 0 function on P0.27
#define AIN1_FUNC            0x01000000            // Selects ADC channel 1 function on P0.28
#define AIN2_FUNC            0x04000000            // Selects ADC channel 2 function on P0.29
#define AIN3_FUNC            0x10000000            // Selects ADC channel 3 function on P0.30

#endif                                             // Ends ADC_DEFINES_H header guard
