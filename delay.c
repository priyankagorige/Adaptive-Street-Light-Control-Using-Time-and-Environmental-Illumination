/* delay.c                                            
 * Description : Software delay function definitions  
 * Controller  : LPC2148                              
 * Module      : Delay                                 
 */

#include "types.h"                                    // Includes user-defined data types such as u32
#include "delay.h"                                    // Includes delay function declarations

void delay_us(u32 dlyus)                              // Generates a delay in microseconds
{                                                     // Begins microsecond delay function
    for(dlyus *= 12; dlyus > 0; dlyus--)               // Executes approximately 12 loop iterations per microsecond
    {                                                 // Begins delay loop
        // Empty loop used to consume processor cycles // Keeps the CPU busy to generate the delay
    }                                                 // Ends delay loop
}                                                     // Ends microsecond delay function

void delay_ms(u32 dlyms)                              // Generates a delay in milliseconds
{                                                     // Begins millisecond delay function
    for(dlyms *= 12000; dlyms > 0; dlyms--)            // Executes approximately 12000 loop iterations per millisecond
    {                                                 // Begins delay loop
        // Empty loop used to consume processor cycles // Keeps the CPU busy to generate the delay
    }                                                 // Ends delay loop
}                                                     // Ends millisecond delay function

void delay_s(u32 dlys)                                // Generates a delay in seconds
{                                                     // Begins second delay function
    for(dlys *= 12000000; dlys > 0; dlys--)            // Executes approximately 12000000 loop iterations per second
    {                                                 // Begins delay loop
        // Empty loop used to consume processor cycles // Keeps the CPU busy to generate the delay
    }                                                 // Ends delay loop
}                                                     // Ends second delay function
