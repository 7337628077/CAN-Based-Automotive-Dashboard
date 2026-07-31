#ifndef NEW_CLCD_H
#define NEW_CLCD_H

#include <xc.h>

/*====================================================================
 * CLCD Data and Control Pins
 *====================================================================*/
#define CLCD_PORT       PORTD      // 8-bit data port for CLCD
#define CLCD_EN         RC2        // Enable pin
#define CLCD_RS         RC1        // Register select pin (0: instruction, 1: data)
#define CLCD_RW         RC0        // Read/Write pin (0: write, 1: read)
#define CLCD_BUSY       RD7        // Busy flag (read when port set to input)
#define PORT_DIR        TRISD7     // Direction control for busy flag reading

/*====================================================================
 * General Macros
 *====================================================================*/
#define HI              1
#define LO              0

#define INPUT           0xFF       // Set port as input
#define OUTPUT          0x00       // Set port as output

/* Command/Data selection */
#define DATA_COMMAND        1
#define INSTRUCTION_COMMAND 0

/* Crystal frequency for delay macros */
#define _XTAL_FREQ          20000000UL

/* Line addressing macros */
#define LINE1(x)            (0x80 + (x))   // First line, position x
#define LINE2(x)            (0xC0 + (x))   // Second line, position x

/*====================================================================
 * CLCD Functional Macros
 *====================================================================*/
#define TWO_LINE_5x8_MATRIX_8_BIT    clcd_write(0x38, INSTRUCTION_COMMAND)  // 2 lines, 5x8 font
#define CLEAR_DISP_SCREEN             clcd_write(0x01, INSTRUCTION_COMMAND)  // Clear display
#define CURSOR_HOME                   clcd_write(0x02, INSTRUCTION_COMMAND)  // Move cursor home
#define DISP_ON_AND_CURSOR_OFF        clcd_write(0x0C, INSTRUCTION_COMMAND)  // Display ON, cursor OFF
#define EIGHT_BIT_MODE                0x33                                   // Initial 8-bit setup command

/*====================================================================
 * Function Prototypes
 *====================================================================*/

/**
 * @brief Initialize the CLCD module (8-bit, 2-line display)
 */
void init_clcd(void);

/**
 * @brief Write a byte to CLCD (command or data)
 * @param bit_values Byte to write
 * @param control_bit DATA_COMMAND (1) or INSTRUCTION_COMMAND (0)
 */
void clcd_write(unsigned char bit_values, unsigned char control_bit);

/**
 * @brief Print a null-terminated string at a specific DDRAM address
 * @param data Pointer to string
 * @param addr DDRAM address to start printing
 */
void clcd_print(const unsigned char *data, unsigned char addr);

/**
 * @brief Print a single character at a specific DDRAM address
 * @param data Character to display
 * @param addr DDRAM address to write character
 */
void clcd_putch(const unsigned char data, unsigned char addr);

#endif  /* NEW_CLCD_H */


