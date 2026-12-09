
/*******************************************************************************
 * File Name    : LCD_defines.h
 * Description  : LCD command and pin definitions for HD44780-compatible LCD
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef LCD_DEFINES_H             // Prevents multiple inclusion of this header file
#define LCD_DEFINES_H             // Defines the LCD definitions header guard

// HD44780 LCD command definitions

#define CLEAR_LCD           0x01  // Clears the display and returns the cursor to the home position
#define RET_CUR_HOME        0x02  // Returns the cursor to the home position
#define SHIFT_CUR_RIGHT     0x06  // Moves the cursor position to the right after writing data
#define SHIFT_CUR_LEFT      0x07  // Moves the cursor position to the left after writing data
#define DSP_OFF             0x08  // Turns OFF the LCD display
#define DSP_ON_CUR_OFF      0x0C  // Turns ON the display and turns OFF the cursor
#define DSP_ON_CUR_ON       0x0E  // Turns ON the display and cursor
#define DSP_ON_CUR_BLK      0x0F  // Turns ON the display with a blinking cursor
#define SHIFT_DSP_LEFT      0x10  // Shifts the entire display to the left
#define SHIFT_DSP_RIGHT     0x14  // Shifts the entire display to the right

// LCD operating mode definitions

#define MODE_8BIT_1LINE     0x30  // Configures the LCD for 8-bit mode and one-line display
#define MODE_4BIT_1LINE     0x20  // Configures the LCD for 4-bit mode and one-line display
#define MODE_8BIT_2LINE     0x38  // Configures the LCD for 8-bit mode and two-line display
#define MODE_4BIT_2LINE     0x28  // Configures the LCD for 4-bit mode and two-line display

// LCD cursor position and character memory definitions

#define GOTO_LINE1_POS0     0x80  // Sets the cursor to the first position of line 1
#define GOTO_LINE2_POS0     0xC0  // Sets the cursor to the first position of line 2
#define GOTO_LINE3_POS0     0x94  // Sets the cursor to the first position of line 3
#define GOTO_LINE4_POS0     0xD4  // Sets the cursor to the first position of line 4
#define GOTO_CGRAM_START    0x40  // Sets the starting address of CGRAM

// LCD pin connection definitions

#define LCD_DATA 8                // Defines the starting pin for the 8-bit LCD data bus
#define LCD_RS   4                // Defines the LCD Register Select pin
#define LCD_RW   6                // Defines the LCD Read/Write pin
#define LCD_EN   5                // Defines the LCD Enable pin

#define LCD_MODE 8                // Defines the LCD interface mode as 8-bit

#endif                           // Ends the LCD definitions header guard
