/* menu.h
 * Description : Contains function declarations for RTC display, main menu and LDR status
 * Controller  : LPC2148
 * Module      : Menu Header File
 */

#ifndef MENU_H                                      // Checks whether MENU_H is already defined
#define MENU_H                                      // Defines MENU_H to prevent multiple inclusions

#include "types.h"                 // Includes user-defined data type definitions

void Display_Time(void);           // Declares the function that displays RTC time, date, and day
void Main_Menu(void);              // Declares the function that displays and handles the main menu
void Display_LDR_Status(void);     // Declares the function that displays LDR readings and streetlight status

#endif                                             // Ends the MENU_H header guard
