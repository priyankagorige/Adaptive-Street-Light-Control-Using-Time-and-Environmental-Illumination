
/*******************************************************************************
 * File Name    : LCD.h
 * Description  : Function declarations for LCD interfacing and display
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef LCD_H                    // Prevents multiple inclusion of this header file
#define LCD_H                    // Defines the LCD header guard

#include "types.h"               // Includes user-defined data type definitions

void Writelcd(u8 dat);            // Declares the function to send 8-bit data to LCD
void Cmdlcd(u8 cmd);              // Declares the function to send commands to LCD
void Charlcd(u8 asciival);        // Declares the function to display a single character
void Initlcd(void);               // Declares the function to initialize LCD
void Strlcd(s8 *);                 // Declares the function to display a string
void u32lcd(u32 n);               // Declares the function to display an unsigned 32-bit number

#endif                           // Ends the LCD header guard

