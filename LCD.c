
/*******************************************************************************
 * File Name    : LCD.c
 * Description  : LCD interfacing and display functions
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#include "types.h"             // Includes user-defined data type definitions
#include <LPC21xx.h>           // Includes LPC2148 register definitions
#include "LCD_defines.h"       // Includes LCD pin and command definitions
#include "defines.h"           // Includes common bit and byte manipulation macros
#include "delay.h"             // Includes delay function declarations
#include "LCD.h"               // Includes LCD function declarations

// Function to send 8-bit data to LCD
void Writelcd(u8 dat)
{
	WRITEBYTE(IOPIN0, LCD_DATA, dat);  // Sends 8-bit data to the LCD data pins
	
	IOCLR0 = (1 << LCD_RW);            // Sets RW LOW to select LCD write operation

	IOSET0 = (1 << LCD_EN);            // Sets Enable HIGH to start data transfer
	delay_US(1);                       // Provides the required LCD data setup time

	IOCLR0 = (1 << LCD_EN);            // Sets Enable LOW to complete data transfer
	delay_MS(2);                       // Waits for the LCD operation to complete
}

// Function to send commands to LCD
void Cmdlcd(u8 cmd)
{
	IOCLR0 = 1 << LCD_RS;              // Sets RS LOW to select the LCD command register
	Writelcd(cmd);                     // Sends the command to the LCD
}

// Function to display a single character on LCD
void Charlcd(u8 asciival)
{
	IOSET0 = 1 << LCD_RS;              // Sets RS HIGH to select the LCD data register
	Writelcd(asciival);                // Sends the character data to the LCD
}

// Function to initialize LCD
void Initlcd(void)
{
		
	IODIR0 |= ((0xFF << LCD_DATA) |
			(1 << LCD_RS) |
			(1 << LCD_RW) |
			(1 << LCD_EN));    // Configures LCD data, RS, RW, and EN pins as GPIO outputs

	delay_MS(15);                      // Waits for the LCD power-on initialization time

	Cmdlcd(0x30);                      // Sends the initial command for 8-bit interface setup
	delay_MS(4);                       // Waits for the LCD to process the command

	delay_US(100);                     // Provides the required initialization delay

	Cmdlcd(0x30);                      // Repeats the 8-bit interface initialization command
	delay_US(100);                     // Waits for the LCD to process the command

	Cmdlcd(0x30);                      // Sends the 8-bit interface initialization command again

	Cmdlcd(MODE_8BIT_2LINE);           // Configures the LCD for 8-bit mode and two-line display
	Cmdlcd(DSP_ON_CUR_OFF);            // Turns ON the display and turns OFF the cursor
	Cmdlcd(CLEAR_LCD);                 // Clears all characters from the LCD
	Cmdlcd(SHIFT_CUR_RIGHT);           // Sets the cursor movement direction to the right

}

// Function to display a string on LCD
void Strlcd(s8 *s)
{
while(*s)                            // Continues until the null terminator is encountered
{
	Charlcd(*s++);                     // Displays the current character and advances the pointer
}
}

// Function to display an unsigned 32-bit number on LCD
void u32lcd(u32 n)
{
	u8 a[10];                          // Declares an array to store the individual digits
	s32 i = 0;                         // Initializes the digit array index

	if(n == 0)                         // Checks whether the input number is zero
	{
		Charlcd('0');                    // Displays zero on the LCD
	}
	else
	{
		while(n > 0)                     // Extracts digits until the number becomes zero
		{
			a[i] = (n % 10) + 48;          // Extracts the last digit and converts it to ASCII
			n /= 10;                       // Removes the extracted digit from the number
			i++;                           // Advances to the next array position
		}

		for(--i; i >= 0; i--)            // Traverses the stored digits in reverse order
		{
			Charlcd(a[i]);                  // Displays each digit in the correct order
		}
	}

}
