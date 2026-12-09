
/*******************************************************************************
 * File Name    : LED.h
 * Description  : Function declarations for LED and buzzer control
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef LED_H                    // Prevents multiple inclusion of this header file
#define LED_H                    // Defines the LED header guard

void Init_LED(void);              // Declares the function to initialize LEDs and buzzer
void Streetlight_ON(void);        // Declares the function to turn ON the streetlight
void Streetlight_OFF(void);       // Declares the function to turn OFF the streetlight
void Buzzer_Beep(void);            // Declares the function to generate a buzzer beep

#endif                           // Ends the LED header guard
