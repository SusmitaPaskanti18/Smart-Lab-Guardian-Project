//IR_DEFINES.h

/* RC5 SETTINGS */

// Define TSOP_PIN as a named constant or reusable macro for this module.
#define TSOP_PIN 7

// Define RC5_T as a named constant or reusable macro for this module.
#define RC5_T   1778
// Define RC5_H as a named constant or reusable macro for this module.
#define RC5_H   889
// Define RC5_Q as a named constant or reusable macro for this module.
#define RC5_Q   444
// Define STEP_US as a named constant or reusable macro for this module.
#define STEP_US 20

/* LED SETTINGS */

// Define LED1 as a named constant or reusable macro for this module.
#define LED1 25
// Define LED2 as a named constant or reusable macro for this module.
#define LED2 26
// Define LED3 as a named constant or reusable macro for this module.
#define LED3 18
// Define LED4 as a named constant or reusable macro for this module.
#define LED4 19

// Define LED_MASK as a named constant or reusable macro for this module.
#define LED_MASK ((1<<LED1)|(1<<LED2)|(1<<LED3)|(1<<LED4))

/* REPLACE THESE WITH YOUR REMOTE'S ACTUAL COMMAND VALUES */

// Define CMD_1 as a named constant or reusable macro for this module.
#define CMD_1  1
// Define CMD_2 as a named constant or reusable macro for this module.
#define CMD_2  2
// Define CMD_3 as a named constant or reusable macro for this module.
#define CMD_3  3
// Define CMD_4 as a named constant or reusable macro for this module.
#define CMD_4  4

/* READ TSOP OUTPUT */

// Define RC5_PIN as a named constant or reusable macro for this module.
#define RC5_PIN ((IO0PIN >> TSOP_PIN) & 1)
