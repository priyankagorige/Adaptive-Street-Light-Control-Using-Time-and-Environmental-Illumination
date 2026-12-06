
/* adc.h
 * Description : ADC function declarations
 * Controller  : LPC2148
 * Module      : Analog to Digital Converter (ADC)
 */

#ifndef ADC_H                 // Checks whether ADC_H is already defined
#define ADC_H                 // Defines ADC_H to prevent multiple inclusions

#include "types.h"            // Includes user-defined data types (u8, u16, f32)

// Initializes the ADC peripheral and configures ADC input pins.
void Init_ADC(void);

// Reads the selected ADC channel and returns digital value and equivalent voltage.
void READ_ADC(u8 chNo, u16 *dVal, f32 *eAR);

#endif                        // Ends the ADC header file protection
