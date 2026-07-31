#ifndef MATRIX_H
#define MATRIX_H

#include <xc.h>

/*====================================================================
 * File Name    : MATRIX.h
 * Description  : Header file for 3x4 matrix keypad interface.
 *                Provides row/column pin definitions, key mapping,
 *                and function prototypes for initialization and scanning.
 * Target MCU   : PIC Microcontroller (XC8 compiler)
 *====================================================================*/

/*--------------------------------------------------------------
 * Matrix Keypad Dimensions
 *--------------------------------------------------------------*/
#define MAX_ROW     4
#define MAX_COL     3

/*--------------------------------------------------------------
 * Key Detection Modes
 *--------------------------------------------------------------*/
#define STATE_CHANGE    1   // Detect key press only on transition (edge)
#define LEVEL_CHANGE    0   // Continuous detection of key press

/*--------------------------------------------------------------
 * Port and Pin Definitions
 *--------------------------------------------------------------*/
#define MATRIX_KEYPAD_PORT    PORTB

/* Rows as output */
#define ROW3    PORTBbits.RB7
#define ROW2    PORTBbits.RB6
#define ROW1    PORTBbits.RB5

/* Columns as input */
#define COL4    PORTBbits.RB4
#define COL3    PORTBbits.RB3
#define COL2    PORTBbits.RB2
#define COL1    PORTBbits.RB1

/*--------------------------------------------------------------
 * Key Mapping (1–12)
 *--------------------------------------------------------------*/
#define MK_SW1   1
#define MK_SW2   2
#define MK_SW3   3
#define MK_SW4   4
#define MK_SW5   5
#define MK_SW6   6
#define MK_SW7   7
#define MK_SW8   8
#define MK_SW9   9
#define MK_SW10  10
#define MK_SW11  11
#define MK_SW12  12

#define ALL_RELEASED    0xFF  // No key pressed

/*--------------------------------------------------------------
 * Logic Level Definitions
 *--------------------------------------------------------------*/
#define HI  1
#define LO  0

/*--------------------------------------------------------------
 * Function Prototypes
 *--------------------------------------------------------------*/

/**
 * @brief Initialize the 3x4 matrix keypad.
 *        Configures row pins as outputs, column pins as inputs, 
 *        and enables pull-ups on the column inputs.
 */
void init_matrix_keypad(void);

/**
 * @brief Scan the matrix keypad and return pressed key.
 * @return Key number (1–12) or 0xFF if no key pressed.
 */
unsigned char scan_key(void);

/**
 * @brief Read the keypad with optional detection mode.
 * @param detection_type LEVEL_CHANGE or STATE_CHANGE
 * @return Key number (1–12) or 0xFF if no key pressed.
 */
unsigned char read_switches(unsigned char detection_type);

#endif /* MATRIX_H */


