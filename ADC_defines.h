
/*******************************************************************************
 * File Name    : ADC_defines.h
 * Description  : ADC bit positions, clock settings and pin configurations
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef ADC_DEFINES_H                  // Checks whether ADC_DEFINES_H is not already defined
#define ADC_DEFINES_H                  // Defines ADC_DEFINES_H to prevent multiple inclusions

#define FOSC                12000000   // Defines the external oscillator frequency as 12 MHz
#define CCLK               (FOSC*5)    // Defines the CPU clock frequency as five times FOSC
#define PCLK               (CCLK/4)   // Defines the peripheral clock frequency as one-fourth of CCLK
#define ADC_CLK             3000000   // Defines the ADC clock frequency as 3 MHz

#define PDN_BIT             21        // Defines the ADC power-down control bit position
#define CLKDIV_BITS         8         // Defines the ADC clock divider bit position
#define CLKDIV_VAL          4         // Defines the ADC clock divider value
#define ADC_CONV_START_BIT  24        // Defines the ADC conversion start bit position

#define DONE_BIT            31        // Defines the ADC conversion completion bit position
#define DIGITAL_DATA_BITS   6         // Defines the starting bit position of the digital ADC result

#define AIN0_FUNC           0x00400000 // Defines the pin function selection for ADC channel 0
#define AIN1_FUNC           0x01000000 // Defines the pin function selection for ADC channel 1
#define AIN2_FUNC           0x04000000 // Defines the pin function selection for ADC channel 2
#define AIN3_FUNC           0x10000000 // Defines the pin function selection for ADC channel 3

#endif                                 // Ends the ADC_DEFINES_H header guard
