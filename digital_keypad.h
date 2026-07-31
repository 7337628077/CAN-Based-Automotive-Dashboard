#ifndef DIGITAL_KEYPAD_H
#define DIGITAL_KEYPAD_H

#include <xc.h>

/*====================================================================
 * File Name    : digital_keypad.h
 * Description  : Header file for digital keypad interface.
 *                Provides definitions for keypad input pins, 
 *                key states, and function prototypes for initialization
 *                and key reading.
 * Target MCU   : PIC Microcontroller (XC8 compiler)
 *====================================================================*/

/*--------------------------------------------------------------
 * Key Detection Modes
 *--------------------------------------------------------------*/
#define LEVEL           0   // Continuous detection of key press
#define STATE_CHANGE    1   // Detect key press only on transition

/*--------------------------------------------------------------
 * Port Configuration
 *--------------------------------------------------------------*/
#define KEY_PORT        PORTC   // Port connected to the keypad
#define INPUT_PINS      0x0F    // Mask for keypad input pins (lower 4 bits)

/*--------------------------------------------------------------
 * Key Values / Switch Mapping
 *--------------------------------------------------------------*/
#define SWITCH1         0x0E
#define SWITCH2         0x0D
#define SWITCH3         0x0B
#define SWITCH4         0x07
#define ALL_RELEASED    0x0F    // No key pressed

/*--------------------------------------------------------------
 * Function Prototypes
 *--------------------------------------------------------------*/

/**
 * @brief Initialize the digital keypad.
 * 
 * Configures the keypad input pins as inputs by setting the
 * corresponding TRISC bits.
 */
void init_digital_keypad(void);

/**
 * @brief Read the current state of the digital keypad.
 * 
 * @param detection_type LEVEL or STATE_CHANGE
 * @return Key press value (masked with INPUT_PINS) or 0xFF if no key pressed.
 */
unsigned char read_digital_keypad(unsigned char detection_type);

#endif /* DIGITAL_KEYPAD_H */


