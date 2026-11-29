//RTC_INIT_0.c

#include <LPC21xx.h>
#include "KPM.h"
#include "LCD_DEFINES.h"
#include "LCD.h"
#include "DELAY.h"
#include "INT.h"

// Declare and initialize the variable used by this module.
static u8 fieldWidth[6] = {2,2,2,2,2,4};
// Declare and initialize the variable used by this module.
static u8 fieldPos[6] = {0,3,6,0,3,6};

// Check leap year
static u8 IsLeapYear(u32 year)
{
    // Check whether (year % 400 == 0 is satisfied before entering this branch.
    if((year % 400 == 0) ||
       ((year % 4 == 0) && (year % 100 != 0)))
        return 1;

    // Return 0 to the calling function.
    return 0;
}

// Validate entered date
static u8 IsValidDate(u32 date, u32 month, u32 year)
{
    // Declare and initialize the variable used by this module.
    u32 maxDays;

    // Check whether year < 2000 || year > 2099 is satisfied before entering this branch.
    if(year < 2000 || year > 2099)
        // Return 0 to the calling function.
        return 0;

    // Check whether month < 1 || month > 12 is satisfied before entering this branch.
    if(month < 1 || month > 12)
        // Return 0 to the calling function.
        return 0;

    // Check whether month == 2 is satisfied before entering this branch.
    if(month == 2)
    {
        // Check whether IsLeapYear(year) is satisfied before entering this branch.
        if(IsLeapYear(year))
            // Update maxDays with the value or result of the expression on this line.
            maxDays = 29;
        // Execute the alternative branch when the preceding condition is not satisfied.
        else
            // Update maxDays with the value or result of the expression on this line.
            maxDays = 28;
    }
    // Check this alternative condition if the preceding condition was not satisfied.
    else if((month == 4) || (month == 6) ||
            (month == 9) || (month == 11))
    {
        maxDays = 30;
    }
    // Execute the alternative branch when the preceding condition is not satisfied.
    else
    {
        // Update maxDays with the value or result of the expression on this line.
        maxDays = 31;
    }

    // Check whether date < 1 || date > maxDays is satisfied before entering this branch.
    if(date < 1 || date > maxDays)
        // Return 0 to the calling function.
        return 0;

    // Return 1 to the calling function.
    return 1;
}

// Validate complete RTC values
static u8 IsValidTimeDate(u32 hour, u32 min,
                          u32 sec, u32 date,
                          u32 month, u32 year)
{
    if(hour > 23 || min > 59 || sec > 59)
        // Return 0 to the calling function.
        return 0;

    // Check whether !IsValidDate(date, month, year) is satisfied before entering this branch.
    if(!IsValidDate(date, month, year))
        // Return 0 to the calling function.
        return 0;

    // Return 1 to the calling function.
    return 1;
}

// Display current RTC time and date
void RTC_Display(void)
{
    // Call CmdLCD to perform its defined operation.
    CmdLCD(CLEAR_LCD);

    // Display time
    CmdLCD(GOTO_LINE1_POS0);

    // Call CharLCD to perform its defined operation.
    CharLCD((HOUR / 10) + '0');
    // Call CharLCD to perform its defined operation.
    CharLCD((HOUR % 10) + '0');
    // Call CharLCD to perform its defined operation.
    CharLCD(':');

    // Call CharLCD to perform its defined operation.
    CharLCD((MIN / 10) + '0');
    // Call CharLCD to perform its defined operation.
    CharLCD((MIN % 10) + '0');
    // Call CharLCD to perform its defined operation.
    CharLCD(':');

    // Call CharLCD to perform its defined operation.
    CharLCD((SEC / 10) + '0');
    // Call CharLCD to perform its defined operation.
    CharLCD((SEC % 10) + '0');

    // Display date
    CmdLCD(GOTO_LINE2_POS0);

    // Call CharLCD to perform its defined operation.
    CharLCD((DOM / 10) + '0');
    // Call CharLCD to perform its defined operation.
    CharLCD((DOM % 10) + '0');
    // Call CharLCD to perform its defined operation.
    CharLCD('/');

    // Call CharLCD to perform its defined operation.
    CharLCD((MONTH / 10) + '0');
    // Call CharLCD to perform its defined operation.
    CharLCD((MONTH % 10) + '0');
    // Call CharLCD to perform its defined operation.
    CharLCD('/');

    // Call U32LCD to perform its defined operation.
    U32LCD(YEAR);
		// Call delay_s to perform its defined operation.
		delay_s(1);
		
}

// Define RTC_Init, which implements this module's corresponding operation.
void RTC_Init(void)
{
    // Set prescaler for RTC 1-second tick
	  CCR &= ~(1U << 0);
	  
	  // Configure the PREINT register by applying the bit mask or value shown.
	  PREINT = 365;
    // Configure the PREFRAC register by applying the bit mask or value shown.
    PREFRAC = 6912;

    // Enable RTC
    CCR |= (1U << 0);

    // Set default values only if RTC values are invalid
    if(!IsValidTimeDate(HOUR, MIN, SEC,
                        DOM, MONTH, YEAR))
    {
        HOUR = 15;
        // Update MIN with the value or result of the expression on this line.
        MIN = 45;
        // Update SEC with the value or result of the expression on this line.
        SEC = 0;

        // Update DOM with the value or result of the expression on this line.
        DOM = 5;
        // Update MONTH with the value or result of the expression on this line.
        MONTH = 11;
        // Update YEAR with the value or result of the expression on this line.
        YEAR = 2026;

        // Update DOW with the value or result of the expression on this line.
        DOW = 0;
    }
		
}

// Define RTC_ShowField, which implements this module's corresponding operation.
void RTC_ShowField(u8 field, u32 value, u8 count)
{
    // Declare and initialize the variable used by this module.
    u8 i;
    // Declare and initialize the variable used by this module.
    u32 temp;
    // Declare and initialize the variable used by this module.
    u8 digits[4];

    // Update temp with the value or result of the expression on this line.
    temp = value;

    // Repeat the loop body using the specified counter initialization, condition, and update.
    for(i=0; i<fieldWidth[field]; i++)
    {
        digits[fieldWidth[field]-1-i] =
            (temp % 10) + '0';

        temp = temp / 10;
    }

    // Check whether field < 3 is satisfied before entering this branch.
    if(field < 3)
        // Call CmdLCD to perform its defined operation.
        CmdLCD(GOTO_LINE1_POS0 + fieldPos[field]);
    // Execute the alternative branch when the preceding condition is not satisfied.
    else
        // Call CmdLCD to perform its defined operation.
        CmdLCD(GOTO_LINE2_POS0 + fieldPos[field]);

    // Repeat the loop body using the specified counter initialization, condition, and update.
    for(i=0; i<fieldWidth[field]; i++)
    {
        // Check whether i < fieldWidth[field]-count is satisfied before entering this branch.
        if(i < fieldWidth[field]-count)
            // Call CharLCD to perform its defined operation.
            CharLCD(' ');
        // Execute the alternative branch when the preceding condition is not satisfied.
        else
            // Call CharLCD to perform its defined operation.
            CharLCD(digits[i]);
    }
}

// Define RTC_DrawEditor, which implements this module's corresponding operation.
void RTC_DrawEditor(u32 values[], u8 count[])
{
    // Declare and initialize the variable used by this module.
    u8 i;

    // Call CmdLCD to perform its defined operation.
    CmdLCD(CLEAR_LCD);

    // Display time separators
    CmdLCD(GOTO_LINE1_POS0 + 2);
    // Call CharLCD to perform its defined operation.
    CharLCD(':');

    // Call CmdLCD to perform its defined operation.
    CmdLCD(GOTO_LINE1_POS0 + 5);
    // Call CharLCD to perform its defined operation.
    CharLCD(':');

    // Display date separators
    CmdLCD(GOTO_LINE2_POS0 + 2);
    // Call CharLCD to perform its defined operation.
    CharLCD('/');

    // Call CmdLCD to perform its defined operation.
    CmdLCD(GOTO_LINE2_POS0 + 5);
    // Call CharLCD to perform its defined operation.
    CharLCD('/');

    // Display all six fields
    for(i=0; i<6; i++)
        // Call RTC_ShowField to perform its defined operation.
        RTC_ShowField(i, values[i], count[i]);
}

// Define RTC_SetCursor, which implements this module's corresponding operation.
void RTC_SetCursor(u8 field)
{
    // Check whether field < 3 is satisfied before entering this branch.
    if(field < 3)
        // Call CmdLCD to perform its defined operation.
        CmdLCD(GOTO_LINE1_POS0 + fieldPos[field]);
    // Execute the alternative branch when the preceding condition is not satisfied.
    else
        // Call CmdLCD to perform its defined operation.
        CmdLCD(GOTO_LINE2_POS0 + fieldPos[field]);

    // Call CmdLCD to perform its defined operation.
    CmdLCD(DSP_ON_CUR_ON);
}

// Define RTC_time_change, which implements this module's corresponding operation.
int RTC_time_change(void)
{
    // Declare and initialize the variable used by this module.
    u32 values[6];
    // Declare and initialize the variable used by this module.
    u8 count[6];
    // Declare and initialize the variable used by this module.
    u8 field=0;
    // Declare and initialize the variable used by this module.
    u8 keyV;
    // Declare and initialize the variable used by this module.
    u8 i;

    // Read current RTC values
    values[0] = HOUR;
    // Update values[1] with the value or result of the expression on this line.
    values[1] = MIN;
    // Update values[2] with the value or result of the expression on this line.
    values[2] = SEC;
    // Update values[3] with the value or result of the expression on this line.
    values[3] = DOM;
    // Update values[4] with the value or result of the expression on this line.
    values[4] = MONTH;
    // Update values[5] with the value or result of the expression on this line.
    values[5] = YEAR;

    // Initially all digits are present
    for(i=0; i<6; i++)
        // Update count[i] with the value or result of the expression on this line.
        count[i] = fieldWidth[i];

    // Display current time and date
    RTC_DrawEditor(values, count);

    // Call RTC_SetCursor to perform its defined operation.
    RTC_SetCursor(field);

    // Repeat the following statements while the loop condition remains true.
    while(1)
    {
        // Emergency interrupt has highest priority
        if(emergencyFlag)
        {
            // Call CmdLCD to perform its defined operation.
            CmdLCD(DSP_ON_CUR_OFF);
            // Return 0 to the calling function.
            return 0;
        }

        // Update keyV with the value or result of the expression on this line.
        keyV = KeyScan();

        // Check whether emergencyFlag is satisfied before entering this branch.
        if(emergencyFlag)
        {
            // Call CmdLCD to perform its defined operation.
            CmdLCD(DSP_ON_CUR_OFF);
            // Return 0 to the calling function.
            return 0;
        }

        // NEXT FIELD
        if(keyV == '+')
        {
            // Check whether field < 5 is satisfied before entering this branch.
            if(field < 5)
                // Update field with the value or result of the expression on this line.
                field++;
            // Execute the alternative branch when the preceding condition is not satisfied.
            else
                // Update field with the value or result of the expression on this line.
                field=0;

            // Call RTC_SetCursor to perform its defined operation.
            RTC_SetCursor(field);
        }

        // PREVIOUS FIELD
        else if(keyV == '-')
        {
            // Check whether field > 0 is satisfied before entering this branch.
            if(field > 0)
                // Update field with the value or result of the expression on this line.
                field--;
            // Execute the alternative branch when the preceding condition is not satisfied.
            else
                // Update field with the value or result of the expression on this line.
                field=5;

            // Call RTC_SetCursor to perform its defined operation.
            RTC_SetCursor(field);
        }

        // BACKSPACE
        else if(keyV == 'B')
        {
            // Check whether count[field] > 0 is satisfied before entering this branch.
            if(count[field] > 0)
            {
                // Update values[field] with the value or result of the expression on this line.
                values[field] = values[field] / 10;
                // Update count[field] with the value or result of the expression on this line.
                count[field]--;

                RTC_ShowField(field, values[field],
                              count[field]);

                RTC_SetCursor(field);
            }
        }

        // CLEAR SELECTED FIELD
        else if(keyV == 'C')
        {
            // Update values[field] with the value or result of the expression on this line.
            values[field] = 0;
            // Update count[field] with the value or result of the expression on this line.
            count[field] = 0;

            RTC_ShowField(field, values[field],
                          count[field]);

            RTC_SetCursor(field);
        }

        // ENTER DIGITS
        else if(keyV >= '0' && keyV <= '9')
        {
            // Check whether count[field] < fieldWidth[field] is satisfied before entering this branch.
            if(count[field] < fieldWidth[field])
            {
                // Update values[field] with the value or result of the expression on this line.
                values[field] =
                    (values[field] * 10) + (keyV - '0');

                count[field]++;

                RTC_ShowField(field, values[field],
                              count[field]);

                RTC_SetCursor(field);
            }
        }

        // OK AND VALIDATE
        else if(keyV == '=')
        {
            // Check whether emergencyFlag is satisfied before entering this branch.
            if(emergencyFlag)
                // Return 0 to the calling function.
                return 0;

            // Check whether the specified condition is satisfied before entering this branch.
            if(IsValidTimeDate(values[0], values[1],
                               values[2], values[3],
                               values[4], values[5]))
            {
                if(emergencyFlag)
                    // Return 0 to the calling function.
                    return 0;

                // Update RTC only after validation
                HOUR = values[0];
                // Update MIN with the value or result of the expression on this line.
                MIN = values[1];
                // Update SEC with the value or result of the expression on this line.
                SEC = values[2];

                // Update DOM with the value or result of the expression on this line.
                DOM = values[3];
                // Update MONTH with the value or result of the expression on this line.
                MONTH = values[4];
                // Update YEAR with the value or result of the expression on this line.
                YEAR = values[5];

                // Call CmdLCD to perform its defined operation.
                CmdLCD(DSP_ON_CUR_OFF);

                // Call CmdLCD to perform its defined operation.
                CmdLCD(CLEAR_LCD);
                // Call CmdLCD to perform its defined operation.
                CmdLCD(GOTO_LINE1_POS0);
                // Call StrLCD to perform its defined operation.
                StrLCD("TIME UPDATED");

                // Call delay_s to perform its defined operation.
                delay_s(1);

                // Call RTC_Display to perform its defined operation.
                RTC_Display();

                // Return 1 to the calling function.
                return 1;
            }
            // Execute the alternative branch when the preceding condition is not satisfied.
            else
            {
                // Call CmdLCD to perform its defined operation.
                CmdLCD(DSP_ON_CUR_OFF);

                // Call CmdLCD to perform its defined operation.
                CmdLCD(CLEAR_LCD);
                // Call CmdLCD to perform its defined operation.
                CmdLCD(GOTO_LINE1_POS0);
                // Call StrLCD to perform its defined operation.
                StrLCD("INVALID TIME");

                // Give time to read the message
                for(i=0; i<10; i++)
                {
                    // Check whether emergencyFlag is satisfied before entering this branch.
                    if(emergencyFlag)
                        // Return 0 to the calling function.
                        return 0;

                    // Call delay_ms to perform its defined operation.
                    delay_ms(100);
                }

                // Restore previous editing values
                RTC_DrawEditor(values, count);
                // Call RTC_SetCursor to perform its defined operation.
                RTC_SetCursor(field);
            }
        }

        // Wait until key is released
        while(ColScan() == 0 && !emergencyFlag);

        // Check whether emergencyFlag is satisfied before entering this branch.
        if(emergencyFlag)
        {
            // Call CmdLCD to perform its defined operation.
            CmdLCD(DSP_ON_CUR_OFF);
            // Return 0 to the calling function.
            return 0;
        }
    }
}

// Define RTC_Time_Display, which implements this module's corresponding operation.
void RTC_Time_Display(void)
{
    // Declare and initialize the variable used by this module.
    static u32 lastSec = 100;

    // Check whether SEC != lastSec is satisfied before entering this branch.
    if(SEC != lastSec)
    {
        // Update lastSec with the value or result of the expression on this line.
        lastSec = SEC;

        // Call CmdLCD to perform its defined operation.
        CmdLCD(GOTO_LINE1_POS0);

        // Call CharLCD to perform its defined operation.
        CharLCD((HOUR / 10) + '0');
        // Call CharLCD to perform its defined operation.
        CharLCD((HOUR % 10) + '0');
        // Call CharLCD to perform its defined operation.
        CharLCD(':');

        // Call CharLCD to perform its defined operation.
        CharLCD((MIN / 10) + '0');
        // Call CharLCD to perform its defined operation.
        CharLCD((MIN % 10) + '0');
        // Call CharLCD to perform its defined operation.
        CharLCD(':');

        // Call CharLCD to perform its defined operation.
        CharLCD((SEC / 10) + '0');
        // Call CharLCD to perform its defined operation.
        CharLCD((SEC % 10) + '0');
    }
}

