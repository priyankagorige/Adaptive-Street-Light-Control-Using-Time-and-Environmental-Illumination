
/* switching.h
 * Description : Contains function declarations for RTC and device configuration
 * Controller  : LPC2148
 * Module      : Switching Header File
 */

#ifndef SWITCHING_H                              // Checks whether SWITCHING_H is already defined
#define SWITCHING_H                              // Defines SWITCHING_H to prevent multiple inclusions

#include "types.h"             // Includes user-defined data type definitions

void Edit_RTC(void);           // Declares the function used to edit RTC time and date settings
void Edit_Device(s32 *,s32 *); // Declares the function used to configure streetlight ON and OFF timings

#endif                                         // Ends the SWITCHING_H header guard
