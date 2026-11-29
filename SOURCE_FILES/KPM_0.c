//KPM_0.c

#include <LPC21xx.h>
#include "TYPES.h"
#include "DEFINES.h"
#include "KPM_DEFINES.h"
#include "LCD_DEFINES.h"
#include "LCD.h"
#include "INT.h"

// Declare and initialize the variable used by this module.
u8 kpmLUT[4][4]=
{
	{'1','2','3','A'},
	{'4','5','6','B'},
	{'7','8','9','-'},
	{'C','0','=','+'}
};

void InitKPM(void)
{
  //ground all row lines
  WRITENIBBLE(IODIR1,ROW0,15);	
	//all col lines are input high
	//default any input & high
}	

// Define ColScan, which implements this module's corresponding operation.
u8 ColScan(void)
{
	// Declare and initialize the variable used by this module.
	u8 t;
	// Update t with the value or result of the expression on this line.
	t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;
	// Return t to the calling function.
	return t; 
}

// Define RowCheck, which implements this module's corresponding operation.
u8 RowCheck(void)
{
    // Declare and initialize the variable used by this module.
    u8 r;

    // Repeat the loop body using the specified counter initialization, condition, and update.
    for(r = 0; r < 4; r++)
    {
        // Make all row lines HIGH
        IOSET1 = (0x0F << ROW0);

        // Ground only the selected row
        IOCLR1 = (1U << (ROW0 + r));

        // Check if key was pressed in that row
        if(!ColScan())
            // Exit the current loop or switch block.
            break;
    }

    // Re-initialize all rows as ground
    IOCLR1 = (0x0F << ROW0);

    // Return r to the calling function.
    return r;
}


// Define ColCheck, which implements this module's corresponding operation.
u8 ColCheck(void)
{
	// Declare and initialize the variable used by this module.
	u8 c;
	// Repeat the loop body using the specified counter initialization, condition, and update.
	for(c=0;c<4;c++)
	{
		// Check whether READBIT(IOPIN1,COL0 + c)==0 is satisfied before entering this branch.
		if(READBIT(IOPIN1,COL0 + c)==0)
			// Exit the current loop or switch block.
			break;
	}
	// Return c to the calling function.
	return c;
}

// Define KeyScan, which implements this module's corresponding operation.
u8 KeyScan(void)
{
    // Declare and initialize the variable used by this module.
    u8 r,c,keyV;

    // Wait until a key is pressed or interrupt occurs
    while(ColScan() && !emergencyFlag &&
          !rtcChangeFlag);

    // Stop keypad scanning during interrupt request
    if(emergencyFlag || rtcChangeFlag)
        // Return 0 to the calling function.
        return 0;

    // Update r with the value or result of the expression on this line.
    r = RowCheck();

    // Check whether emergencyFlag || rtcChangeFlag is satisfied before entering this branch.
    if(emergencyFlag || rtcChangeFlag)
        // Return 0 to the calling function.
        return 0;

    // Update c with the value or result of the expression on this line.
    c = ColCheck();

    // Check whether emergencyFlag || rtcChangeFlag is satisfied before entering this branch.
    if(emergencyFlag || rtcChangeFlag)
        // Return 0 to the calling function.
        return 0;

    // Update keyV with the value or result of the expression on this line.
    keyV = kpmLUT[r][c];

    // Return keyV to the calling function.
    return keyV;
}

// Define ReadNum, which implements this module's corresponding operation.
u32 ReadNum(void)
{
    // Declare and initialize the variable used by this module.
    u32 keyV, sum=0;
    // Declare and initialize the variable used by this module.
    u8 count=0;

    // Repeat the following statements while the loop condition remains true.
    while(1)
    {
        // Check whether emergencyFlag || rtcChangeFlag is satisfied before entering this branch.
        if(emergencyFlag || rtcChangeFlag)
            // Return 0 to the calling function.
            return 0;

        // Update keyV with the value or result of the expression on this line.
        keyV = KeyScan();

        // Check whether emergencyFlag || rtcChangeFlag is satisfied before entering this branch.
        if(emergencyFlag || rtcChangeFlag)
            // Return 0 to the calling function.
            return 0;

        // Check whether (keyV >= '0') && (keyV <= '9') is satisfied before entering this branch.
        if((keyV >= '0') && (keyV <= '9'))
        {
            // Update sum with the value or result of the expression on this line.
            sum = (sum * 10) + (keyV - '0');
            // Update count with the value or result of the expression on this line.
            count++;

            // Call CmdLCD to perform its defined operation.
            CmdLCD(GOTO_LINE2_POS0);
            // Call U32LCD to perform its defined operation.
            U32LCD(sum);

            // Repeat the following statements while the loop condition remains true.
            while(ColScan() == 0 &&
                  !emergencyFlag && !rtcChangeFlag);
        }
        else if(keyV == 'B')
        {
            // Check whether count > 0 is satisfied before entering this branch.
            if(count > 0)
            {
                // Update sum with the value or result of the expression on this line.
                sum = sum / 10;
                // Update count with the value or result of the expression on this line.
                count--;

                // Call CmdLCD to perform its defined operation.
                CmdLCD(GOTO_LINE2_POS0);
                // Call StrLCD to perform its defined operation.
                StrLCD("        ");

                // Call CmdLCD to perform its defined operation.
                CmdLCD(GOTO_LINE2_POS0);
                // Call U32LCD to perform its defined operation.
                U32LCD(sum);
            }

            // Repeat the following statements while the loop condition remains true.
            while(ColScan() == 0 &&
                  !emergencyFlag && !rtcChangeFlag);
        }
        else if(keyV == 'C')
        {
            // Update sum with the value or result of the expression on this line.
            sum = 0;
            // Update count with the value or result of the expression on this line.
            count = 0;

            // Call CmdLCD to perform its defined operation.
            CmdLCD(GOTO_LINE2_POS0);
            // Call StrLCD to perform its defined operation.
            StrLCD("        ");

            // Repeat the following statements while the loop condition remains true.
            while(ColScan() == 0 &&
                  !emergencyFlag && !rtcChangeFlag);
        }
        else
        {
            // Repeat the following statements while the loop condition remains true.
            while(ColScan() == 0 &&
                  !emergencyFlag && !rtcChangeFlag);

            break;
        }
    }

    // Return sum to the calling function.
    return sum;
}

// Define ReadNum2, which implements this module's corresponding operation.
void ReadNum2(u32 *num,u8 *lastKey)
{
    // Declare and initialize the variable used by this module.
    u8 count=0;

    *num=0;

    // Repeat the following statements while the loop condition remains true.
    while(1)
    {
        // Check whether emergencyFlag || rtcChangeFlag is satisfied before entering this branch.
        if(emergencyFlag || rtcChangeFlag)
        {
            *lastKey=0;
            return;
        }

        *lastKey=KeyScan();

        // Check whether emergencyFlag || rtcChangeFlag is satisfied before entering this branch.
        if(emergencyFlag || rtcChangeFlag)
        {
            *lastKey=0;
            return;
        }

        // Check whether (*lastKey >= '0' is satisfied before entering this branch.
        if((*lastKey >= '0') &&
           (*lastKey <= '9') && (count < 4))
        {
            *num = (*num * 10) + (*lastKey - '0');

            CmdLCD(GOTO_LINE2_POS0 + count);
            // Call CharLCD to perform its defined operation.
            CharLCD('*');
            // Update count with the value or result of the expression on this line.
            count++;

            // Repeat the following statements while the loop condition remains true.
            while(ColScan() == 0 &&
                  !emergencyFlag && !rtcChangeFlag);
        }
        else if(*lastKey == 'B')
        {
            // Check whether count > 0 is satisfied before entering this branch.
            if(count > 0)
            {
                // Update count with the value or result of the expression on this line.
                count--;
                *num = *num / 10;

                // Call CmdLCD to perform its defined operation.
                CmdLCD(GOTO_LINE2_POS0 + count);
                // Call CharLCD to perform its defined operation.
                CharLCD(' ');
                // Call CmdLCD to perform its defined operation.
                CmdLCD(GOTO_LINE2_POS0 + count);
            }

            // Repeat the following statements while the loop condition remains true.
            while(ColScan() == 0 &&
                  !emergencyFlag && !rtcChangeFlag);
        }
        else if(*lastKey == 'C')
        {
            // Update count with the value or result of the expression on this line.
            count=0;
            *num=0;

            // Call CmdLCD to perform its defined operation.
            CmdLCD(GOTO_LINE2_POS0);
            // Call StrLCD to perform its defined operation.
            StrLCD("    ");

            // Repeat the following statements while the loop condition remains true.
            while(ColScan() == 0 &&
                  !emergencyFlag && !rtcChangeFlag);
        }
        else
        {
            // Repeat the following statements while the loop condition remains true.
            while(ColScan() == 0 &&
                  !emergencyFlag && !rtcChangeFlag);

            break;
        }
    }
}



