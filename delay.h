
/* delay.h                                            // Specifies the header file name
 * Description : Delay function declarations           // Describes the purpose of this header file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : Software Delay                       // Specifies the delay module
 */

#ifndef DELAY_H                                      // Checks whether DELAY_H is not defined
#define DELAY_H                                      // Defines DELAY_H to prevent multiple inclusion

typedef unsigned int u32;                            // Defines u32 as an unsigned 32-bit integer data type

void delay_us(u32 dlyus);                            // Declares the function to generate a delay in microseconds
void delay_ms(u32 dlyms);                            // Declares the function to generate a delay in milliseconds
void delay_s(u32 dlys);                              // Declares the function to generate a delay in seconds

#endif                                               // Ends the DELAY_H header guard
