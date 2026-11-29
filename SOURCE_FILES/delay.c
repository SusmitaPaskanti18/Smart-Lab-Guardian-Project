//DELAY.c

#include "TYPES.h"

// Define delay_us, which implements this module's corresponding operation.
void delay_us(u32 dlyUS)
{
	//N * ~1us  @CCLK=60MHz
	for(dlyUS*=12;dlyUS>0;dlyUS--);
}

// Define delay_ms, which implements this module's corresponding operation.
void delay_ms(u32 dlyMS)
{
	//N * ~1ms  @CCLK=60MHz
	for(dlyMS*=12000;dlyMS>0;dlyMS--);
}
// Define delay_s, which implements this module's corresponding operation.
void delay_s(u32 dlyS)
{
	//N * ~1s @CCLK=60MHz
	for(dlyS*=12000000;dlyS>0;dlyS--);
}

