//LCD.h

#include "TYPES.h"

// Declare the WriteLCD function for use by this or other source files.
void WriteLCD(u8 byte);
// Declare the CmdLCD function for use by this or other source files.
void CmdLCD(u8 cmd);
// Declare the InitLCD function for use by this or other source files.
void InitLCD(void);
// Declare the CharLCD function for use by this or other source files.
void CharLCD(u8 asciiVal);
// Declare the StrLCD function for use by this or other source files.
void StrLCD(s8 *);
// Declare the U32LCD function for use by this or other source files.
void U32LCD(u32);
// Declare the S32LCD function for use by this or other source files.
void S32LCD(s32);
// Declare the F32LCD function for use by this or other source files.
void F32LCD(f32,u8 nDP);
// Declare the BuildCGRAM function for use by this or other source files.
void BuildCGRAM(const u8 *p,u8 nBytes);
