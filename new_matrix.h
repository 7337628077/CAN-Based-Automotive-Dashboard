#ifndef NEW_MATRIX_H
#define NEW_MATRIX_H

#include <xc.h>

/*====================================================================
 * File Name    : new_matrix.h
 * Description  : Header file for 4x3 or 4x4 Matrix Keypad driver.
 *                Provides definitions, constants, and function
 *                prototypes to scan keys and detect state/level changes.
 * Target MCU   : PIC Microcontroller (XC8 compiler)
 *====================================================================*/

/*--------------------------------------------------------------
 * Matrix Keypad Configuration
 *--------------------------------------------------------------*/
#define MAX_ROW             4       // Maximum rows in keypad
#define MAX_COL             3       // Maximum columns in keypad

/* Detection modes for key presses */
#define STATE_CHANGE        1       // Detect key press only on transition
#define LEVEL_CHANGE        0       // Continuously detect pressed key

/*--------------------------------------------------------------
 * Port and Pin Definitions
 *--------------------------------------------------------------*/
#define MATRIX_KEYPAD_PORT  PORTB   // Data port connected to keypad

/* Row pins */
#define ROW1    PORTBbits.RB5
#define ROW2    PORTBbits.RB6
#define ROW3    PORTBbits.RB7

/* Column pins */
#define COL1    PORTBbits.RB1
#define COL2    PORTBbits.RB2
#define COL3    PORTBbits.RB3
#define COL4    PORTBbits.RB4

/*--------------------------------------------------------------
 * Key Mapping
 *--------------------------------------------------------------*/
#define MK_SW1  1
#define MK_SW2  2
#define MK_SW3  3
#define MK_SW4  4
#define MK_SW5  5
#define MK_SW6  6
#define MK_SW7  7
#define MK_SW8  8
#define MK_SW9  9
#define MK_SW10 10
#define MK_SW11 11
#define MK_SW12 12

#define ALL_RELEASED 0xFF    // No key pressed

/*--------------------------------------------------------------
 * Logical Values
 *--------------------------------------------------------------*/
#define HI 1
#define LO 0

/*--------------------------------------------------------------
 * Function Prototypes
 *--------------------------------------------------------------*/

/**
 * @brief Initialize the matrix keypad.
 *        Configures row pins as outputs, column pins as inputs,
 *        and enables internal pull-ups.
 */
void init_matrix_keypad(void);

/**
 * @brief Scan the keypad and return the pressed key number.
 * @return Key number (1-12) or 0xFF if no key pressed.
 */
unsigned char scan_key(void);

/**
 * @brief Read key state using the selected detection mode.
 * @param detection_type STATE_CHANGE or LEVEL_CHANGE
 * @return Detected key number or 0xFF if no key pressed.
 */
unsigned char read_switches(unsigned char detection_type);

#endif /* NEW_MATRIX_H */


