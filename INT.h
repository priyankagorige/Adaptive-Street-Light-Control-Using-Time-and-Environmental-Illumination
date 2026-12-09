
/*******************************************************************************
 * File Name    : INT.h
 * Description  : External interrupt function and global variable declarations
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef INT_H                         // Checks whether INT_H is not already defined
#define INT_H                         // Defines INT_H to prevent multiple inclusions

#include "types.h"                    // Includes user-defined data type definitions

extern volatile u32 menu_flag;        // Declares the global interrupt status flag

void Init_Interrupt(void);            // Declares the function used to initialize external interrupt

#endif                                // Ends the INT_H header guard
