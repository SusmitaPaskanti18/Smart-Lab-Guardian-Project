//ALL_INIT.c

#include "KPM.h"
#include "LCD.h"
#include "DELAY.h"
#include "INT.h"
#include "RTC_0.h"
#include "IR_0.h"

// Define ALL_INIT, which implements this module's corresponding operation.
void ALL_INIT(void)
{
	//Initialize peripherals
	InitLCD();
	// Call InitKPM to perform its defined operation.
	InitKPM();
	// Call RTC_Init to perform its defined operation.
	RTC_Init();
	// Call Int_Init to perform its defined operation.
	Int_Init();
	// Call IR_Init to perform its defined operation.
	IR_Init();
	
	//Display current time and date
	RTC_Display();
	
	// Call delay_s to perform its defined operation.
	delay_s(1);
}

