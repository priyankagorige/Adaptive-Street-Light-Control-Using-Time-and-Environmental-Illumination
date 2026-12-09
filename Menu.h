
/*******************************************************************************
 * File Name    : MENU.h
 * Description  : Global streetlight schedule variables and menu function declaration
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef MENU_H                    // Prevents multiple inclusion of this header file
#define MENU_H                    // Defines the MENU header guard

#include "types.h"                 // Includes user-defined data type definitions

extern u32 ON_HOUR;                // Declares the global streetlight ON hour variable
extern u32 ON_MIN;                 // Declares the global streetlight ON minute variable
extern u32 OFF_HOUR;               // Declares the global streetlight OFF hour variable
extern u32 OFF_MIN;                // Declares the global streetlight OFF minute variable

void Menu(void);                   // Declares the function to display and handle the main menu

#endif                            // Ends the MENU header guard
