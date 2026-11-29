//INT_Init.c

#include <LPC21xx.h>
#include "INT.h"
#include "INT_DEFINES.h"

// Define Int_Init, which implements this module's corresponding operation.
void Int_Init(void)
{
    // Configure P0.1 as EINT0
    PINSEL0 &= ~(3U << 2);
    // Configure the PINSEL0 register by applying the bit mask or value shown.
    PINSEL0 |= EINT0_PIN_FUNC;

    // Configure P0.3 as EINT1
    PINSEL0 &= ~(3U << 6);
    // Configure the PINSEL0 register by applying the bit mask or value shown.
    PINSEL0 |= EINT1_PIN_FUNC;

    // Configure both interrupt pins as inputs
    IODIR0 &= ~((1U << 1) | (1U << 3));

    // Configure LED pins as outputs
    IODIR1 |= DEVICE_LED_MASK;

    // Initially turn ON both active LOW LEDs
    IOCLR1 = DEVICE_LED_MASK;

    // Configure VIC interrupt slots
    VICVectCntl0 = (1U << 5) | EINT_VIC_CHNO_0;
    // Configure the VICVectCntl1 register by applying the bit mask or value shown.
    VICVectCntl1 = (1U << 5) | EINT_VIC_CHNO_1;

    // Configure the VICVectAddr0 register by applying the bit mask or value shown.
    VICVectAddr0 = (unsigned)eint0_isr0;
    // Configure the VICVectAddr1 register by applying the bit mask or value shown.
    VICVectAddr1 = (unsigned)eint0_isr1;

    // Enable both interrupts
    VICIntEnable = (1U << EINT_VIC_CHNO_0) |
                   (1U << EINT_VIC_CHNO_1);

    // Clear pending external interrupt flags
    EXTINT = 0x03;

    // Edge-sensitive interrupts
    EXTMODE = 0x03;

    // Falling-edge triggering
    EXTPOLAR = 0x00;
		
		// Call __enable_irq to perform its defined operation.
		__enable_irq();
}

