/* MAIN_PROG_0.c  */				  

#include <LPC21xx.h>
#include "DELAY.h"
#include "RTC_0.h"
#include "IR_0.h"
#include "ALL_INIT.h"
#include "HANDLE_INT.h"
#include "GET_PWD.h"
#include "PWD_VERIFY.h"

// Define main, which implements this module's corresponding operation.
int main(void)
{
	// Declare and initialize the variable used by this module.
	u32 pwd = 0;
	// Declare and initialize the variable used by this module.
	u8 authenticated = 0;
	
	// Call ALL_INIT to perform its defined operation.
	ALL_INIT();
	
	// Repeat the following statements while the loop condition remains true.
	while(1)
		{
			// Call HANDLE_INT to perform its defined operation.
			HANDLE_INT(authenticated);
			
			// Check whether authenticated is satisfied before entering this branch.
			if(authenticated)
				{
					//RTC_Display();
					RTC_Time_Display();
					
					//Process remote command
					IR_Process();
					
					//Immediately check pending interrupts
					HANDLE_INT(authenticated);
					
					// Call delay_ms to perform its defined operation.
					delay_ms(10);
					// Skip the remaining statements in this loop iteration and start the next iteration.
					continue;
				}
				
				// Call GET_PWD to perform its defined operation.
				GET_PWD(&pwd, authenticated);
				
				//Restart password entry if keypad was interrupted
				if(lastKey == 0)
					// Skip the remaining statements in this loop iteration and start the next iteration.
					continue;
				
				// Update authenticated with the value or result of the expression on this line.
				authenticated = PWD_VERIFY(pwd, authenticated);
				
				// Call HANDLE_INT to perform its defined operation.
				HANDLE_INT(authenticated);
	}
}


