/* ldr.c
 * Description : LDR sensor data acquisition and illumination calculation
 * Controller  : LPC2148
 * Module      : Light Dependent Resistor (LDR)
 */
#ifndef LDR_C                                      // Checks whether LDR_C is already defined
#define LDR_C                                      // Defines LDR_C to prevent multiple inclusion

#include "types.h"              // Includes user-defined data types such as u16, u32 and f32
#include <LPC214X.H>             // Includes LPC2148 microcontroller register definitions
#include "adc.h"                 // Includes ADC function declarations
#include "ldr.h"                 // Includes LDR function declarations
#include <math.h>                // Includes mathematical functions such as pow()

void READ_LDR(f32 *lux)          // Reads LDR sensor data and calculates illumination in lux
{
    u16 dval;                    // Stores ADC digital output
    f32 ear;                     // Stores equivalent analog voltage
    f32 Rldr;                    // Stores calculated LDR resistance

    static u32 flag = 0;          // Retains ADC initialization status across function calls

    if (flag == 0)                // Checks whether ADC is initialized
    {
        Init_ADC();               // Initializes ADC peripheral
        flag = 1;                  // Indicates ADC initialization is completed
    }

    READ_ADC(1, &dval, &ear);     // Reads analog voltage from ADC channel 1

    Rldr = ((5000.0 * ear) / (3.3 - ear)); // Calculates LDR resistance using voltage divider equation

    *lux = 10.0 * pow(12000.0 / Rldr, 1.0 / 0.7); // Calculates illumination level in lux
}

#endif                                           // Ends LDR_C header guard
