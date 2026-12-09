
/*******************************************************************************
 * File Name    : delay.c
 * Description  : Provides software-based time delay functions
 * Controller   : LPC2148
 * Language     : Embedded C
 ******************************************************************************/

#include "types.h"                 // Includes user-defined data type definitions

// Function to generate delay in microseconds
void delay_US(u32 dlyUS)
{
    for(dlyUS*=12;dlyUS>0;dlyUS--); // Generates the required delay in microseconds using a decrement loop
}

// Function to generate delay in milliseconds
void delay_MS(u32 dlyMS)
{
    for(dlyMS*=12000;dlyMS>0;dlyMS--); // Generates the required delay in milliseconds using a decrement loop
}

// Function to generate delay in seconds
void delay_S(u32 dlyS)
{
    for(dlyS*=12000000;dlyS>0;dlyS--); // Generates the required delay in seconds using a decrement loop
}
