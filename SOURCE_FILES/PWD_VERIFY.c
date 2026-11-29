//PWD_VERIFY.C

#include "TYPES.h"
#include "INTERRUPTS.h"
#include "LCD_DEFINES.h"
#include "LCD.h"
#include "DELAY.h"
#include "INT_DEFINES.h"
#include "INT.h"
#include "DEVICES_STATUS.h"
#include "LAB_TIME.h"
#include "GET_PWD.h"
#include "HANDLE_INT.h"

// Define PWD_VERIFY, which implements this module's corresponding operation.
u8 PWD_VERIFY(u32 pwd, u8 authenticated)
{
	// Call HANDLE_INT to perform its defined operation.
	HANDLE_INT(authenticated);
	
	//Password verification
	if(pwd == 1234)
		{
			//Checking Lab Operating Timings
			if(Is_Lab_Time())
			{
				// Update authenticated with the value or result of the expression on this line.
				authenticated = 1;
				// Update attempts with the value or result of the expression on this line.
				attempts = 0;
				
				// Call CmdLCD to perform its defined operation.
				CmdLCD(CLEAR_LCD);
				// Call CmdLCD to perform its defined operation.
				CmdLCD(GOTO_LINE1_POS0);
				// Call StrLCD to perform its defined operation.
				StrLCD("-ACCESS GRANTED-");
				
				// Call CmdLCD to perform its defined operation.
				CmdLCD(GOTO_LINE2_POS0);
				// Call StrLCD to perform its defined operation.
				StrLCD("*---WELCOME---*");
				
				// Call delay_s to perform its defined operation.
				delay_s(2);
				
				// Call CmdLCD to perform its defined operation.
				CmdLCD(CLEAR_LCD);
				
				// Update authenticated with the value or result of the expression on this line.
				authenticated = 1;
				// Update attempts with the value or result of the expression on this line.
				attempts = 0;
				
				//Display current device status
				Devices_Status();
			}
			// Execute the alternative branch when the preceding condition is not satisfied.
			else
				{
					// Call CmdLCD to perform its defined operation.
					CmdLCD(CLEAR_LCD);
					// Call CmdLCD to perform its defined operation.
					CmdLCD(GOTO_LINE1_POS0);
					// Call StrLCD to perform its defined operation.
					StrLCD("Outside Lab");
					// Call CmdLCD to perform its defined operation.
					CmdLCD(GOTO_LINE2_POS0);
					// Call StrLCD to perform its defined operation.
					StrLCD("Timings!");
					
					// Call delay_s to perform its defined operation.
					delay_s(2);
					// Update authenticated with the value or result of the expression on this line.
					authenticated=0;
					
					// Call HANDLE_INT to perform its defined operation.
					HANDLE_INT(authenticated);
				}
		}
		// Execute the alternative branch when the preceding condition is not satisfied.
		else
			{
				// Update attempts with the value or result of the expression on this line.
				attempts++;
				
				// Call CmdLCD to perform its defined operation.
				CmdLCD(CLEAR_LCD);
				// Call CmdLCD to perform its defined operation.
				CmdLCD(GOTO_LINE1_POS0);
				// Call StrLCD to perform its defined operation.
				StrLCD("ACCESS DENIED!!");
				
				// Call delay_s to perform its defined operation.
				delay_s(2);
				
				//Maximum three attempts
				if(attempts == 3)
					{
						// Call CmdLCD to perform its defined operation.
						CmdLCD(CLEAR_LCD);
						// Call CmdLCD to perform its defined operation.
						CmdLCD(GOTO_LINE1_POS0);
						// Call StrLCD to perform its defined operation.
						StrLCD("TRY AFTER");
						
						// Call CmdLCD to perform its defined operation.
						CmdLCD(GOTO_LINE2_POS0);
						// Call StrLCD to perform its defined operation.
						StrLCD("SOME TIME");
						
						//Five-second lockout
						for(I=0; I<50; I++)
						{
							// Call delay_ms to perform its defined operation.
							delay_ms(100);
							
							// Call Handle_Interrupts to perform its defined operation.
							Handle_Interrupts(authenticated);
							
							// Check whether emergencyFlag is satisfied before entering this branch.
							if(emergencyFlag)
								{
									// Call Emergency_Mode to perform its defined operation.
									Emergency_Mode();
								}
						}
						
						//Reset attempts after lockout
						attempts = 0;
					}
			}
			// Return authenticated to the calling function.
			return authenticated;
}

