
/* lcd.h                                              // Specifies the header file name
 * Description : LCD function declarations             // Describes the purpose of this header file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : 16x2 Alphanumeric LCD                 // Specifies the interfaced LCD module
 */

#ifndef LCD_H                                        // Checks whether LCD_H is not defined
#define LCD_H                                        // Defines LCD_H to prevent multiple inclusion

#include "types.h"                                   // Includes user-defined data types such as u8, s8, u32, and f32

void WriteLCD(u8 byte);                              // Declares the function to write a byte to the LCD
void CmdLCD(u8 cmd);                                 // Declares the function to send a command to the LCD
void InitLCD(void);                                  // Declares the function to initialize the LCD
void CharLCD(u8 asciiVal);                           // Declares the function to display a single character
void StrLCD(s8 *);                                   // Declares the function to display a string
void U32LCD(u32);                                    // Declares the function to display an unsigned 32-bit integer
void S32LCD(s32);                                    // Declares the function to display a signed 32-bit integer
void F32LCD(f32, u8 nDP);                            // Declares the function to display a floating-point value with specified decimal places
void BuildCGRAM(const u8 *p, u8 nBytes);              // Declares the function to create custom characters in LCD CGRAM

#endif                                               // Ends the LCD_H header guard

