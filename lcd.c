/* lcd.c                                              // Specifies the source file name
 * Description : LCD interfacing function definitions  // Describes the purpose of this file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : 16x2 Alphanumeric LCD                 // Specifies the interfaced LCD module
 */

#include <LPC21xx.h>                                  // Includes LPC2148 register definitions
#include "lcd_defines.h"                               // Includes LCD pin and command definitions
#include "defines.h"                                  // Includes bit manipulation macros
#include "types.h"                                    // Includes user-defined data types
#include "delay.h"                                    // Includes software delay function declarations

void WriteLCD(u8 byte)                                // Writes a command or data byte to the LCD
{                                                     // Begins LCD write function
    IOCLR0 = 1 << LCD_RW;                             // Selects the LCD write operation by making RW LOW
    WRITEBYTE(IOPIN0, LCD_DATA, byte);                // Places the 8-bit value on LCD data pins D0 to D7
    IOSET0 = 1 << LCD_EN;                             // Makes the enable pin HIGH to start the write pulse
    delay_us(1);                                      // Provides the required enable pulse duration
    IOCLR0 = 1 << LCD_EN;                             // Makes the enable pin LOW to latch the data or command
    delay_ms(2);                                      // Waits for the LCD to complete the operation
}                                                     // Ends LCD write function

void CmdLCD(u8 cmd)                                   // Sends a command instruction to the LCD
{                                                     // Begins LCD command function
    IOCLR0 = 1 << LCD_RS;                             // Selects the LCD command register by making RS LOW
    WriteLCD(cmd);                                    // Sends the command byte to the LCD
}                                                     // Ends LCD command function

void InitLCD(void)                                    // Initializes the LCD module
{                                                     // Begins LCD initialization function
    // Configures LCD data and control pins as GPIO outputs
    // WRITEBYTE(IODIR0, LCD_DATA, 0xFF);              // Alternative method to configure LCD data pins as outputs
    // SETBIT(IODIR0, LCD_RS);                         // Alternative method to configure RS pin as output
    // SETBIT(IODIR0, LCD_RW);                         // Alternative method to configure RW pin as output
    // SETBIT(IODIR0, LCD_EN);                         // Alternative method to configure EN pin as output

    IODIR0 |= (0xFF << LCD_DATA) | (1 << LCD_RS) |    // Configures LCD data pins and RS pin as outputs
              (1 << LCD_RW) | (1 << LCD_EN);          // Configures LCD RW and EN pins as outputs

    delay_ms(15);                                     // Waits for LCD power-on initialization
    CmdLCD(0x30);                                     // Sends the first initialization command
    delay_ms(4);                                      // Waits for the LCD to process the command
    delay_us(100);                                    // Provides an additional initialization delay
    CmdLCD(0x30);                                     // Sends the second initialization command
    delay_us(100);                                    // Waits before sending the next initialization command
    CmdLCD(0x30);                                     // Sends the third initialization command
    CmdLCD(MODE_8BIT_2LINE);                          // Configures the LCD for 8-bit mode and two display lines
    CmdLCD(DSP_ON_CUR_OFF);                           // Turns ON the display and turns OFF the cursor
    CmdLCD(CLEAR_LCD);                                // Clears the LCD display
    CmdLCD(SHIFT_CUR_RIGHT);                          // Sets the cursor movement direction to right
}                                                     // Ends LCD initialization function

void CharLCD(u8 asciiVal)                             // Displays a single character on the LCD
{                                                     // Begins character display function
    IOSET0 = 1 << LCD_RS;                             // Selects the LCD data register by making RS HIGH
    WriteLCD(asciiVal);                               // Sends the character data to the LCD
}                                                     // Ends character display function

void StrLCD(s8 *s)                                    // Displays a string on the LCD
{                                                     // Begins string display function
    while(*s)                                         // Continues until the null character is reached
        CharLCD(*s++);                                // Displays the current character and moves to the next character
}                                                     // Ends string display function

void U32LCD(u32 n)                                    // Displays an unsigned 32-bit integer on the LCD
{                                                     // Begins unsigned integer display function
    s32 i = 0;                                        // Initializes the digit array index
    u8 a[10];                                         // Creates an array to store up to 10 decimal digits

    if(n == 0)                                        // Checks whether the input number is zero
    {                                                 // Begins zero handling
        CharLCD('0');                                 // Displays zero on the LCD
    }                                                 // Ends zero handling
    else                                              // Executes when the number is non-zero
    {                                                 // Begins non-zero number processing
        while(n > 0)                                  // Extracts digits until the number becomes zero
        {                                             // Begins digit extraction loop
            a[i++] = (n % 10) + 48;                   // Extracts the last digit and converts it to ASCII
            n /= 10;                                  // Removes the last digit from the number
        }                                             // Ends digit extraction loop

        for(--i; i >= 0; i--)                         // Displays the stored digits in reverse order
        {                                             // Begins digit display loop
            CharLCD(a[i]);                            // Displays the current digit on the LCD
        }                                             // Ends digit display loop
    }                                                 // Ends non-zero number processing
}                                                     // Ends unsigned integer display function

void S32LCD(s32 n)                                    // Displays a signed 32-bit integer on the LCD
{                                                     // Begins signed integer display function
    if(n < 0)                                         // Checks whether the number is negative
    {                                                 // Begins negative number handling
        CharLCD('-');                                 // Displays the negative sign
        n = -n;                                       // Converts the negative number to a positive value
    }                                                 // Ends negative number handling

    U32LCD(n);                                        // Displays the numeric value on the LCD
}                                                     // Ends signed integer display function

void F32LCD(f32 fn, u8 nDP)                           // Displays a floating-point number with specified decimal places
{                                                     // Begins floating-point display function
    u32 n, i;                                         // Declares variables for the integer part and loop counter

    if(fn < 0.0)                                      // Checks whether the floating-point number is negative
    {                                                 // Begins negative number handling
        CharLCD('-');                                 // Displays the negative sign
        fn = -fn;                                     // Converts the value to positive
    }                                                 // Ends negative number handling

    n = fn;                                           // Extracts the integer part of the floating-point value
    U32LCD(n);                                        // Displays the integer part on the LCD
    CharLCD('.');                                     // Displays the decimal point

    for(i = 0; i < nDP; i++)                          // Repeats for the requested number of decimal places
    {                                                 // Begins decimal digit extraction loop
        fn = (fn - n) * 10;                            // Extracts the next decimal digit
        n = fn;                                       // Stores the extracted digit as an integer
        CharLCD(n + 48);                              // Converts the digit to ASCII and displays it
    }                                                 // Ends decimal digit extraction loop
}                                                     // Ends floating-point display function

void BuildCGRAM(u8 *p, u8 nBytes)                     // Creates a custom character in the LCD CGRAM
{                                                     // Begins custom character creation function
    u32 i;                                            // Declares a loop counter

    CmdLCD(GOTO_CGRAM_START);                         // Selects the starting address of LCD CGRAM
    IOCLR0 = 1 << LCD_RW;                             // Selects LCD write operation
    IOSET0 = 1 << LCD_RS;                             // Selects the LCD data register

    for(i = 0; i < nBytes; i++)                       // Iterates through the custom character pattern bytes
    {                                                 // Begins CGRAM data writing loop
        // Writes custom character pattern data to CGRAM
        WriteLCD(p[i]);                               // Sends the current pattern byte to the LCD
    }                                                 // Ends CGRAM data writing loop

    CmdLCD(GOTO_LINE1_POS0);                          // Returns the LCD address counter to the first line
}                                                     // Ends custom character creation function
