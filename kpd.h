/* kpm.h                                              // Specifies the header file name
 * Description : Keypad function declarations          // Describes the purpose of this header file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : 4x4 Matrix Keypad                     // Specifies the interfaced keypad module
 */

#ifndef KPM_H                                        // Checks whether KPM_H is not defined
#define KPM_H                                        // Defines KPM_H to prevent multiple inclusion

#include "types.h"                                   // Includes user-defined data types such as u8 and u32

void Initkpd(void);                                  // Declares the function to initialize the keypad

u8 ColScan(void);                                    // Declares the function to detect whether any column is active
u8 RowCheck(void);                                   // Declares the function to identify the pressed key's row
u8 ColCheck(void);                                   // Declares the function to identify the pressed key's column
u8 KeyScan(void);                                    // Declares the function to scan the keypad and return the pressed key

u32 ReadNum(void);                                   // Declares the function to read a multi-digit number from the keypad
void ReadNum2(u32 *, u8 *);                          // Declares the function to read numeric input and store values through pointers

#endif                                               // Ends the KPM_H header guard
