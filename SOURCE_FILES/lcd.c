//LCD.c

#include <LPC21xx.h>
#include "LCD_DEFINES.h"
#include "DEFINES.h"
#include "TYPES.h"
#include "DELAY.h"

// Define WriteLCD, which implements this module's corresponding operation.
void WriteLCD(u8 byte)
{
	//select write operation
	IOCLR0=1<<LCD_RW;
	//place any byte on data pins d0 to d7
	WRITEBYTE(IOPIN0,LCD_DATA,byte);
	//provide high to low pulse for latching
	IOSET0=1<<LCD_EN;
	// Call delay_us to perform its defined operation.
	delay_us(1);
	// Configure the IOCLR0 register by applying the bit mask or value shown.
	IOCLR0=1<<LCD_EN;
	// Call delay_ms to perform its defined operation.
	delay_ms(2);
}

// Define CmdLCD, which implements this module's corresponding operation.
void CmdLCD(u8 cmd)
{
	//select cmd register
	IOCLR0=1<<LCD_RS;
	//write any cmd to lcd
	WriteLCD(cmd);
}

// Define InitLCD, which implements this module's corresponding operation.
void InitLCD(void)
{
	//cfg lcd connection gpio output pins
	//WRITEBYTE(IODIR0,LCD_DATA,0xFF);
	//SETBIT(IODIR0,LCD_RS);
	//SETBIT(IODIR0,LCD_RW);
	//SETBIT(IODIR0,LCD_EN);
	IODIR0|=(0xFF<<LCD_DATA)|(1<<LCD_RS)|
	        (1<<LCD_RW)|(1<<LCD_EN);
	//power on delay
	delay_ms(15);
	// Call CmdLCD to perform its defined operation.
	CmdLCD(0x30);
	// Call delay_ms to perform its defined operation.
	delay_ms(4);
	// Call delay_us to perform its defined operation.
	delay_us(100);
	// Call CmdLCD to perform its defined operation.
	CmdLCD(0x30);
	// Call delay_us to perform its defined operation.
	delay_us(100);
	// Call CmdLCD to perform its defined operation.
	CmdLCD(0x30);
	// Call CmdLCD to perform its defined operation.
	CmdLCD(MODE_8BIT_2LINE);
	// Call CmdLCD to perform its defined operation.
	CmdLCD(DSP_ON_CUR_OFF);
	// Call CmdLCD to perform its defined operation.
	CmdLCD(CLEAR_LCD);
	// Call CmdLCD to perform its defined operation.
	CmdLCD(SHIFT_CUR_RIGHT);
}

// Define CharLCD, which implements this module's corresponding operation.
void CharLCD(u8 asciiVal)
{
	//select data register
	IOSET0=1<<LCD_RS;
	//write to ddram via data register
	WriteLCD(asciiVal);
}

// Define StrLCD, which implements this module's corresponding operation.
void StrLCD(s8 *s)
{
	// Repeat the following statements while the loop condition remains true.
	while(*s)
		// Call CharLCD to perform its defined operation.
		CharLCD(*s++);
}

// Define U32LCD, which implements this module's corresponding operation.
void U32LCD(u32 n)
{
	// Declare and initialize the variable used by this module.
	s32 i=0;	u8 a[10];
	// Check whether n==0 is satisfied before entering this branch.
	if(n==0)
	{
		// Call CharLCD to perform its defined operation.
		CharLCD('0');
	}
  // Execute the alternative branch when the preceding condition is not satisfied.
  else
	{
		// Repeat the following statements while the loop condition remains true.
		while(n>0)
		{
			// Update a[i with the value or result of the expression on this line.
			a[i++]=(n%10)+48;
			// Update n with the value or result of the expression on this line.
			n/=10;
		}
		// Repeat the loop body using the specified counter initialization, condition, and update.
		for(--i;i>=0;i--)
		{
			// Call CharLCD to perform its defined operation.
			CharLCD(a[i]);
		}
	}		
}

// Define S32LCD, which implements this module's corresponding operation.
void S32LCD(s32 n)
{
	// Check whether n<0 is satisfied before entering this branch.
	if(n<0)
	{
		// Call CharLCD to perform its defined operation.
		CharLCD('-');
		// Update n with the value or result of the expression on this line.
		n=-n;
	}
	// Call U32LCD to perform its defined operation.
	U32LCD(n);
}

// Define F32LCD, which implements this module's corresponding operation.
void F32LCD(f32 fn,u8 nDP)
{
   // Declare and initialize the variable used by this module.
   u32 n,i;
	 // Check whether fn<0.0 is satisfied before entering this branch.
	 if(fn<0.0)
	 {	 
		 // Call CharLCD to perform its defined operation.
		 CharLCD('-');
		 // Update fn with the value or result of the expression on this line.
		 fn=-fn;
	 }	 
   // Update n with the value or result of the expression on this line.
   n=fn;
   // Call U32LCD to perform its defined operation.
   U32LCD(n);
   // Call CharLCD to perform its defined operation.
   CharLCD('.');
	 // Repeat the loop body using the specified counter initialization, condition, and update.
	 for(i=0;i<nDP;i++)
	 {
		// Update fn with the value or result of the expression on this line.
		fn=(fn-n) * 10;
		// Update n with the value or result of the expression on this line.
		n=fn;
    // Call CharLCD to perform its defined operation.
    CharLCD(n+48);		 
	 }		 
}

// Define BuildCGRAM, which implements this module's corresponding operation.
void BuildCGRAM(u8 *p,u8 nBytes)
{
	// Declare and initialize the variable used by this module.
	u32 i;
	// Call CmdLCD to perform its defined operation.
	CmdLCD(GOTO_CGRAM_START);
	// Configure the IOCLR0 register by applying the bit mask or value shown.
	IOCLR0=1<<LCD_RW;
	// Configure the IOSET0 register by applying the bit mask or value shown.
	IOSET0=1<<LCD_RS;
	// Repeat the loop body using the specified counter initialization, condition, and update.
	for(i=0;i<nBytes;i++)
	{
		//write to cgram via  data reg
		WriteLCD(p[i]);
	}
	//return back ddram
	CmdLCD(GOTO_LINE1_POS0);
}

