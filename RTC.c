
/*******************************************************************************
 * File Name    : RTC.c
 * Description  : Real Time Clock initialization, time and date configuration,
 *                and LCD display functions
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#include <LPC21xx.h>             // Includes LPC2148 microcontroller register definitions
#include "types.h"                // Includes user-defined data type definitions
#include "RTC.h"                  // Includes RTC function declarations
#include "LCD.h"                  // Includes LCD function declarations
#include "LCD_defines.h"          // Includes LCD command and pin definitions

// Function to initialize RTC
void Init_RTC(void)
{
    /*  CCR = 0x02;                          // Disables RTC and resets the clock divider

 CIIR = 0;                            // Disables RTC counter increment interrupts

PREINT = (PCLK/32768)-1
 PREINT = 456;                        // Loads the integer part of the prescaler value

PREFRAC = PCLK - ((PREINT + 1) * 32768)
 PREFRAC = 25024;                     // Loads the fractional part of the prescaler value

 SEC = 38;                            // Sets the initial seconds value
 MIN = 59;                            // Sets the initial minutes value
HOUR = 17;                            // Sets the initial hours value

   DOM = 10;                           // Sets the initial date
  MONTH = 11;                          // Sets the initial month
    YEAR = 2026;                       // Sets the initial year
    DOW = 2;                           // Sets the day of the week

    CCR = 0x01;                        // Enables the RTC and starts the clock
  */

/*  if((CCR&0X01)==0)
    //{
            
            CCR=1<<1;                  // Resets the RTC clock divider

            PREINT = 456;              // Loads the integer prescaler value
            PREFRAC = 25024;           // Loads the fractional prescaler value

            CCR=(1<<0|1<<4);           // Enables the RTC and selects the external clock source
            SEC = 50;                 // Sets the initial seconds value
            MIN = 59;                 // Sets the initial minutes value
            HOUR = 23;                // Sets the initial hours value

            DOM = 10;                 // Sets the initial date
            MONTH = 11;               // Sets the initial month
            YEAR = 2026;              // Sets the initial year
            DOW = 2;                  // Sets the initial day

    //}
    //else
    //    CCR|=1<<4;                  // Selects the external RTC clock source
*/

    // Checks whether the RTC is currently disabled
    if((CCR & 0x01) == 0)
    {
        CCR = 0x02;                  // Resets the RTC clock divider

        CIIR = 0;                    // Disables RTC counter increment interrupts

        PREINT = 456;                // Loads the integer prescaler value
        PREFRAC = 25024;             // Loads the fractional prescaler value

        SEC = 50;                    // Sets the initial seconds value
        MIN = 59;                    // Sets the initial minutes value
        HOUR = 23;                   // Sets the initial hours value

        DOM = 10;                    // Sets the initial date
        MONTH = 11;                  // Sets the initial month
        YEAR = 2026;                 // Sets the initial year
        DOW = 2;                     // Sets the initial day of the week

        CCR = (1 << 0);              // Enables the internal RTC clock
    }

}

// Function to set RTC time
void RTC_SetTime(u32 hour, u32 minute, u32 second)
{
    // Checks whether the given time values are within the valid range
    if(hour < 24 && minute < 60 && second < 60)
    {
        SEC = second;                // Updates the RTC seconds register
        MIN = minute;                // Updates the RTC minutes register
        HOUR = hour;                 // Updates the RTC hours register
    }
}

// Function to set RTC date
void RTC_SetDate(u32 date, u32 month, u32 year, u32 day)
{
    // Checks whether the given date and time values are valid
    if(date >= 1 && date <= 31 &&
       month >= 1 && month <= 12 &&
       year >= 2000 && year <= 2099 &&
       day <= 6)
    {
        DOM = date;                  // Updates the RTC date register
        MONTH = month;               // Updates the RTC month register
        YEAR = year;                 // Updates the RTC year register
        DOW = day;                   // Updates the RTC day-of-week register
    }
}

// Function to display time on LCD
void displaytime(void)
{
    Charlcd((HOUR / 10) + 48);       // Displays the tens digit of hours
    Charlcd((HOUR % 10) + 48);       // Displays the units digit of hours
    Charlcd(':');                    // Displays the colon separator

    Charlcd((MIN / 10) + 48);        // Displays the tens digit of minutes
    Charlcd((MIN % 10) + 48);        // Displays the units digit of minutes
    Charlcd(':');                    // Displays the colon separator

    Charlcd((SEC / 10) + 48);        // Displays the tens digit of seconds
    Charlcd((SEC % 10) + 48);        // Displays the units digit of seconds
}

// Function to display date on LCD
void displaydate(void)
{
    Charlcd((DOM / 10) + 48);        // Displays the tens digit of the date
    Charlcd((DOM % 10) + 48);        // Displays the units digit of the date
    Charlcd('-');                    // Displays the hyphen separator

    Charlcd((MONTH / 10) + 48);      // Displays the tens digit of the month
    Charlcd((MONTH % 10) + 48);      // Displays the units digit of the month
    Charlcd('-');                    // Displays the hyphen separator

    Charlcd((YEAR / 1000) + 48);     // Displays the thousands digit of the year
    Charlcd(((YEAR / 100) % 10) + 48); // Displays the hundreds digit of the year
    Charlcd(((YEAR / 10) % 10) + 48);  // Displays the tens digit of the year
    Charlcd((YEAR % 10) + 48);       // Displays the units digit of the year
}

// Function to display complete RTC time and date on LCD
void RTC_Display(void)
{
    Cmdlcd(GOTO_LINE1_POS0);         // Moves the LCD cursor to the first line

    displaytime();                  // Displays hours, minutes, and seconds

    Charlcd(' ');                   // Displays a space after the time

    if(DOW == 0)                    // Checks whether the day is Sunday
        Strlcd("SUN");              // Displays SUN on the LCD

    else if(DOW == 1)               // Checks whether the day is Monday
        Strlcd("MON");              // Displays MON on the LCD

    else if(DOW == 2)               // Checks whether the day is Tuesday
        Strlcd("TUE");              // Displays TUE on the LCD

    else if(DOW == 3)               // Checks whether the day is Wednesday
        Strlcd("WED");              // Displays WED on the LCD

    else if(DOW == 4)               // Checks whether the day is Thursday
        Strlcd("THU");              // Displays THU on the LCD

    else if(DOW == 5)               // Checks whether the day is Friday
        Strlcd("FRI");              // Displays FRI on the LCD

    else                            // Executes when the day value is 6
        Strlcd("SAT");              // Displays SAT on the LCD

    Strlcd("    ");                 // Displays four spaces to clear previously displayed characters

    Cmdlcd(GOTO_LINE2_POS0);        // Moves the LCD cursor to the second line

    displaydate();                  // Displays date, month, and year

    Strlcd("      ");               // Displays six spaces to clear previously displayed characters
}
