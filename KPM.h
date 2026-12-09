
/*******************************************************************************
 * File Name    : KPM.h
 * Description  : Function declarations for 4x4 Matrix Keypad interfacing
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef KPM_H                 // Prevents multiple inclusion of this header file
#define KPM_H                 // Defines the KPM header guard

#include "types.h"             // Includes user-defined data type definitions

void InitKPM(void);            // Declares the function to initialize the keypad
u8 ColScan(void);              // Declares the function to scan keypad columns
u8 RowCheck(void);             // Declares the function to check keypad rows
u8 ColCheck(void);             // Declares the function to check keypad columns
u8 KeyScan(void);              // Declares the function to detect the pressed key
u32 ReadNum(void);             // Declares the function to read a numeric value

#endif                         // Ends the KPM header guard
