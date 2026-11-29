//LAB_TIME.c

#include <LPC21xx.h>
#include "DEFINES.h"
#include "TYPES.h"

// Define Is_Lab_Time, which implements this module's corresponding operation.
u8 Is_Lab_Time(void)
{
	//Checking Lab Operating Timings
	if(HOUR>= LAB_START_HOUR && HOUR<LAB_END_HOUR)
		// Return 1 to the calling function.
		return 1;
	// Execute the alternative branch when the preceding condition is not satisfied.
	else
	  // Return 0 to the calling function.
	  return 0;
}

