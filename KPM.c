
/*******************************************************************************
 * File Name    : KPM.c
 * Description  : 4x4 Matrix Keypad interfacing and key detection
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#include <LPC21xx.h>                 // Includes LPC2148 microcontroller register definitions
#include "types.h"                   // Includes user-defined data type definitions
#include "delay.h"                   // Includes delay function declarations
#include "defines.h"                 // Includes general-purpose bit manipulation macros
#include "KPM_defines.h"              // Includes keypad pin configuration definitions
#include "KPM.h"                     // Includes keypad function declarations
#include "LCD.h"                     // Includes LCD function declarations
#include "LCD_defines.h"              // Includes LCD command and position definitions

// Keypad table to identify the pressed key
u8 kpmLUT[4][4]=                    // Stores the characters corresponding to keypad row and column positions
{
    {'1','2','3','A'},              // Defines keys in the first row
    {'4','5','6','X'},              // Defines keys in the second row
    {'7','8','9','B'},              // Defines keys in the third row
    {'*','0','=','C'}               // Defines keys in the fourth row
};

// Function to initialize the keypad
void InitKPM(void)
{
    // Configures all row pins as output
    SETBIT(IODIR1,ROW0);             // Configures ROW0 pin as output
    SETBIT(IODIR1,ROW1);             // Configures ROW1 pin as output
    SETBIT(IODIR1,ROW2);             // Configures ROW2 pin as output
    SETBIT(IODIR1,ROW3);             // Configures ROW3 pin as output

    // All column lines are input and remain HIGH
    // Default input pins are HIGH
}

// Function to scan the status of all keypad columns
u8 ColScan(void)
{
    u8 t;                            // Declares a variable to store the combined column status

    // Reads the status of all columns
    t=READBIT(IOPIN1,COL0)&          // Reads the logic status of column 0
      READBIT(IOPIN1,COL1)&          // Reads the logic status of column 1
      READBIT(IOPIN1,COL2)&          // Reads the logic status of column 2
      READBIT(IOPIN1,COL3);          // Reads the logic status of column 3

    return t;                        // Returns the column status
}

// Function to identify which row key is pressed
u8 RowCheck(void)
{
    u8 r;                            // Declares a variable to store the detected row number

    IOCLR1 = (1 << ROW0);            // Makes ROW0 LOW
    IOSET1 = (1 << ROW1);            // Makes ROW1 HIGH
    IOSET1 = (1 << ROW2);            // Makes ROW2 HIGH
    IOSET1 = (1 << ROW3);            // Makes ROW3 HIGH

    if(ColScan() == 0)               // Checks whether a key is pressed in row 0
    {
        r = 0;                       // Stores row number as 0
        goto last;                   // Jumps to the last section
    }

    IOSET1 = (1 << ROW0);            // Makes ROW0 HIGH
    IOCLR1 = (1 << ROW1);            // Makes ROW1 LOW
    IOSET1 = (1 << ROW2);            // Makes ROW2 HIGH
    IOSET1 = (1 << ROW3);            // Makes ROW3 HIGH

    if(ColScan() == 0)               // Checks whether a key is pressed in row 1
    {
        r = 1;                       // Stores row number as 1
        goto last;                   // Jumps to the last section
    }

    IOSET1 = (1 << ROW0);            // Makes ROW0 HIGH
    IOSET1 = (1 << ROW1);            // Makes ROW1 HIGH
    IOCLR1 = (1 << ROW2);            // Makes ROW2 LOW
    IOSET1 = (1 << ROW3);            // Makes ROW3 HIGH

    if(ColScan() == 0)               // Checks whether a key is pressed in row 2
    {
        r = 2;                       // Stores row number as 2
        goto last;                   // Jumps to the last section
    }

    IOSET1 = (1 << ROW0);            // Makes ROW0 HIGH
    IOSET1 = (1 << ROW1);            // Makes ROW1 HIGH
    IOSET1 = (1 << ROW2);            // Makes ROW2 HIGH
    IOCLR1 = (1 << ROW3);            // Makes ROW3 LOW

    if(ColScan() == 0)               // Checks whether a key is pressed in row 3
    {
        r = 3;                       // Stores row number as 3
    }

last:
    // Makes all row pins LOW
    IOCLR1 = (1 << ROW0);            // Makes ROW0 LOW
    IOCLR1 = (1 << ROW1);            // Makes ROW1 LOW
    IOCLR1 = (1 << ROW2);            // Makes ROW2 LOW
    IOCLR1 = (1 << ROW3);            // Makes ROW3 LOW

    return r;                        // Returns the detected row number
}

// Function to identify which column key is pressed
u8 ColCheck(void)
{
    u8 c;                            // Declares a variable to store the detected column number

    if(READBIT(IOPIN1,COL0)==0)      // Checks whether column 0 is LOW
        c=0;                         // Stores column number as 0
    else if(READBIT(IOPIN1,COL1)==0) // Checks whether column 1 is LOW
        c=1;                         // Stores column number as 1
    else if(READBIT(IOPIN1,COL2)==0) // Checks whether column 2 is LOW
        c=2;                         // Stores column number as 2
    else if(READBIT(IOPIN1,COL3)==0) // Checks whether column 3 is LOW
        c=3;                         // Stores column number as 3

    return c;                        // Returns the detected column number
}

// Function to identify the pressed key
u8 KeyScan(void)
{
    u8 r,c,keyV;                     // Declares variables to store row, column and pressed key values

    while(ColScan());                // Waits until a key is pressed

    r=RowCheck();                    // Identifies the row in which the key was pressed

    c=ColCheck();                    // Identifies the column in which the key was pressed

    keyV=kpmLUT[r][c];               // Retrieves the pressed key value from the keypad lookup table

    return keyV;                     // Returns the pressed key value
}

// Function to read a number from the keypad
u32 ReadNum(void)
{
    u32 keyV,sum=0;                  // Declares variables to store the pressed key and entered number

    while(1)                         // Repeats until a non-numeric key is pressed
    {
        keyV=KeyScan();              // Reads the pressed key from the keypad

        delay_MS(300);               // Provides a delay of 300 milliseconds

        if((keyV>='0') && (keyV<='9')) // Checks whether the pressed key is a digit
        {
            sum=(sum*10)+(keyV-'0'); // Converts the character into a number and adds it to sum

            Cmdlcd(GOTO_LINE2_POS0); // Moves the LCD cursor to the beginning of the second line

            Strlcd("                "); // Clears the second LCD line using blank spaces

            Cmdlcd(GOTO_LINE2_POS0); // Moves the LCD cursor back to the beginning of the second line

            u32lcd(sum);             // Displays the entered number on the LCD

            while(ColScan()==0);     // Waits until the pressed key is released
        }
        else if(keyV=='X')           // Checks whether the backspace key is pressed
        {
            sum=sum/10;              // Removes the last digit from the entered number

            Cmdlcd(GOTO_LINE2_POS0); // Moves the LCD cursor to the beginning of the second line

            Strlcd("                "); // Clears the second LCD line using blank spaces

            Cmdlcd(GOTO_LINE2_POS0); // Moves the LCD cursor back to the beginning of the second line

            if(sum)                  // Checks whether the remaining number is non-zero
            {
                u32lcd(sum);         // Displays the remaining number on the LCD
            }

            while(ColScan()==0);     // Waits until the pressed key is released
        }
        else
        {
            if(keyV=='C')            // Checks whether the CLEAR key is pressed
            {
                Cmdlcd(CLEAR_LCD);   // Clears the LCD display
            }

            while(ColScan()==0);     // Waits until the pressed key is released

            break;                   // Stops reading the number
        }
    }

    return sum;                      // Returns the entered number
}

/*
u32 ReadNum(void)
{
    u32 keyV, sum=0;            // keyV stores the pressed key and sum stores the entered number

    while(1)                    // Repeats continuously until the user presses '='
    {
        keyV=KeyScan();         // Scans the keypad and returns the pressed key
        delay_MS(100)

        // Checks whether the pressed key is a digit from 0 to 9
        if(keyV>='0' && keyV<='9')
        {
            sum=(sum*10)+(keyV-'0');          // Adds the newly pressed digit to the existing number
                                              // Example: sum=12, keyV='3', new sum=123
        }

        // Checks whether the user pressed 'X' for backspace
        else if(keyV=='X')
        {
            sum=sum/10;                      // Removes the last digit from the number
        }

        // Checks whether the user pressed 'C' for clear
        else if(keyV=='C')
        {
            sum=0;                           // Clears the complete entered number
        }

        // Checks whether the user pressed '=' to finish entering the number
        else if(keyV=='=')
        {
            while(ColScan()==0);             // Waits until the '=' key is released
            break;                           // Exits the while loop
        }

        Cmdlcd(GOTO_LINE2_POS0);             // Moves the LCD cursor to the beginning of the second line

        Strlcd("                ");          // Clears the second line by displaying 16 blank spaces

        Cmdlcd(GOTO_LINE2_POS0);             // Moves the LCD cursor back to the beginning of the second line

        u32lcd(sum);                         // Displays the currently entered number on the LCD

        while(ColScan()==0);                 // Waits until the pressed key is released
    }
    return sum;                              // Returns the final entered number to the calling function
}  */

// Function to read a number and store the last pressed key
void ReadNum2(u32 *num,u8 *lastKey)
{
    u32 count=0;                             // Initializes the digit counter to zero

    while(1)                                 // Repeats until a non-numeric key is pressed
    {
        *lastKey=KeyScan();                  // Reads the pressed key and stores it in lastKey

        if(((*lastKey>='0')&&(*lastKey<='9'))
              && (count<4))                  // Checks whether the key is a digit and count is below 4
        {
            *num=(*num * 10)+(*lastKey-'0'); // Converts the character into a number and adds it to num

            Cmdlcd(GOTO_LINE2_POS0+count++); // Moves the LCD cursor to the next position

            Charlcd('*');                    // Displays * instead of the actual entered digit

            while(ColScan()==0);             // Waits until the pressed key is released
        }
        else
        {
            if(*lastKey=='C')                // Checks whether the CLEAR key is pressed
            {
                Cmdlcd(CLEAR_LCD);           // Clears the LCD display
            }

            while(ColScan()==0);             // Waits until the pressed key is released

            break;                           // Stops reading the number
        }
    }
}
