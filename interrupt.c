
/* interrupt.c                                        // Specifies the source file name
 * Description : External Interrupt 0 (EINT0) driver   // Describes the purpose of this file
 * Controller  : LPC2148                              // Specifies the target microcontroller
 * Module      : External Interrupt Handling           // Specifies the interrupt module
 */

#include <LPC21xx.h>                                  // Includes LPC2148 register definitions
#include "types.h"                                    // Includes user-defined data types such as u32

#define EINT0_PIN_0_1 0                               // Defines the pin selection reference for the current P0.1 configuration
#define EINT0_PIN_FUNC 0x0000000C                     // Defines the PINSEL0 bit pattern used to select the current pin function

#define EINT0_CHNO 14                                 // Defines VIC interrupt channel number 14 for EINT0

volatile u32 request = 0;                             // Global flag set by the ISR when an external interrupt occurs

void eint0_isr(void) __irq                             // Declares the EINT0 Interrupt Service Routine
{                                                     // Begins the interrupt service routine
    request = 1;                                      // Sets the request flag to indicate that an interrupt occurred

    EXTINT = (1 << 0);                                // Clears the EINT0 interrupt flag by writing 1 to bit 0

    VICVectAddr = 0;                                  // Notifies the VIC that interrupt servicing is complete
}                                                     // Ends the interrupt service routine

void eint0_enable(void)                               // Configures and enables External Interrupt 0
{                                                     // Begins EINT0 configuration function
    PINSEL0 &= ~(3 << 2);                             // Clears PINSEL0 bits 2 and 3 for the P0.1 pin function selection
    PINSEL0 |= (3 << 2);                              // Selects the EINT0 function using the current P0.1 configuration

    VICIntSelect &= ~(1 << EINT0_CHNO);               // Configures EINT0 as an IRQ interrupt instead of an FIQ interrupt

    VICVectAddr0 = (u32)eint0_isr;                    // Assigns the EINT0 ISR address to VIC vector slot 0

    VICVectCntl0 = (1 << 5) | EINT0_CHNO;             // Enables vector slot 0 and assigns EINT0 interrupt channel 14

    EXTMODE |= (1 << 0);                              // Configures EINT0 for edge-triggered interrupt operation

    EXTPOLAR &= ~(1 << 0);                            // Configures EINT0 to trigger on a falling edge

    EXTINT = (1 << 0);                                // Clears any previously pending EINT0 interrupt

    VICIntEnable |= (1 << EINT0_CHNO);                // Enables EINT0 interrupt in the VIC
}                                                     // Ends EINT0 configuration function
