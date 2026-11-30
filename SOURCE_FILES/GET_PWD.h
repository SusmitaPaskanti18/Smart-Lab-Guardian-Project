//GET_PWD.h

#include "TYPES.h"

//static volatile u32 pwd = 0;
extern u8 lastKey;
// Declare and initialize the variable used by this module.
static u8 attempts = 0;
// Declare and initialize the variable used by this module.
static u8 authenticated = 0;
// Declare and initialize the variable used by this module.
static  u8 I;


// Declare the GET_PWD function for use by this or other source files.
void GET_PWD(u32 *pwd, u8 authenticated);
