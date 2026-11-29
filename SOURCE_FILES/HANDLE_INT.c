//HANDLE_INT.c

#include "TYPES.h"
#include "INTERRUPTS.h"
#include "DELAY.h"
#include "INT.h"

// Define HANDLE_INT, which implements this module's corresponding operation.
void HANDLE_INT(u8 authenticated)
{
	//Handle pending interrupts
	Handle_Interrupts(authenticated);
	
	// Check whether emergencyFlag is satisfied before entering this branch.
	if(emergencyFlag)
		{
			// Call Emergency_Mode to perform its defined operation.
			Emergency_Mode();
		}
}

