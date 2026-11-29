//LCD_DEFINES.h
//HD44780 Commands 

// Define CLEAR_LCD as a named constant or reusable macro for this module.
#define CLEAR_LCD            0x01 
// Define RET_CUR_HOME as a named constant or reusable macro for this module.
#define RET_CUR_HOME         0x02 
// Define SHIFT_CUR_RIGHT as a named constant or reusable macro for this module.
#define SHIFT_CUR_RIGHT      0x06 
// Define SHIFT_CUR_LEFT as a named constant or reusable macro for this module.
#define SHIFT_CUR_LEFT       0x07 
// Define DSP_OFF as a named constant or reusable macro for this module.
#define DSP_OFF              0x08 
// Define DSP_ON_CUR_OFF as a named constant or reusable macro for this module.
#define DSP_ON_CUR_OFF       0x0c 
// Define DSP_ON_CUR_ON as a named constant or reusable macro for this module.
#define DSP_ON_CUR_ON        0x0E 
// Define DSP_ON_CUR_BLINK as a named constant or reusable macro for this module.
#define DSP_ON_CUR_BLINK     0x0F 
// Define SHIFT_DISP_LEFT as a named constant or reusable macro for this module.
#define SHIFT_DISP_LEFT      0x10 
// Define SHIFT_DISP_RIGHT as a named constant or reusable macro for this module.
#define SHIFT_DISP_RIGHT     0x14 
// Define MODE_8BIT_1LINE as a named constant or reusable macro for this module.
#define MODE_8BIT_1LINE      0x30 
// Define MODE_4BIT_1LINE as a named constant or reusable macro for this module.
#define MODE_4BIT_1LINE      0x20 
// Define MODE_8BIT_2LINE as a named constant or reusable macro for this module.
#define MODE_8BIT_2LINE      0x38 
// Define MODE_4BIT_2LINE as a named constant or reusable macro for this module.
#define MODE_4BIT_2LINE      0x28 
// Define GOTO_LINE1_POS0 as a named constant or reusable macro for this module.
#define GOTO_LINE1_POS0      0x80 
// Define GOTO_LINE2_POS0 as a named constant or reusable macro for this module.
#define GOTO_LINE2_POS0      0xC0 
// Define GOTO_LINE3_POS0 as a named constant or reusable macro for this module.
#define GOTO_LINE3_POS0      0x94 
// Define GOTO_LINE4_POS0 as a named constant or reusable macro for this module.
#define GOTO_LINE4_POS0      0xD4 
// Define GOTO_CGRAM_START as a named constant or reusable macro for this module.
#define GOTO_CGRAM_START     0x40

//lcd connection pins
#define LCD_DATA 8//@p0.8 to p0.15
// Define LCD_RS as a named constant or reusable macro for this module.
#define LCD_RS   16//@p0.16
// Define LCD_RW as a named constant or reusable macro for this module.
#define LCD_RW   17//@p0.17
// Define LCD_EN as a named constant or reusable macro for this module.
#define LCD_EN   18//@p0.18
