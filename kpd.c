/* kpd.c                                              // Specifies the keypad source file name
 * Description : 4x4 Matrix Keypad interfacing        // Describes the purpose of this file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : Keypad                                // Specifies the interfaced peripheral
 */

#include <LPC21xx.h>                                  // Includes LPC2148 register definitions
#include "types.h"                                    // Includes user-defined data types
#include "defines.h"                                  // Includes common hardware operation macros
#include "kpd_defines.h"                               // Includes keypad pin configuration macros
#include "lcd.h"                                      // Includes LCD function declarations
#include "defines.h"                                  // Includes common hardware operation macros
#include "delay.h"                                    // Includes delay function declarations

/*
u8 kpmLUT[4][4] =                                     // Old keypad lookup table
{                                                     // Begins the old lookup table
    {0,1,2,3},                                         // First row key values
    {4,5,6,7},                                         // Second row key values
    {8,9,10,11},                                       // Third row key values
    {12,13,14,15}                                      // Fourth row key values
};                                                    // Ends the old lookup table
*/                                                    // Ends the commented-out code

u8 kpmLUT[4][4] =                                     // Stores the characters assigned to each keypad key
{                                                     // Begins the keypad lookup table
    {'7','8','9','/'},                                // First row contains 7, 8, 9, and division keys
    {'4','5','6','x'},                                // Second row contains 4, 5, 6, and multiplication keys
    {'1','2','3','-'},                                // Third row contains 1, 2, 3, and subtraction keys
    {'C','0','=','+'}                                 // Fourth row contains clear, 0, enter, and addition keys
};                                                    // Ends the keypad lookup table

void Initkpd(void)                                    // Initializes the keypad GPIO pins
{                                                     // Begins keypad initialization
    WRITENIBBLE(IODIR1, ROW0, 15);                    // Configures the four row pins as outputs
    // All column pins are configured as inputs       // Column pins are used to detect key presses
    // Column input pins should remain high when idle // Pull-up logic keeps columns at logic HIGH when no key is pressed
}                                                     // Ends keypad initialization

u8 ColScan(void)                                      // Checks whether any keypad column is active
{                                                     // Begins column scanning function
    u8 t;                                             // Declares a variable to store the scan result
    t = (READNIBBLE(IOPIN1, COL0) < 15) ? 0 : 1;       // Returns 0 if any column is LOW, otherwise returns 1
    return t;                                         // Returns the column scan status
}                                                     // Ends column scanning function

u8 RowCheck(void)                                     // Identifies the row containing the pressed key
{                                                     // Begins row checking function
    u8 r;                                             // Declares a variable to store the row number

    for(r = 0; r < 4; r++)                            // Scans all four keypad rows one by one
    {                                                 // Begins row scanning loop
        WRITENIBBLE(IOPIN1, ROW0, ~(1 << r));         // Makes the selected row LOW and keeps the other rows HIGH

        if(!ColScan())                                // Checks whether a key is pressed in the selected row
            break;                                    // Exits the loop when a pressed key is detected
    }                                                 // Ends row scanning loop

    WRITENIBBLE(IOPIN1, ROW0, 0);                     // Drives all four row pins LOW after scanning
    return r;                                         // Returns the detected row number
}                                                     // Ends row checking function

u8 ColCheck(void)                                     // Identifies the column containing the pressed key
{                                                     // Begins column checking function
    u8 c;                                             // Declares a variable to store the column number

    for(c = 0; c < 4; c++)                            // Scans all four keypad columns
    {                                                 // Begins column scanning loop
        if(READBIT(IOPIN1, COL0 + c) == 0)            // Checks whether the current column is LOW
            break;                                    // Exits the loop when the pressed column is found
    }                                                 // Ends column scanning loop

    return c;                                         // Returns the detected column number
}                                                     // Ends column checking function

u8 KeyScan(void)                                      // Scans the keypad and returns the pressed key
{                                                     // Begins keypad scanning function
    u8 r, c, keyV;                                    // Declares variables for row, column, and key value

    while(ColScan());                                 // Waits until any keypad key is pressed

    r = RowCheck();                                   // Identifies the row of the pressed key
    c = ColCheck();                                   // Identifies the column of the pressed key

    keyV = kpmLUT[r][c];                              // Gets the corresponding character from the lookup table

    delay_ms(300);                                    // Adds a delay to reduce repeated detection due to key bouncing

    return keyV;                                      // Returns the pressed key character
}                                                     // Ends keypad scanning function

u32 ReadNum(void)                                     // Reads a multi-digit number from the keypad
{                                                     // Begins number reading function
    u32 keyV, sum = 0;                                // Declares the key value and initializes the number to zero

    while(1)                                          // Repeats until the enter key is pressed
    {                                                 // Begins number entry loop
        keyV = KeyScan();                             // Reads the next pressed keypad key

        if(keyV >= '0' && keyV <= '9')                 // Checks whether the pressed key is a digit
        {                                             // Begins digit processing
            sum = (sum * 10) + (keyV - '0');          // Adds the new digit to the accumulated number
        }                                             // Ends digit processing
        else if(keyV == 'C')                          // Checks whether the clear key is pressed
        {                                             // Begins clear operation
            sum = sum / 10;                           // Removes the last entered digit
        }                                             // Ends clear operation
        else if(keyV == '=')                          // Checks whether the enter key is pressed
        {                                             // Begins enter key operation
            while(ColScan() == 0);                    // Waits until the enter key is released
            delay_s(1);                               // Adds a one-second delay before exiting
            break;                                    // Exits the number entry loop
        }                                             // Ends enter key operation

        CmdLCD(0xC0);                                 // Moves the LCD cursor to the beginning of the second line
        U32LCD(sum);                                  // Displays the entered number on the LCD

        while(ColScan() == 0);                        // Waits until the pressed key is released
        delay_ms(500);                                // Adds a delay before accepting the next key
    }                                                 // Ends number entry loop

    return sum;                                       // Returns the final entered number
}                                                     // Ends number reading function
