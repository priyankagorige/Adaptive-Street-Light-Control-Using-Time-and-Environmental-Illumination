
/*******************************************************************************
 * File Name    : RTCedit.h
 * Description  : Header file for RTC time, date, and street-light schedule editing.
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef RTCEDIT_H
#define RTCEDIT_H

#include "types.h"                   // Includes user-defined data type definitions

// External variables for street-light ON and OFF schedule configuration
extern u32 ON_HOUR;                  // Declares the street-light ON hour variable
extern u32 ON_MIN;                   // Declares the street-light ON minute variable
extern u32 OFF_HOUR;                 // Declares the street-light OFF hour variable
extern u32 OFF_MIN;                  // Declares the street-light OFF minute variable

// Function prototypes for editing RTC time
void Edit_Hour(void);                // Declares the function to edit RTC hours
void Edit_Minute(void);              // Declares the function to edit RTC minutes
void Edit_Second(void);              // Declares the function to edit RTC seconds

// Function prototypes for editing RTC date and calendar details
void Edit_Date(void);                // Declares the function to edit the calendar date
void Edit_Month(void);               // Declares the function to edit the calendar month
void Edit_Year(void);                // Declares the function to edit the calendar year
void Edit_Day(void);                 // Declares the function to edit the day of the week

// Function prototypes for configuring street-light ON and OFF timings
void Edit_ON_Hour(void);             // Declares the function to configure the street-light ON hour
void Edit_ON_Min(void);              // Declares the function to configure the street-light ON minutes
void Edit_OFF_Hour(void);            // Declares the function to configure the street-light OFF hour
void Edit_OFF_Min(void);             // Declares the function to configure the street-light OFF minutes

#endif                               // Ends the RTCEDIT_H include guard
