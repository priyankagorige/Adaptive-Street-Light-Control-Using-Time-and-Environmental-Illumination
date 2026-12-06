
/* lcd_defines.h                                      // Specifies the header file name
 * Description : LCD command and pin configuration     // Describes the purpose of this header file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : HD44780-compatible LCD                // Specifies the LCD controller
 */

#ifndef LCD_DEFINES_H                                // Checks whether LCD_DEFINES_H is not defined
#define LCD_DEFINES_H                                // Defines LCD_DEFINES_H to prevent multiple inclusion

// HD44780 LCD command definitions
#define CLEAR_LCD            0x01                    // Clears the LCD display and returns the cursor to the home position
#define RET_CUR_HOME         0x02                    // Returns the cursor to the home position without clearing the display
#define SHIFT_CUR_RIGHT      0x06                    // Moves the cursor one position to the right after writing data
#define SHIFT_CUR_LEFT       0x07                    // Moves the cursor one position to the left after writing data
#define DSP_OFF              0x08                    // Turns OFF the LCD display
#define DSP_ON_CUR_OFF       0x0C                    // Turns ON the display and turns OFF the cursor
#define DSP_ON_CUR_ON        0x0E                    // Turns ON the display and cursor
#define DSP_ON_CUR_BLINK     0x0F                    // Turns ON the display and makes the cursor blink
#define SHIFT_DISP_LEFT      0x10                    // Shifts the entire display one position to the left
#define SHIFT_DISP_RIGHT     0x14                    // Shifts the entire display one position to the right
#define MODE_8BIT_1LINE      0x30                    // Configures the LCD in 8-bit mode with one display line
#define MODE_4BIT_1LINE      0x20                    // Configures the LCD in 4-bit mode with one display line
#define MODE_8BIT_2LINE      0x38                    // Configures the LCD in 8-bit mode with two display lines
#define MODE_4BIT_2LINE      0x28                    // Configures the LCD in 4-bit mode with two display lines
#define GOTO_LINE1_POS0      0x80                    // Sets the cursor to the first line, first position
#define GOTO_LINE2_POS0      0xC0                    // Sets the cursor to the second line, first position
#define GOTO_LINE3_POS0      0x94                    // Sets the cursor to the third line, first position
#define GOTO_LINE4_POS0      0xD4                    // Sets the cursor to the fourth line, first position
#define GOTO_CGRAM_START     0x40                    // Selects the starting address of LCD CGRAM

// LCD GPIO connection pin definitions
#define LCD_DATA             8                       // Defines P0.8 to P0.15 as the 8-bit LCD data pins
#define LCD_RS               17                      // Connects the LCD RS pin to P0.17
#define LCD_RW               19                      // Connects the LCD RW pin to P0.19
#define LCD_EN               18                      // Connects the LCD EN pin to P0.18

#endif                                               // Ends the LCD_DEFINES_H header guard
