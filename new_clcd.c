#include <xc.h>
#include "new_clcd.h"

/*====================================================================
 * Function: clcd_write
 * Description: Writes a byte to the CLCD. Can be command or data.
 * Parameters:
 *   - byte: data/command to write
 *   - control_bit: DATA_COMMAND (1) or INSTRUCTION_COMMAND (0)
 *====================================================================*/
void clcd_write(unsigned char byte, unsigned char control_bit)
{
    CLCD_RS = control_bit;  // Select instruction/data register
    CLCD_PORT = byte;       // Place byte on CLCD data lines

    /* Pulse the enable pin (EN) to latch data */
    CLCD_EN = HI;
    CLCD_EN = LO;

    /* Set port to input to read busy flag */
    PORT_DIR = INPUT;
    CLCD_RW = HI;           // Set read mode
    CLCD_RS = INSTRUCTION_COMMAND;

    /* Wait until busy flag clears */
    do
    {
        CLCD_EN = HI;
        CLCD_EN = LO;
    } while (CLCD_BUSY);

    /* Return port to output mode */
    CLCD_RW = LO;
    PORT_DIR = OUTPUT;
}

/*====================================================================
 * Function: init_clcd
 * Description: Initializes the CLCD module for 8-bit 2-line display.
 *====================================================================*/
void init_clcd()
{
    /* Configure data port (PORTD) as output */
    TRISD = 0x00;

    /* Configure control port (RC0-RC2) as output */
    TRISC = TRISC & 0xF8;

    CLCD_RW = LO;  // Set write mode

    /* Startup delay for CLCD controller */
    __delay_ms(30);

    /* Startup sequence for 8-bit mode */
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND);
    __delay_us(4100);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND);
    __delay_us(100);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND);
    __delay_us(1);

    /* CLCD functional commands */
    CURSOR_HOME;                   // Move cursor to home
    __delay_us(100);
    TWO_LINE_5x8_MATRIX_8_BIT;     // Configure 2 lines, 5x8 font
    __delay_us(100);
    CLEAR_DISP_SCREEN;             // Clear display
    __delay_us(500);
    DISP_ON_AND_CURSOR_OFF;        // Display ON, cursor OFF
    __delay_us(100);
}

/*====================================================================
 * Function: clcd_print
 * Description: Prints a null-terminated string at a given address.
 * Parameters:
 *   - data: pointer to string to display
 *   - addr: CLCD DDRAM address to start printing
 *====================================================================*/
void clcd_print(const unsigned char *data, unsigned char addr)
{
    clcd_write(addr, INSTRUCTION_COMMAND);  // Set DDRAM address
    while (*data != '\0')
    {
        clcd_write(*data++, DATA_COMMAND); // Write characters sequentially
    }
}

/*====================================================================
 * Function: clcd_putch
 * Description: Prints a single character at a given address.
 * Parameters:
 *   - data: character to display
 *   - addr: CLCD DDRAM address to write character
 *====================================================================*/
void clcd_putch(const unsigned char data, unsigned char addr)
{
    clcd_write(addr, INSTRUCTION_COMMAND); // Set DDRAM address
    clcd_write(data, DATA_COMMAND);        // Write single character
}

