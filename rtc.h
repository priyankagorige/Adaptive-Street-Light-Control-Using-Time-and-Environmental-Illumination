
/* rtc.h                                             // Specifies the header file name
 * Description : RTC function declarations            // Describes the purpose of this header file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : Real-Time Clock (RTC)                // Specifies the peripheral module
 */                                                   // Ends the file description

#ifndef RTC_H                                        // Checks whether RTC_H is not defined
#define RTC_H                                        // Defines RTC_H to prevent multiple inclusion

#include "types.h"                                   // Includes user-defined data types such as u32 and s32

void RTC_Init(void);                                 // Declares the function to initialize the RTC

void GetRTCTimeInfo(s32 *, s32 *, s32 *);             // Declares the function to read hour, minute, and second
void DisplayRTCTime(u32, u32, u32);                   // Declares the function to display time on the LCD

void GetRTCDateInfo(s32 *, s32 *, s32 *);             // Declares the function to read date, month, and year
void DisplayRTCDate(u32, u32, u32);                   // Declares the function to display date on the LCD

void SetRTCTimeInfo(u32, u32, u32);                   // Declares the function to set hour, minute, and second
void SetRTCDateInfo(u32, u32, u32);                   // Declares the function to set date, month, and year

void GetRTCDay(s32 *);                               // Declares the function to read the day of the week
void DisplayRTCDay(u32);                             // Declares the function to display the day of the week
void SetRTCDay(u32);                                 // Declares the function to set the day of the week

void DisplayCurrentTime(u32 h, u32 m, u32 s);         // Declares the function to display hour, minute, and second

#endif                                              // Ends the RTC_H header guard
