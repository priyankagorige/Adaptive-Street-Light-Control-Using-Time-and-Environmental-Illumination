
/* switching.c
 * Description : Handles RTC and streetlight timing configuration
 * Controller  : LPC2148
 * Module      : RTC and Device Switching Configuration
 */

#ifndef SWITCHING_C                              // Checks whether SWITCHING_C is already defined
#define SWITCHING_C                              // Defines SWITCHING_C to prevent multiple inclusions

// LCD command macros
#define LCD_CLEAR_CMD       0x01                 // LCD command to clear the display
#define LCD_LINE1_CMD       0x80                 // LCD command to select the first line
#define LCD_LINE2_CMD       0xC0                 // LCD command to select the second line

// RTC menu option macros
#define RTC_HOUR_OPTION     '1'                  // Key for RTC hour configuration
#define RTC_MIN_OPTION      '2'                  // Key for RTC minute configuration
#define RTC_SEC_OPTION      '3'                  // Key for RTC second configuration
#define RTC_DATE_OPTION     '4'                  // Key for RTC date configuration
#define RTC_MONTH_OPTION    '5'                  // Key for RTC month configuration
#define RTC_YEAR_OPTION     '6'                  // Key for RTC year configuration
#define RTC_DAY_OPTION      '7'                  // Key for RTC day configuration

// Device menu option macros
#define DEVICE_ON_OPTION    '1'                  // Key for streetlight ON-time configuration
#define DEVICE_OFF_OPTION   '2'                  // Key for streetlight OFF-time configuration

// RTC validation macros
#define MAX_HOUR            24                  // Maximum hour limit
#define MAX_MIN_SEC         60                  // Maximum minute and second limit
#define MAX_DATE            31                  // Maximum date limit
#define MAX_MONTH           13                  // Upper boundary used for month validation
#define MAX_DAY             7                   // Maximum day-of-week boundary

// Delay configuration macro
#define CONFIG_DELAY        100                 // Delay duration in milliseconds

#include <lpc21xx.h>                             // Includes LPC21xx microcontroller register definitions
#include "types.h"                               // Includes user-defined data type definitions
#include "rtc.h"                                 // Includes RTC function declarations
#include "kpd.h"                                 // Includes keypad function declarations
#include "lcd.h"                                 // Includes LCD function declarations
#include "delay.h"                               // Includes delay function declarations

s8 ch;                                           // Stores the key pressed on the keypad

extern u32 hour,min,sec,date,month,year,day;     // Accesses RTC variables defined in another source file

// Allows the user to modify RTC time and date settings using the keypad
void Edit_RTC(void)                              // Defines the RTC editing function
{
        CmdLCD(0x01);                            // Clears the LCD display
        CmdLCD(0x80);                            // Moves the cursor to the first line
        StrLCD("1.H2.M3.S4.Dt");                 // Displays RTC hour, minute, second, and date options
        CmdLCD(0xC0);                            // Moves the cursor to the second line
        StrLCD("5.Mon6.Y7.Dy8.E");               // Displays RTC month, year, day, and exit options

        ch=KeyScan();                            // Reads the user's menu selection
        delay_s(1);                              // Waits for one second

        if(ch=='1'){                             // Checks whether the user selected hour configuration
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0x80);                  // Moves the cursor to the first line
                 StrLCD("Enter hour");           // Asks the user to enter the hour
                 hour=ReadNum();                 // Reads the hour entered through the keypad
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0xC0);                  // Moves the cursor to the second line
                 U32LCD(hour);                   // Displays the entered hour

                 if(hour<24)                    // Checks whether the hour is within the valid range
                     HOUR=hour;                 // Updates the RTC hour register
                 else                           // Executes when the entered hour is invalid
                 {
                    CmdLCD(0x01);               // Clears the LCD
                    CmdLCD(0xC0);               // Moves the cursor to the second line
                    StrLCD("Invalid");          // Displays an invalid value message

                 }                              // Ends the hour validation block
        }                                        // Ends the hour option

        else if(ch=='2'){                        // Checks whether the user selected minute configuration
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0x80);                  // Moves the cursor to the first line
                 StrLCD("Enter min");            // Asks the user to enter the minutes
                 min=ReadNum();                 // Reads the entered minutes
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0xC0);                  // Moves the cursor to the second line
                 U32LCD(min);                   // Displays the entered minutes

                 if(min<60)                     // Checks whether the minutes are valid
                        MIN=min;                // Updates the RTC minute register
                 if(hour<24)                    // Checks whether the hour is within the valid range
                     HOUR=hour;                 // Updates the RTC hour register
                 else                           // Executes when the hour is invalid
                 {
                    CmdLCD(0x01);               // Clears the LCD
                    CmdLCD(0xC0);               // Moves the cursor to the second line
                    StrLCD("Invalid");          // Displays an invalid value message

                 }                              // Ends the hour validation block
        }                                        // Ends the minute option

        else if(ch=='3'){                        // Checks whether the user selected second configuration
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0x80);                  // Moves the cursor to the first line
                 StrLCD("Enter sec");            // Asks the user to enter the seconds
                 sec=ReadNum();                 // Reads the entered seconds
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0xC0);                  // Moves the cursor to the second line
                 U32LCD(sec);                   // Displays the entered seconds

                 if(sec<60)                     // Checks whether the seconds are valid
                        SEC=sec;                // Updates the RTC second register
                 if(hour<24)                    // Checks whether the hour is within the valid range
                     HOUR=hour;                 // Updates the RTC hour register
                 else                           // Executes when the hour is invalid
                 {
                    CmdLCD(0x01);               // Clears the LCD
                    CmdLCD(0xC0);               // Moves the cursor to the second line
                    StrLCD("Invalid");          // Displays an invalid value message

                 }                              // Ends the hour validation block
        }                                        // Ends the second option

        else if(ch=='4'){                        // Checks whether the user selected date configuration
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0x80);                  // Moves the cursor to the first line
                 StrLCD("Enter date");           // Asks the user to enter the date
                 date=ReadNum();                // Reads the entered date
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0xC0);                  // Moves the cursor to the second line
                 U32LCD(date);                  // Displays the entered date

                 if(date<=31 && date!=0)        // Checks whether the date is within the basic valid range
                        DOM=date;               // Updates the RTC date register
                 if(hour<24)                    // Checks whether the hour is within the valid range
                     HOUR=hour;                 // Updates the RTC hour register
                 else                           // Executes when the hour is invalid
                 {
                    CmdLCD(0x01);               // Clears the LCD
                    CmdLCD(0xC0);               // Moves the cursor to the second line
                    StrLCD("Invalid");          // Displays an invalid value message

                 }                              // Ends the hour validation block
        }                                        // Ends the date option

        else if(ch=='5'){                        // Checks whether the user selected month configuration
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0x80);                  // Moves the cursor to the first line
                 StrLCD("Enter month");          // Asks the user to enter the month
                 month=ReadNum();               // Reads the entered month
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0xC0);                  // Moves the cursor to the second line
                 U32LCD(month);                 // Displays the entered month

                 if(month<13 && month!=0)       // Checks whether the month is between 1 and 12
                        MONTH=month;            // Updates the RTC month register
                 if(hour<24)                    // Checks whether the hour is within the valid range
                     HOUR=hour;                 // Updates the RTC hour register
                 else                           // Executes when the hour is invalid
                 {
                    CmdLCD(0x01);               // Clears the LCD
                    CmdLCD(0xC0);               // Moves the cursor to the second line
                    StrLCD("Invalid");          // Displays an invalid value message

                 }                              // Ends the hour validation block
        }                                        // Ends the month option

        else if(ch=='6'){                        // Checks whether the user selected year configuration
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0x80);                  // Moves the cursor to the first line
                 StrLCD("Enter year");           // Asks the user to enter the year
                 year=ReadNum();                // Reads the entered year
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0xC0);                  // Moves the cursor to the second line
                 U32LCD(year);                  // Displays the entered year
                 YEAR=year;                     // Updates the RTC year register
        }                                        // Ends the year option

        else if(ch=='7'){                        // Checks whether the user selected day configuration
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0x80);                  // Moves the cursor to the first line
                 StrLCD("Enter day");            // Asks the user to enter the day of the week
                 day=KeyScan();                 // Reads the day selection from the keypad
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0xC0);                  // Moves the cursor to the second line
                 U32LCD(day);                   // Displays the entered day

                 if(DOW<7)                      // Checks whether the current day register is in range
                        DOW=day;                // Updates the RTC day-of-week register
        }                                        // Ends the day option

        else{                                    // Executes when the user selects the return option
                 CmdLCD(0x01);                  // Clears the LCD
                 CmdLCD(0x80);                  // Moves the cursor to the first line
                 StrLCD("Return to main");       // Displays the return message
                 return;                        // Exits the RTC editing function
        }                                        // Ends the return option
}                                                // Ends the Edit_RTC function

// Accesses the device ON and OFF time variables defined in another source file
extern u32 on_hr,on_min,off_hr,off_min;          // Declares external streetlight schedule variables

// Allows the user to configure the streetlight ON and OFF timings
void Edit_Device(s32 *ontime,s32 *offtime)       // Defines the streetlight timing configuration function
{
         CmdLCD(0x01);                           // Clears the LCD
         CmdLCD(0x80);                           // Moves the cursor to the first line
         StrLCD("1.Ontime 3.Exit");              // Displays the ON-time and exit options
         CmdLCD(0xC0);                           // Moves the cursor to the second line
         StrLCD("2.Offtime");                    // Displays the OFF-time option

         ch=KeyScan();                           // Reads the user's menu selection

         if(ch=='1')                             // Checks whether the user selected ON-time configuration
         {
                CmdLCD(0x01);                   // Clears the LCD
                CmdLCD(0x80);                   // Moves the cursor to the first line
                StrLCD("On_Hr");                 // Asks the user to enter the ON hour
                on_hr=ReadNum();                 // Reads the ON hour
                CmdLCD(0x01);                   // Clears the LCD
                CmdLCD(0xC0);                   // Moves the cursor to the second line
                U32LCD(on_hr);                   // Displays the ON hour
                delay_ms(100);                  // Adds a short delay

                CmdLCD(0x01);                   // Clears the LCD
                CmdLCD(0x80);                   // Moves the cursor to the first line
                StrLCD("On_Min");                // Asks the user to enter the ON minutes
                on_min=ReadNum();                // Reads the ON minutes
                CmdLCD(0x01);                   // Clears the LCD
                CmdLCD(0xC0);                   // Moves the cursor to the second line
                U32LCD(on_min);                  // Displays the ON minutes
                delay_ms(100);                  // Adds a short delay
         }                                       // Ends the ON-time configuration block

         else if(ch=='2'){                       // Checks whether the user selected OFF-time configuration
                CmdLCD(0x01);                   // Clears the LCD
                CmdLCD(0x80);                   // Moves the cursor to the first line
                StrLCD("1.Off_Hr");              // Asks the user to enter the OFF hour
                off_hr=ReadNum();                // Reads the OFF hour
                CmdLCD(0x01);                   // Clears the LCD
                CmdLCD(0xC0);                   // Moves the cursor to the second line
                U32LCD(off_hr);                  // Displays the OFF hour
                delay_ms(100);                  // Adds a short delay

                CmdLCD(0x01);                   // Clears the LCD
                CmdLCD(0x80);                   // Moves the cursor to the first line
                StrLCD("Off_Min");               // Asks the user to enter the OFF minutes
                off_min=ReadNum();               // Reads the OFF minutes
                CmdLCD(0x01);                   // Clears the LCD
                CmdLCD(0xC0);                   // Moves the cursor to the second line
                U32LCD(off_min);                 // Displays the OFF minutes
                delay_ms(100);                  // Adds a short delay
         }                                       // Ends the OFF-time configuration block

         else{                                   // Executes when the user selects the exit option
               CmdLCD(0x01);                     // Clears the LCD
               CmdLCD(0x80);                     // Moves the cursor to the first line
               // StrLCD("Return to main");      // Commented-out return message display statement
               return;                           // Exits the device configuration function
         }                                       // Ends the exit option
}                                                // Ends the Edit_Device function

#endif                                           // Ends the SWITCHING_C header guard
