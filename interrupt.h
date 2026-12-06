
/* interrupt.h                                        // Specifies the header file name
 * Description : External Interrupt 0 declarations     // Describes the purpose of this header file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : External Interrupt Handling           // Specifies the interrupt module
 */

#ifndef INTERRUPT_H                                  // Checks whether INTERRUPT_H is not defined
#define INTERRUPT_H                                  // Defines INTERRUPT_H to prevent multiple inclusion

#include "types.h"                                    // Includes user-defined data types such as u32

extern volatile u32 request;                          // Declares the global interrupt request flag defined in interrupt.c

void eint0_enable(void);                              // Declares the function to configure and enable EINT0

#endif                                                // Ends the INTERRUPT_H header guard

