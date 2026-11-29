//KPM.h

#include "TYPES.h"

// Declare the InitKPM function for use by this or other source files.
void InitKPM(void);
// Declare the ColScan function for use by this or other source files.
u8   ColScan(void);
// Declare the RowCheck function for use by this or other source files.
u8   RowCheck(void);
// Declare the ColCheck function for use by this or other source files.
u8   ColCheck(void);
// Declare the KeyScan function for use by this or other source files.
u8   KeyScan(void);
// Declare the ReadNum function for use by this or other source files.
u32  ReadNum(void);
// Declare the ReadNum2 function for use by this or other source files.
void ReadNum2(u32 *,u8 *);
