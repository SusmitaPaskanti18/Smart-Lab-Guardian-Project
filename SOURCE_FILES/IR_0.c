//IR_0.c

#include <LPC214x.h>
#include "TYPES.h"
#include "INT.h"
#include "DELAY.h"
#include "INT_DEFINES.h"
#include "IR_0.h"
#include "DEVICES_STATUS.h"
#include "RTC_0.h"
#include "IR_DEFINES.h"

// Define Interrupt_Pending, which implements this module's corresponding operation.
u8 Interrupt_Pending(void)
{
	    // Check whether emergencyFlag || rtcChangeFlag is satisfied before entering this branch.
	    if(emergencyFlag || rtcChangeFlag)
		            // Return 1 to the calling function.
		            return 1;

	        // Return 0 to the calling function.
	        return 0;
}

// Define WaitEdge, which implements this module's corresponding operation.
unsigned char WaitEdge(unsigned int lvl, unsigned int max_us)
{
	// Declare and initialize the variable used by this module.
	unsigned int t = 0;

	// Repeat the following statements while the loop condition remains true.
	while(t < max_us)
	{
		// Check whether Interrupt_Pending() is satisfied before entering this branch.
		if(Interrupt_Pending())
			// Return 0 to the calling function.
			return 0;

		// Check whether RC5_PIN != lvl is satisfied before entering this branch.
		if(RC5_PIN != lvl)
			// Return 1 to the calling function.
			return 1;

		// Call delay_us to perform its defined operation.
		delay_us(STEP_US);
		// Update t with the value or result of the expression on this line.
		t += STEP_US;
	}

	// Return 0 to the calling function.
	return 0;
}

/* WAIT FOR IDLE */

// Define WaitIdle, which implements this module's corresponding operation.
void WaitIdle(void)
{
	// Declare and initialize the variable used by this module.
	unsigned int t = 0;
	// Declare and initialize the variable used by this module.
	unsigned int idle = 0;

	// Repeat the following statements while the loop condition remains true.
	while(t < 10000)
	{
		// Check whether Interrupt_Pending() is satisfied before entering this branch.
		if(Interrupt_Pending())
			// Return  to the calling function.
			return;

		// Check whether RC5_PIN == 0 is satisfied before entering this branch.
		if(RC5_PIN == 0)
			// Update idle with the value or result of the expression on this line.
			idle = 0;
		// Execute the alternative branch when the preceding condition is not satisfied.
		else
			// Update idle with the value or result of the expression on this line.
			idle += STEP_US;

		// Check whether idle >= 4000 is satisfied before entering this branch.
		if(idle >= 4000)
			// Return  to the calling function.
			return;

		// Call delay_us to perform its defined operation.
		delay_us(STEP_US);
		// Update t with the value or result of the expression on this line.
		t += STEP_US;
	}
}

/* RC5 RECEIVE FUNCTION */

// Define RC5_Receive, which implements this module's corresponding operation.
static unsigned char RC5_Receive(unsigned int *address,
		unsigned int *command,
		unsigned int *toggle)
{
	unsigned int data = 1;
	// Declare and initialize the variable used by this module.
	unsigned int i, lvl;

	// Call delay_us to perform its defined operation.
	delay_us(RC5_T - RC5_Q);

	// Repeat the loop body using the specified counter initialization, condition, and update.
	for(i = 0; i < 13; i++)
	{   
		// Check whether Interrupt_Pending() is satisfied before entering this branch.
		if(Interrupt_Pending())
			// Return 0 to the calling function.
			return 0;

		// Update lvl with the value or result of the expression on this line.
		lvl = RC5_PIN;

		// Check whether !WaitEdge(lvl, RC5_T) is satisfied before entering this branch.
		if(!WaitEdge(lvl, RC5_T))
			// Return 0 to the calling function.
			return 0;

		// Check whether Interrupt_Pending() is satisfied before entering this branch.
		if(Interrupt_Pending())
			// Return 0 to the calling function.
			return 0;

		// Call delay_us to perform its defined operation.
		delay_us(RC5_Q);

		// Check whether RC5_PIN == 0 is satisfied before entering this branch.
		if(RC5_PIN == 0)
			// Update data with the value or result of the expression on this line.
			data = (data << 1) | 1;
		// Execute the alternative branch when the preceding condition is not satisfied.
		else
			// Update data with the value or result of the expression on this line.
			data = (data << 1);

		// Call delay_us to perform its defined operation.
		delay_us(RC5_H);
	}

	// Check whether ((data >> 12) & 1) != 1 is satisfied before entering this branch.
	if(((data >> 12) & 1) != 1)
		// Return 0 to the calling function.
		return 0;

	*toggle = (data >> 11) & 1;
	*address = (data >> 6) & 0x1F;
	*command = data & 0x3F;

	// Return 1 to the calling function.
	return 1;
}


/* DUPLICATE FRAME FILTER */

// Declare and initialize the variable used by this module.
unsigned int last_address=0;
// Declare and initialize the variable used by this module.
unsigned int last_command=0;
// Declare and initialize the variable used by this module.
unsigned int last_toggle=0;

// Declare and initialize the variable used by this module.
unsigned char previous_key_valid=0;

/* LED CONTROL FUNCTION */

// Define LED_Control, which implements this module's corresponding operation.
void LED_Control(unsigned int command)
{
	// Check whether command == CMD_1 is satisfied before entering this branch.
	if(command == CMD_1)
	{
		// Execute this statement as part of the current operation.
		IO1PIN ^= (LED1_MASK);

		// Call Devices_Status to perform its defined operation.
		Devices_Status();
	}
	// Check this alternative condition if the preceding condition was not satisfied.
	else if(command == CMD_2)
	{
		// Execute this statement as part of the current operation.
		IO1PIN ^= (LED2_MASK);

		// Call Devices_Status to perform its defined operation.
		Devices_Status();
	}
	
}

// Define IR_Init, which implements this module's corresponding operation.
void IR_Init(void)
{
	//Configure P0.10 as GPIO
	PINSEL0 &= ~(3U << 20);
	
	// Configure the PINSEL0 register by applying the bit mask or value shown.
	PINSEL0 &= ~(3U << (TSOP_PIN * 2));
}

// Define IR_Process, which implements this module's corresponding operation.
u8 IR_Process(void)
{
	// Declare and initialize the variable used by this module.
	unsigned int address, command, toggle;

	// Do not process IR if an interrupt is pending
	if(Interrupt_Pending())
	             // Return 0 to the calling function.
	             return 0;
	
	
	// Wait for remote signal, but only for a limited time
	if(!WaitEdge(1, 20000))
   		// Return 0 to the calling function.
   		return 0;

	// Check interrupt before decoding
	if(Interrupt_Pending())
		// Return 0 to the calling function.
		return 0;

	// Check whether RC5_Receive(&address,&command,&toggle) is satisfied before entering this branch.
	if(RC5_Receive(&address,&command,&toggle))
	{
		// Check whether Interrupt_Pending() is satisfied before entering this branch.
		if(Interrupt_Pending())
			            // Return 0 to the calling function.
			            return 0;
		
		// Check whether address == 0 is satisfied before entering this branch.
		if(address == 0)   /* REPLACE WITH YOUR REMOTE ADDRESS */
		{
			if(!(previous_key_valid &&
						address == last_address &&
						command == last_command &&
						toggle == last_toggle))
			{
				last_address=address;
				// Update last_command with the value or result of the expression on this line.
				last_command=command;
				// Update last_toggle with the value or result of the expression on this line.
				last_toggle=toggle;
				// Update previous_key_valid with the value or result of the expression on this line.
				previous_key_valid=1;

				// Check whether Interrupt_Pending() is satisfied before entering this branch.
				if(Interrupt_Pending())
					// Return 0 to the calling function.
					return 0;
			
				// Call LED_Control to perform its defined operation.
				LED_Control(command);

			}
		}
	}

	// Call WaitIdle to perform its defined operation.
	WaitIdle();

	// Return 0 to the calling function.
	return 0;
}



