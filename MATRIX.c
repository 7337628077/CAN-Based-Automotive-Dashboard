#include <xc.h>
#include "MATRIX.h"

/*====================================================================
 * Function : init_matrix_keypad
 * Purpose  : Initialize 3x4 matrix keypad
 * Description :
 *     - Configures PORTB as digital I/O
 *     - Sets row pins (RB7-RB5) as outputs
 *     - Sets column pins (RB4-RB1) as inputs
 *     - Enables internal pull-ups for input columns
 *====================================================================*/
void init_matrix_keypad(void)
{
    /* Configure PORTB as digital */
    ADCON1 = 0x0F;

    /* Set Rows (RB7-RB5) as outputs and Columns (RB4-RB1) as inputs */
    TRISB = 0x1E;

    /* Enable pull-ups for input columns */
    RBPU = 0;

    /* Set row outputs high initially */
    MATRIX_KEYPAD_PORT = MATRIX_KEYPAD_PORT | 0xE0;
}

/*====================================================================
 * Function : scan_key
 * Purpose  : Scan 3x4 matrix keypad for pressed key
 * Returns  :
 *     Key number (1–12) if pressed, 0xFF if no key pressed
 *====================================================================*/
unsigned char scan_key(void)
{
    /* Scan first row */
    ROW1 = LO; ROW2 = HI; ROW3 = HI;
    if (COL1 == LO) return 1;
    if (COL2 == LO) return 4;
    if (COL3 == LO) return 7;
    if (COL4 == LO) return 10;

    /* Scan second row */
    ROW1 = HI; ROW2 = LO; ROW3 = HI;
    if (COL1 == LO) return 2;
    if (COL2 == LO) return 5;
    if (COL3 == LO) return 8;
    if (COL4 == LO) return 11;

    /* Scan third row */
    ROW1 = HI; ROW2 = HI; ROW3 = LO;
    /* TODO: ROW3 toggled twice; may be for debounce */
    ROW3 = LO;
    if (COL1 == LO) return 3;
    if (COL2 == LO) return 6;
    if (COL3 == LO) return 9;
    if (COL4 == LO) return 12;

    /* No key pressed */
    return 0xFF;
}

/*====================================================================
 * Function : read_switches
 * Purpose  : Read keypad with optional detection modes
 * Parameters :
 *     detection_type → STATE_CHANGE or LEVEL_CHANGE
 * Returns :
 *     Key number (1–12) or 0xFF if no key pressed
 * Description :
 *     - STATE_CHANGE: returns key only on transition from released
 *       to pressed (prevents repeated detection)
 *     - LEVEL_CHANGE: returns current key state continuously
 *====================================================================*/
unsigned char read_switches(unsigned char detection_type)
{
    static unsigned char once = 1;  // Flag for state-change detection
    static unsigned char key;

    if (detection_type == STATE_CHANGE)
    {
        key = scan_key();
        if (key != 0xFF && once)
        {
            once = 0;  // Lock until key released
            return key;
        }
        else if (key == 0xFF)
        {
            once = 1;  // Reset for next press
        }
    }
    else if (detection_type == LEVEL_CHANGE)
    {
        return scan_key();  // Continuous key reading
    }

    return 0xFF;  // No key pressed
}

