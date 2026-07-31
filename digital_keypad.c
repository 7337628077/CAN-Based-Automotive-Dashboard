#include <xc.h>
#include "digital_keypad.h"

/*====================================================================
 * Function : init_digital_keypad
 * Purpose  : Initialize digital keypad input pins.
 * Description :
 *     - Configures the microcontroller port connected to the keypad
 *       as input by setting the corresponding TRIS bits.
 *====================================================================*/
void init_digital_keypad(void)
{
    /* Configure the keypad pins as inputs */
    TRISC = TRISC | INPUT_PINS;
}

/*====================================================================
 * Function : read_digital_keypad
 * Purpose  : Read the state of the digital keypad.
 * Parameters :
 *     detection_type → STATE_CHANGE or LEVEL
 * Returns :
 *     Key press pattern (masked by INPUT_PINS) or 0xFF if no key pressed.
 * Description :
 *     - STATE_CHANGE mode: returns key press only on transition from
 *       released to pressed.
 *     - LEVEL mode: returns current key state continuously.
 *====================================================================*/
unsigned char read_digital_keypad(unsigned char detection_type)
{
    static unsigned char once = 1;  // Flag to track key press for state-change detection

    if (detection_type == STATE_CHANGE)
    {
        /* If any key is pressed and previous state was released */
        if (((KEY_PORT & INPUT_PINS) != ALL_RELEASED) && once)
        {
            once = 0;  // Lock to avoid repeated detection
            return (KEY_PORT & INPUT_PINS);
        }
        /* Reset flag when all keys are released */
        else if ((KEY_PORT & INPUT_PINS) == ALL_RELEASED)
        {
            once = 1;
        }
    }
    else if (detection_type == LEVEL)
    {
        /* Return current key state continuously */
        return (KEY_PORT & INPUT_PINS);
    }

    /* No key pressed */
    return 0xFF;
}

