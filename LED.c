
/*******************************************************************************
 * File Name    : LED.c
 * Description  : LED and buzzer interfacing functions for streetlight control
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#include <LPC214x.h>          // Includes LPC2148 microcontroller register definitions
#include "LED.h"               // Includes LED and buzzer function declarations
#include "delay.h"             // Includes delay function declarations

#define LED 27                 // Defines the starting pin number of the LEDs

#define BUZZER 25              // Defines the buzzer pin number

// Function to initialize LEDs and buzzer
void Init_LED(void)
{
    IODIR1 |= (0x0F << LED);   // Configures P1.27 to P1.30 as output pins for LEDs
    IODIR0 |= (1 << BUZZER);   // Configures P0.25 as an output pin for the buzzer

    IOCLR1 = (0x0F << LED);    // Initially drives all four LED pins LOW
    IOCLR0 = (1 << BUZZER);    // Initially drives the buzzer pin LOW
}

// Function to turn ON the streetlight
void Streetlight_ON(void)
{
    IOSET1 = (0x0F << LED);    // Drives P1.27 to P1.30 HIGH to turn ON all four LEDs
}

// Function to turn OFF the streetlight
void Streetlight_OFF(void)
{
    IOCLR1 = (0x0F << LED);    // Drives P1.27 to P1.30 LOW to turn OFF all four LEDs
}

// Function to generate a buzzer beep
void Buzzer_Beep(void)
{
    IOSET0 = (1 << BUZZER);    // Drives P0.25 HIGH to turn ON the buzzer
    delay_MS(100);             // Keeps the buzzer ON for 100 milliseconds
    IOCLR0 = (1 << BUZZER);   // Drives P0.25 LOW to turn OFF the buzzer
}
