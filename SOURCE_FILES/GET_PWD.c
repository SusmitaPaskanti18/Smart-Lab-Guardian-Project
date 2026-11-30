//GET_PWD.c

#include "KPM.h"
#include "KPM_DEFINES.h"
#include "LCD_DEFINES.h"
#include "LCD.h"
#include "GET_PWD.h"
#include "HANDLE_INT.h"

// Stores the last key pressed during password entry and indicates whether keypad entry was interrupted
u8 lastKey;  

// Define GET_PWD, which implements this module's corresponding operation.
void GET_PWD(u32 *pwd, u8 authenticated)
{
	//Password entry
	*pwd = 0;
	
	// Call HANDLE_INT to perform its defined operation.
	HANDLE_INT(authenticated);
	
	// Call CmdLCD to perform its defined operation.
	CmdLCD(CLEAR_LCD);
	// Call CmdLCD to perform its defined operation.
	CmdLCD(GOTO_LINE1_POS0);
	// Call StrLCD to perform its defined operation.
	StrLCD("ENTER PASSWORD:");
	
	// Call CmdLCD to perform its defined operation.
	CmdLCD(GOTO_LINE2_POS0);
	
	// Call ReadNum2 to perform its defined operation.
	ReadNum2(pwd,&lastKey);
	
	// Call HANDLE_INT to perform its defined operation.
	HANDLE_INT(authenticated);
}

