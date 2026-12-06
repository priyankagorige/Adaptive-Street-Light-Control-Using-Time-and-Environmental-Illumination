
/*
 * File Name    : main.c
 * Description  : Controls the overall working of the Adaptive Street Light
 *                Control System using RTC scheduling and LDR-based
 *                environmental illumination detection.
 * Controller   : LPC2148
 * Module       : Main Control Module
 */

#ifndef MAIN_C
#define MAIN_C

#include <LPC21xx.h>       // Includes LPC21xx microcontroller register definitions
#include "types.h"         // Includes user-defined data type definitions
#include "adc.h"           // Includes ADC function declarations
#include "lcd.h"           // Includes LCD function declarations
#include "kpd.h"           // Includes keypad function declarations
#include "rtc.h"           // Includes RTC function declarations
#include "switching.h"     // Includes RTC and device editing functions
#include "lcd_defines.h"   // Includes LCD command definitions
#include "delay.h"         // Includes delay function declarations
#include "interrupt.h"     // Includes external interrupt declarations
#include "ldr.h"           // Includes LDR sensor function declarations
#include "menu.h"          // Includes menu and display function declarations

/* Streetlight and sensor configuration macros */
#define LED 0              // Defines the LED control bit position
#define LUX_THRESHOLD 200  // Defines the minimum light intensity threshold

/* LCD display macros */
#define LCD_STARTUP_DELAY 200
#define LCD_UPDATE_DELAY 1000

/* RTC variables */
s32 hour,min,sec;          // Stores the current RTC time
s32 date,month,year,day;   // Stores the current RTC date and day

/* Streetlight scheduling variables */
u32 on_hr,on_min,off_hr,off_min; // Stores the configured streetlight ON and OFF timings
u32 cur_time;              // Declares a variable for storing the current time
s32 ontime;                // Stores the configured streetlight ON time
s32 offtime;               // Stores the configured streetlight OFF time

/* User interface variable */
u8 choice;                 // Stores the user's menu selection

/* ADC and LDR calculation variables */
u16 tadc;                  // Stores the digital value received from the ADC
f32 tvolt,tresis,tlux;     // Stores the LDR voltage, resistance, and calculated light intensity

// Main function: Controls the overall working of the adaptive streetlight system
int main(void)
{
    IODIR0 |= (1<<LED);    // Configures the LED control pin as an output

    IOSET0 = (1<<LED);     // Initially switches OFF the active-low LED
   // IODIR0 |= (1<<LED);  active high
   //IOCLR0 = (1<<LED);  // LED OFF

    InitLCD();             // Initializes the LCD
    StrLCD("LCD DISPLAY:"); // Displays the startup message
    delay_ms(200);         // Waits for 200 milliseconds
    CmdLCD(CLEAR_LCD);     // Clears the LCD

    Initkpd();             // Initializes the keypad

    RTC_Init();            // Initializes the internal RTC

    // Set initial RTC values only for initial testing.
    // After setting the time once, comment these lines.

    //SetRTCTimeInfo(16,22,50);   // Sets the initial RTC time
    //SetRTCDateInfo(2,12,2026); // Sets the initial RTC date
    //SetRTCDay(1);               // Sets the initial day of the week

    eint0_enable();        // Enables the external interrupt EINT0

    CmdLCD(CLEAR_LCD);     // Clears the LCD before entering the main loop

    while(1)               // Continuously executes the streetlight control system
    {
        // Checks whether the external interrupt has occurred
        if(request==1)
        {
            request=0;     // Clears the interrupt request flag
            Main_Menu();   // Opens the main menu for RTC and device configuration
            CmdLCD(CLEAR_LCD); // Clears the LCD after returning from the menu
        }

        // Reads and displays the current RTC time and date
        Display_Time();    // Reads and displays the current RTC time and date
        delay_ms(1000);    // Waits for one second

        // Reads the LDR sensor and obtains the ambient light intensity
        READ_LDR(&tlux);   // Reads the LDR sensor and calculates light intensity

        // Checks the configured operating time and ambient light intensity
        if(((hour>=on_hr && min>=on_min)||(hour>=off_hr && min<off_min)) &&
           (tlux<LUX_THRESHOLD))
        {
            IOCLR0 = (1<<LED); // Switches ON the active-low streetlight LED
        }
        else
        {
            IOSET0 = (1<<LED); // Switches OFF the active-low streetlight LED
        }

        // Displays the measured LDR value and streetlight status
        CmdLCD(CLEAR_LCD);  // Clears the LCD before displaying sensor information

        CmdLCD(GOTO_LINE1_POS0); // Moves the cursor to the first LCD line
        StrLCD("LDR:");          // Displays the LDR label
        U32LCD((u32)tlux);       // Displays the calculated light intensity

        CmdLCD(GOTO_LINE2_POS0); // Moves the cursor to the second LCD line
        StrLCD("LED:");          // Displays the streetlight status label

        // Checks the operating time and light intensity to display the LED status
        if(((hour>=on_hr && min>=on_min)||(hour>=off_hr && min<off_min)) &&
           (tlux<LUX_THRESHOLD))
        {
            StrLCD("ON");        // Displays that the streetlight is ON
        }
        else
        {
            StrLCD("OFF");       // Displays that the streetlight is OFF
        }

        delay_ms(1000);          // Waits for one second before the next iteration
    }
}

#endif

