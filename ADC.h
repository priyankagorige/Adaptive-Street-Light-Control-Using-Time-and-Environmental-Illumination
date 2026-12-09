/*******************************************************************************
 * File Name    : ADC.h
 * Description  : ADC function declarations
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef ADC_H                    // Checks whether ADC_H is not already defined
#define ADC_H                    // Defines ADC_H to prevent multiple inclusions

#include "types.h"               // Includes user-defined data type definitions

void Init_ADC(void);             // Declares the function used to initialize ADC

void Read_ADC(u8 chNO, u16 *dVal, f32 *eAR); // Declares the function used to read ADC value and convert it into voltage

#endif                           // Ends the ADC_H header guard
