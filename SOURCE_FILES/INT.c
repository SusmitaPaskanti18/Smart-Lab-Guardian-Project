//INT.c

#include <LPC21xx.h>
#include "TYPES.h"
#include "INT.h"
#include "INT_DEFINES.h"

// Interrupt request flags
volatile u8 emergencyFlag = 0;
// Declare and initialize the variable used by this module.
volatile u8 rtcChangeFlag = 0;

// Emergency interrupt - EINT0
void eint0_isr0(void) __irq
{
    // Immediately turn ON both active LOW LEDs
    IOSET1 = DEVICE_LED_MASK;

    // Update emergencyFlag with the value or result of the expression on this line.
    emergencyFlag = 1;
	
   	// Disable both external interrupts during emergency
    VICIntEnClr = (1U << EINT_VIC_CHNO_0) |
                  (1U << EINT_VIC_CHNO_1);
 
    // Clear external interrupt flag
    EXTINT = (1U << 0);

    // Acknowledge VIC
    VICVectAddr = 0;
}

// RTC setting interrupt - EINT1
void eint0_isr1(void) __irq
{
    // Request RTC modification in main program
    rtcChangeFlag = 1;

    // Clear external interrupt flag
    EXTINT = (1U << 1);

    // Acknowledge VIC
    VICVectAddr = 0;
}

