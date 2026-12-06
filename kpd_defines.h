/* kpm_defines.h                                     // Specifies the header file name
 * Description : Keypad pin configuration macros       // Describes the purpose of this header file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : 4x4 Matrix Keypad                     // Specifies the interfaced keypad module
 */

#ifndef KPM_DEFINES_H                                // Checks whether KPM_DEFINES_H is not defined
#define KPM_DEFINES_H                                // Defines KPM_DEFINES_H to prevent multiple inclusion

// Keypad row pin definitions
#define ROW0 16                                      // Configures P1.16 as the first keypad row
#define ROW1 17                                      // Configures P1.17 as the second keypad row
#define ROW2 18                                      // Configures P1.18 as the third keypad row
#define ROW3 19                                      // Configures P1.19 as the fourth keypad row

// Keypad column pin definitions
#define COL0 20                                      // Configures P1.20 as the first keypad column
#define COL1 21                                      // Configures P1.21 as the second keypad column
#define COL2 22                                      // Configures P1.22 as the third keypad column
#define COL3 23                                      // Configures P1.23 as the fourth keypad column

#endif                                               // Ends the KPM_DEFINES_H header guard
