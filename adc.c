/* adc.c
 * Description : ADC initialization and data acquisition functions
 * Controller  : LPC2148
 * Module      : Analog to Digital Converter (ADC)
 */

#ifndef ADC_C                                      // Checks whether ADC_C is already defined
#define ADC_C                                      // Defines ADC_C to prevent multiple inclusions

#include "types.h"          // Includes user-defined data types such as u8, u16 and f32
#include <LPC21xx.h>         // Includes LPC2148 hardware register definitions
#include "adc.h"             // Includes ADC function declarations
#include "adc_defines.h"     // Includes ADC register bit positions and configuration macros
#include "delay.h"           // Includes delay function declarations

void Init_ADC(void)          // Initializes ADC peripheral and configures the required ADC pins
{
    PINSEL1 &= ~(0xFF << ((27-16)*2)); // Clears pin function selection bits for P0.27 to P0.30

    PINSEL1 |= AIN0_FUNC | AIN1_FUNC | AIN2_FUNC | AIN3_FUNC; // Configures pins for ADC functions

    ADCR |= (1 << PDN_BIT) | (CLKDIV_VAL << CLKDIV_BITS); // Enables ADC and configures ADC clock divider
}

void READ_ADC(u8 chNo, u16 *dVal, f32 *eAR) // Reads selected ADC channel and returns digital value and voltage
{
    ADCR &= 0xFFFFFF00; // Clears previously selected ADC channel bits

    ADCR |= (1 << ADC_CONV_START_BIT) | (1 << chNo); // Selects ADC channel and starts conversion

    delay_us(3); // Waits for ADC conversion

    while (((ADDR >> DONE_BIT) & 1) == 0); // Waits until ADC conversion is completed

    ADCR &= ~(1 << ADC_CONV_START_BIT); // Stops ADC conversion

    *dVal = ((ADDR >> DIGITAL_DATA_BITS) & 1023); // Extracts 10-bit digital conversion result

    *eAR = *dVal * (3.3 / 1023); // Converts digital value into equivalent analog voltage
}

#endif                                           // Ends ADC_C header guard

