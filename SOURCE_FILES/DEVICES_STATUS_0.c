//DEVICES_STATUS_0.c

#include <LPC21xx.h>
#include "LCD_DEFINES.h"
#include "LCD.h"
#include "INT_DEFINES.h"
#include "DEFINES.h"

// Define Devices_Status, which implements this module's corresponding operation.
void Devices_Status(void)
{
    // Call CmdLCD to perform its defined operation.
    CmdLCD(GOTO_LINE2_POS0);

    // LED1 status - Active LOW
    StrLCD("D1:");

    // Check whether READBIT(IOPIN1, LED1_PIN) == 0 is satisfied before entering this branch.
    if(READBIT(IOPIN1, LED1_PIN) == 0)
        // Call StrLCD to perform its defined operation.
        StrLCD("OFF");
    // Execute the alternative branch when the preceding condition is not satisfied.
    else
        // Call StrLCD to perform its defined operation.
        StrLCD("ON");

    // Call StrLCD to perform its defined operation.
    StrLCD(" ");

    // LED2 status - Active LOW
    StrLCD("D2:");

    // Check whether READBIT(IOPIN1, LED2_PIN) == 0 is satisfied before entering this branch.
    if(READBIT(IOPIN1, LED2_PIN) == 0)
        // Call StrLCD to perform its defined operation.
        StrLCD("OFF");
    // Execute the alternative branch when the preceding condition is not satisfied.
    else
        // Call StrLCD to perform its defined operation.
        StrLCD("ON");
}

