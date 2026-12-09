
/*******************************************************************************
 * File Name    : RTC.h
 * Description  : Header file for Real-Time Clock (RTC) operations.
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef RTC_H
#define RTC_H

#include "types.h"                 // Includes user-defined data type definitions

// Function prototypes for RTC initialization and display operations
void Init_RTC(void);               // Initializes the Real-Time Clock peripheral
void RTC_Display(void);            // Displays the current RTC time and date on the LCD
void displaytime(void);            // Displays the current RTC time
void displaydate(void);            // Displays the current RTC date

// Function prototypes for updating RTC time and date
void RTC_SetTime(u32 hour, u32 minute, u32 second); // Sets the RTC hour, minute, and second
void RTC_SetDate(u32 date, u32 month, u32 year, u32 day); // Sets the RTC date, month, year, and day

#endif                             // Ends the RTC_H include guard
