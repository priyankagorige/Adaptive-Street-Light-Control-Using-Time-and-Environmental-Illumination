
/*******************************************************************************
 * File Name    : delay.h
 * Description  : Function declarations for software-based time delays
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#ifndef DELAY_H                   // Checks whether DELAY_H is not already defined
#define DELAY_H                   // Defines DELAY_H to prevent multiple inclusions

#include "types.h"                 // Includes user-defined data type definitions

void delay_US(u32 dlyUS);          // Declares the function to generate delay in microseconds

void delay_MS(u32 dlyMS);          // Declares the function to generate delay in milliseconds

void delay_S(u32 dlyS);            // Declares the function to generate delay in seconds

#endif                             // Ends the DELAY_H header guard
