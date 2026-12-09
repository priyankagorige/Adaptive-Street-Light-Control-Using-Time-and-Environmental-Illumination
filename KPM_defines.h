
/*******************************************************************************
 * File Name    : KPM_defines.h
 * Description  : Pin definitions for 4x4 Matrix Keypad interfacing
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef KPM_DEFINES_H          // Prevents multiple inclusion of this header file
#define KPM_DEFINES_H          // Defines the KPM header guard

// Keypad row pin definitions (P1.16 to P1.19)
#define ROW0 16                // Defines the first keypad row pin
#define ROW1 17                // Defines the second keypad row pin
#define ROW2 18                // Defines the third keypad row pin
#define ROW3 19                // Defines the fourth keypad row pin

// Keypad column pin definitions (P1.20 to P1.23)
#define COL0 20                // Defines the first keypad column pin
#define COL1 21                // Defines the second keypad column pin
#define COL2 22                // Defines the third keypad column pin
#define COL3 23                // Defines the fourth keypad column pin

#endif                        // Ends the KPM header guard
