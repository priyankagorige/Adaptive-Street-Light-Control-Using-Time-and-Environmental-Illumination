/* ldr.h
 * Description : LDR function declaration
 * Controller  : LPC2148
 * Module      : Light Dependent Resistor (LDR)
 */

#ifndef LDR_H                  // Checks whether LDR_H is already defined
#define LDR_H                  // Defines LDR_H to prevent multiple inclusions

#include "types.h"              // Includes user-defined data type definitions

void READ_LDR(f32 *lux);        // Declares the function to read LDR data and calculate illumination in lux

#endif                          // Ends the header file protection

