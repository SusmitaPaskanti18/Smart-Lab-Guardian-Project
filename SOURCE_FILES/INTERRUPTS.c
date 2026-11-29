//INTERRUPTS.c

#include <LPC21xx.h>
#include "TYPES.h"
#include "LCD_DEFINES.h"
#include "LCD.h"
#include "INT_DEFINES.h"
#include "INT.h"
#include "RTC_0.h"
#include "DEVICES_STATUS.h"

// Define Emergency_Mode, which implements this module's corresponding operation.
void Emergency_Mode(void)
{
	// Turn OFF both active LOW LEDs
	IOSET1 = DEVICE_LED_MASK;

	// Configure the IOSET1 register by applying the bit mask or value shown.
	IOSET1  = IOSET1 | (1U << BUZZER);

	// Call CmdLCD to perform its defined operation.
	CmdLCD(CLEAR_LCD);
	// Call CmdLCD to perform its defined operation.
	CmdLCD(GOTO_LINE1_POS0);
	// Call StrLCD to perform its defined operation.
	StrLCD("!!EMERGENCY!!");
	
	// Remain in emergency mode
	while(1)
	 {
		 // Configure the IOSET1 register by applying the bit mask or value shown.
		 IOSET1 = DEVICE_LED_MASK;
	 }
}

//Process interrupt requests
void Handle_Interrupts(u8 authenticated)
{
	// Check whether emergencyFlag is satisfied before entering this branch.
	if(emergencyFlag)
	{
	     // Call Emergency_Mode to perform its defined operation.
	     Emergency_Mode();
	}

	// Check whether rtcChangeFlag is satisfied before entering this branch.
	if(rtcChangeFlag)
	{
		// Configure the VICIntEnClr register by applying the bit mask or value shown.
		VICIntEnClr = (1U << EINT_VIC_CHNO_1);
		
		// Configure the EXTINT register by applying the bit mask or value shown.
		EXTINT = (1U << 1);
		
		//Clear RTC request flag
		rtcChangeFlag = 0;
		
		//Enter RTC setting mode
		if(RTC_time_change())
			{
				//Return to device status if authenticated
				if(authenticated)
					{
						// Call Devices_Status to perform its defined operation.
						Devices_Status();
					}
			}
			
			//Check emergency interrupt
			if(emergencyFlag)
				{
					// Call Emergency_Mode to perform its defined operation.
					Emergency_Mode();
				}
				
				// Configure the EXTINT register by applying the bit mask or value shown.
				EXTINT = (1U << 1);
				
				// Update rtcChangeFlag with the value or result of the expression on this line.
				rtcChangeFlag = 0;
				
				// Configure the VICIntEnable register by applying the bit mask or value shown.
				VICIntEnable = (1U << EINT_VIC_CHNO_1);
				
				// Check whether emergencyFlag is satisfied before entering this branch.
				if(emergencyFlag)
					{
						// Configure the VICIntEnClr register by applying the bit mask or value shown.
						VICIntEnClr = (1U << EINT_VIC_CHNO_1);
						
						// Call Emergency_Mode to perform its defined operation.
						Emergency_Mode();
					}
	}
}

