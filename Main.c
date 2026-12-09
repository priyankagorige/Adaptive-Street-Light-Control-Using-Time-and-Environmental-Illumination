
/*******************************************************************************
 * File Name    : Main.c
 * Description  : Main application for adaptive streetlight control using RTC
 *                scheduling and environmental illumination monitoring
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#include <LPC21xx.h>           // Includes LPC2148 microcontroller register definitions
#include "types.h"              // Includes user-defined data type definitions
#include "LCD.h"                // Includes LCD function declarations
#include "LCD_defines.h"        // Includes LCD command and pin definitions
#include "ADC.h"                // Includes ADC function declarations
#include "KPM.h"                // Includes keypad function declarations
#include "RTC.h"                // Includes RTC function declarations
#include "INT.h"                // Includes external interrupt function declarations
#include "LED.h"                // Includes LED and buzzer function declarations
#include "menu.h"               // Includes menu function declarations
#include "delay.h"              // Includes delay function declarations

#define LDR_THRESHOLD 500        // Defines the ADC threshold for detecting darkness

// Function to check whether the current time is within streetlight ON time
u8 IsNightTime(void)
{
    u32 Current_time;           // Stores the current time converted into minutes
    u32 ON_TIME;                // Stores the scheduled streetlight ON time in minutes
    u32 OFF_TIME;               // Stores the scheduled streetlight OFF time in minutes

    Current_time = (HOUR * 60) + MIN;      // Converts current hours and minutes into total minutes

    ON_TIME = (ON_HOUR * 60) + ON_MIN;     // Converts scheduled ON hours and minutes into total minutes
    OFF_TIME = (OFF_HOUR * 60) + OFF_MIN;  // Converts scheduled OFF hours and minutes into total minutes

    // Checks if the ON time is earlier than the OFF time
    if(ON_TIME < OFF_TIME)
    {
        // Checks whether the current time is within the scheduled ON period
        if(Current_time >= ON_TIME && Current_time < OFF_TIME)
        {
            return 1;                       // Returns 1 when the current time is within the schedule
        }
        else
        {
            return 0;                       // Returns 0 when the current time is outside the schedule
        }
    }

    // Checks if the ON schedule crosses midnight
    else if(ON_TIME > OFF_TIME)
    {
        // Checks whether the current time is after ON time or before OFF time
        if(Current_time >= ON_TIME || Current_time < OFF_TIME)
        {
            return 1;                       // Returns 1 when the current time is within the schedule
        }
        else
        {
            return 0;                       // Returns 0 when the current time is outside the schedule
        }
    }

    return 0;                               // Returns 0 when ON time and OFF time are equal
}

// Main function: execution of the streetlight project starts here
int main()
{
    u16 ADC_value;                          // Stores the digital value received from the ADC
    f32 voltage;                            // Stores the analog voltage converted from the ADC reading
    u8 night;                               // Stores the result returned by IsNightTime()
    u8 LDR_value = 0;                       // Stores the previous LDR condition to avoid repeated buzzer alerts

    // Initialize all project peripherals
    Initlcd();                              // Initializes the LCD
    Init_RTC();                             // Initializes the Real Time Clock
    Init_ADC();                             // Initializes the ADC
    InitKPM();                              // Initializes the keypad
    Init_LED();                             // Initializes the LEDs and buzzer
    Init_Interrupt();                       // Initializes the external interrupt

    // Displays the project title on LCD
    Cmdlcd(CLEAR_LCD);                      // Clears the LCD display
    Strlcd("ADAPTIVE STREET");              // Displays the first line of the project title

    Cmdlcd(GOTO_LINE2_POS0);                // Moves the cursor to the second line
    Strlcd("LIGHT CONTROL");                // Displays the second line of the project title

    delay_S(2);                             // Waits for 2 seconds

    // Runs continuously to monitor and control the streetlight
    while(1)
    {
        // Checks whether the external interrupt has activated the menu
        if(menu_flag == 1)
        {
            menu_flag = 0;                  // Clears the menu activation flag
            Menu();                         // Calls the menu function
            LDR_value = 0;                  // Resets the previously stored LDR condition
            continue;                       // Skips the remaining statements and starts the next loop iteration
        }

        Read_ADC(1, &ADC_value, &voltage);  // Reads ADC channel 1 and obtains the digital value and voltage

        // Checks whether the current time is within the scheduled streetlight ON period
        night = IsNightTime();

        // Checks whether the current time is within the scheduled ON period
        if(night)
        {
            // Checks whether the ADC value is above the darkness threshold
            if(ADC_value > LDR_THRESHOLD)
            {
                Streetlight_ON();           // Switches ON all streetlight LEDs

                // Checks whether the previous LDR condition was not DARK
                if(LDR_value != 1)
                {
                    LDR_value = 1;          // Stores the DARK condition

                    Buzzer_Beep();          // Generates a buzzer sound when the LDR condition changes

                    Cmdlcd(CLEAR_LCD);      // Clears the LCD display
                    Cmdlcd(GOTO_LINE1_POS0);// Moves the cursor to the first line
                    Strlcd("LDR :");        // Displays the LDR label
                    u32lcd(ADC_value);      // Displays the ADC digital value
                    Strlcd("  DARK  ");     // Displays the DARK condition

                    Cmdlcd(GOTO_LINE2_POS0);// Moves the cursor to the second line
                    Strlcd("LIGHT : ON");   // Displays the streetlight ON status

                    delay_S(3);             // Keeps the information displayed for 3 seconds
                    Cmdlcd(CLEAR_LCD);      // Clears the LCD display
                }
            }
            else
            {
                Streetlight_OFF();         // Switches OFF all streetlight LEDs

                // Checks whether the previous LDR condition was not BRIGHT
                if(LDR_value != 2)
                {
                    LDR_value = 2;         // Stores the BRIGHT condition

                    Buzzer_Beep();          // Generates a buzzer sound when the LDR condition changes

                    Cmdlcd(CLEAR_LCD);      // Clears the LCD display
                    Cmdlcd(GOTO_LINE1_POS0);// Moves the cursor to the first line
                    Strlcd("LDR :");        // Displays the LDR label
                    u32lcd(ADC_value);      // Displays the ADC digital value
                    Strlcd(" BRIGHT ");     // Displays the BRIGHT condition

                    Cmdlcd(GOTO_LINE2_POS0);// Moves the cursor to the second line
                    Strlcd("LIGHT : OFF");  // Displays the streetlight OFF status

                    delay_S(3);             // Keeps the information displayed for 3 seconds
                    Cmdlcd(CLEAR_LCD);      // Clears the LCD display
                }
            }

            RTC_Display();                  // Displays the current time, day, and date on the LCD
        }
        else
        {
            Streetlight_OFF();             // Switches OFF streetlight LEDs outside the scheduled ON period

            LDR_value = 0;                  // Resets the previously stored LDR condition

            RTC_Display();                  // Displays the current time, day, and date on the LCD
        }

        delay_S(1);                         // Waits 1 second before the next loop iteration
    }
}
