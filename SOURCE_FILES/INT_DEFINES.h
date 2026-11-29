//INT_DEFINES.h

// Define EINT0_PIN_FUNC as a named constant or reusable macro for this module.
#define EINT0_PIN_FUNC    /*0x0000000C*/   (3U << 2)   // P0.1 = EINT0
// Define EINT1_PIN_FUNC as a named constant or reusable macro for this module.
#define EINT1_PIN_FUNC    /*0x000000CC*/   (3U << 6)   // P0.3 = EINT1

// Define EINT_VIC_CHNO_0 as a named constant or reusable macro for this module.
#define EINT_VIC_CHNO_0   14
// Define EINT_VIC_CHNO_1 as a named constant or reusable macro for this module.
#define EINT_VIC_CHNO_1   15

// Active LOW device LEDs
#define LED1_PIN         25
// Define LED2_PIN as a named constant or reusable macro for this module.
#define LED2_PIN         26

// Define BUZZER as a named constant or reusable macro for this module.
#define BUZZER           31

// Define LED1_MASK as a named constant or reusable macro for this module.
#define LED1_MASK        (1U << LED1_PIN)
// Define LED2_MASK as a named constant or reusable macro for this module.
#define LED2_MASK        (1U << LED2_PIN)

// Define DEVICE_LED_MASK as a named constant or reusable macro for this module.
#define DEVICE_LED_MASK  (LED1_MASK | LED2_MASK)

// Old macro names retained for compatibility
#define EINT_STATUS_LED0 LED1_MASK
// Define EINT_STATUS_LED1 as a named constant or reusable macro for this module.
#define EINT_STATUS_LED1 LED2_MASK
