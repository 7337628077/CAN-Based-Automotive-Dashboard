#include <xc.h>
#include "new_matrix.h"

/*==============================================================
 * File : new_matrix.c
 * Purpose : Driver code for interfacing a 4x3 or 4x4 Matrix Keypad
 * Description :
 *     - Initializes matrix keypad pins.
 *     - Scans the keypad for pressed keys.
 *     - Supports two detection modes: STATE_CHANGE and LEVEL_CHANGE.
 *==============================================================*/

/*--------------------------------------------------------------
 * Function: init_matrix_keypad
 * Purpose : Configures I/O ports and initializes matrix keypad.
 *--------------------------------------------------------------*/
void init_matrix_keypad(void)
{
    /* Configure PORTB as digital I/O */
    ADCON1 = 0x0F;  // Disable analog inputs, enable all PORTB as digital

    /* Set Rows (RB7 - RB5) as outputs and Columns (RB4 - RB1) as inputs
     * Binary: 0001 1110 → Inputs on RB4–RB1, Outputs on RB7–RB5
     */
    TRISB = 0x1E;

    /* Enable PORTB internal pull-ups for column lines */
    RBPU = 0;

    /* Initialize row lines to HIGH (idle state) */
    MATRIX_KEYPAD_PORT = MATRIX_KEYPAD_PORT | 0xE0;
}

/*--------------------------------------------------------------
 * Function: scan_key
 * Purpose : Scans the matrix keypad and returns the key number.
 * Returns :
 *      - Key number (1–12) if pressed
 *      - 0xFF if no key is pressed
 *--------------------------------------------------------------*/
unsigned char scan_key(void)
{
    /*------------------------ Row 1 Active ------------------------*/
    ROW1 = LO;
    ROW2 = HI;
    ROW3 = HI;

    if (COL1 == LO) return 1;
    else if (COL2 == LO) return 4;
    else if (COL3 == LO) return 7;
    else if (COL4 == LO) return 10;

    /*------------------------ Row 2 Active ------------------------*/
    ROW1 = HI;
    ROW2 = LO;
    ROW3 = HI;

    if (COL1 == LO) return 2;
    else if (COL2 == LO) return 5;
    else if (COL3 == LO) return 8;
    else if (COL4 == LO) return 11;

    /*------------------------ Row 3 Active ------------------------*/
    ROW1 = HI;
    ROW2 = HI;
    ROW3 = LO;
    /* NOTE: Extra assignment for ROW3 ensures stable low state */
    ROW3 = LO;

    if (COL1 == LO) return 3;
    else if (COL2 == LO) return 6;
    else if (COL3 == LO) return 9;
    else if (COL4 == LO) return 12;

    /* If no key press detected, return 0xFF */
    return 0xFF;
}

/*--------------------------------------------------------------
 * Function: read_switches
 * Purpose : Detects key presses based on the selected mode.
 * Input   :
 *     detection_type :
 *         STATE_CHANGE - Detects key press only on transition
 *         LEVEL_CHANGE - Continuously detects pressed key
 * Returns :
 *     - Key number (1–12) if detected
 *     - 0xFF if no key is pressed
 *--------------------------------------------------------------*/
unsigned char read_switches(unsigned char detection_type)
{
    static unsigned char once = 1, key;

    /*-------------------- Mode 1: STATE_CHANGE --------------------*/
    if (detection_type == STATE_CHANGE)
    {
        key = scan_key();

        /* Detect only the transition (key press edge) */
        if (key != 0xFF && once)
        {
            once = 0;         // Latch the press
            return key;
        }
        else if (key == 0xFF)
        {
            once = 1;         // Reset latch when key is released
        }
    }
    /*-------------------- Mode 2: LEVEL_CHANGE --------------------*/
    else if (detection_type == LEVEL_CHANGE)
    {
        return scan_key();    // Return current key level
    }

    /* No valid key press detected */
    return 0xFF;
}

