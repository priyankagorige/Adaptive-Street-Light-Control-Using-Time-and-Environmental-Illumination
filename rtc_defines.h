
/* rtc_defines.h                                      // Header file name
 * Description : RTC configuration macros             // Purpose of this header file
 * Controller  : LPC2148                              // Target microcontroller
 * Module      : Real-Time Clock (RTC)                // Peripheral module name
 */

#ifndef RTC_DEFINES_H                               // Checks whether RTC_DEFINES_H is not defined
#define RTC_DEFINES_H                               // Defines RTC_DEFINES_H to prevent multiple inclusion

// System clock and peripheral clock configuration
#define FOSC          12000000                       // Defines the external crystal frequency as 12 MHz
#define CCLK          (5 * FOSC)                     // Defines the CPU clock frequency as 60 MHz
#define PCLK          (CCLK / 4)                    // Defines the peripheral clock frequency as 15 MHz

// RTC prescaler configuration
#define PREINT_VAL    ((PCLK / 32768) - 1)           // Calculates the integer part of the RTC prescaler
#define PREFRAC_VAL   (PCLK - ((PREINT_VAL + 1) * 32768)) // Calculates the fractional part of the RTC prescaler

// RTC Control Register (CCR) bit definitions
#define RTC_ENABLE    (1 << 0)                       // Bit 0: Enables the RTC
#define RTC_RESET     (1 << 1)                       // Bit 1: Resets the RTC
#define RTC_CLKSRC    (1 << 4)                       // Bit 4: Selects the RTC clock source

//#define _LPC2148                                    // Optional macro for LPC2148-specific RTC configuration

#endif                                              // Ends the RTC_DEFINES_H header guard
