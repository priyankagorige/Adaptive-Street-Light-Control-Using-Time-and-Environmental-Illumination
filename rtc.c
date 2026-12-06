/* rtc.c
 * Description : RTC initialization, time, date and day operations
 * Controller  : LPC2148
 * Module      : Real-Time Clock (RTC)
 */

#ifndef RTC_C                                      // Checks whether RTC_C is already defined
#define RTC_C                                      // Defines RTC_C to prevent multiple inclusions

#include <LPC21xx.H>                               // Includes LPC2148 hardware register definitions
#include "rtc_defines.h"                           // Includes RTC configuration and control macros
#include "types.h"                                 // Includes user-defined data types
#include "lcd.h"                                   // Includes LCD function declarations
#include "lcd_defines.h"                           // Includes LCD command and position macros

char week[][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"}; // Stores abbreviated names of weekdays

void RTC_Init(void)                                // Initializes the RTC peripheral
{
    CCR = RTC_RESET;                               // Disables and resets the RTC counter

#ifdef _LPC2148
    CCR = RTC_ENABLE | RTC_CLKSRC;                 // Enables RTC and selects the clock source
#else
    PREINT = PREINT_VAL;                           // Loads the integer part of the RTC prescaler
    PREFRAC = PREFRAC_VAL;                         // Loads the fractional part of the RTC prescaler
    CCR = RTC_ENABLE;                              // Enables the RTC counter
#endif
}

void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second) // Reads current RTC time values
{
    *hour = HOUR;                                  // Stores current hour value
    *minute = MIN;                                 // Stores current minute value
    *second = SEC;                                 // Stores current second value
}

void DisplayRTCTime(u32 hour, u32 minute, u32 second) // Displays RTC time on LCD
{
    CmdLCD(GOTO_LINE1_POS0);                       // Positions LCD cursor at the beginning of first line
    CharLCD((hour/10)+48);                         // Displays tens digit of hour
    CharLCD((hour%10)+48);                         // Displays units digit of hour
    CharLCD(':');                                  // Displays time separator
    CharLCD((minute/10)+48);                       // Displays tens digit of minute
    CharLCD((minute%10)+48);                       // Displays units digit of minute
    CharLCD(':');                                  // Displays time separator
    CharLCD((second/10)+48);                       // Displays tens digit of second
    CharLCD((second%10)+48);                       // Displays units digit of second
}

void GetRTCDateInfo(s32 *date, s32 *month, s32 *year) // Reads current RTC date values
{
    *date = DOM;                                   // Stores current day of month
    *month = MONTH;                                // Stores current month
    *year = YEAR;                                  // Stores current year
}

void DisplayRTCDate(u32 date, u32 month, u32 year) // Displays RTC date on LCD
{
    CmdLCD(GOTO_LINE2_POS0);                       // Positions LCD cursor at the beginning of second line
    CharLCD((date/10)+48);                         // Displays tens digit of date
    CharLCD((date%10)+48);                         // Displays units digit of date
    CharLCD('/');                                  // Displays date separator
    CharLCD((month/10)+48);                        // Displays tens digit of month
    CharLCD((month%10)+48);                         // Displays units digit of month
    CharLCD('/');                                  // Displays date separator
    U32LCD(year);                                  // Displays four-digit year
}

void SetRTCTimeInfo(u32 hour, u32 minute, u32 second) // Sets RTC time values
{
    HOUR = hour;                                   // Updates RTC hour register
    MIN = minute;                                  // Updates RTC minute register
    SEC = second;                                  // Updates RTC second register
}

void SetRTCDateInfo(u32 date, u32 month, u32 year) // Sets RTC date values
{
    DOM = date;                                    // Updates RTC day-of-month register
    MONTH = month;                                 // Updates RTC month register
    YEAR = year;                                   // Updates RTC year register
}

void GetRTCDay(s32 *day)                           // Reads current RTC day-of-week value
{
    *day = DOW;                                    // Stores day-of-week value
}

void DisplayRTCDay(u32 dow)                        // Displays weekday abbreviation on LCD
{
    CmdLCD(GOTO_LINE1_POS0+10);                    // Positions LCD cursor at weekday display location
    StrLCD(week[dow]);                             // Displays the corresponding weekday name
}

void SetRTCDay(u32 day)                            // Sets RTC day-of-week value
{
    DOW = day;                                     // Updates RTC day-of-week register
}

#endif                                             // Ends RTC_C header guard
