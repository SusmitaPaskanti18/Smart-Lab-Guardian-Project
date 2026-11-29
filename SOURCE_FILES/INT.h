//INT.h

#ifndef INTERRUPT_H
#define INTERRUPT_H

#include "TYPES.h"

// Declare the eint0_isr0 function for use by this or other source files.
void eint0_isr0(void) __irq;
// Declare the eint0_isr1 function for use by this or other source files.
void eint0_isr1(void) __irq;
// Declare the Int_Init function for use by this or other source files.
void Int_Init(void);

// Execute this statement as part of the current operation.
extern volatile u8 emergencyFlag;
// Execute this statement as part of the current operation.
extern volatile u8 rtcChangeFlag;

#endif

