#include <xc.h>
#include "clcd.h"

/*----------------------------------------------------------
 * Function: clcd_write
 * Description: Writes a byte to the CLCD. 
 *              Can send either instruction or data depending on control_bit.
 * Parameters:
 *   - byte: the 8-bit value to write
 *   - control_bit: DATA_COMMAND or INSTRUCTION_COMMAND
 *---------------------------------------------------------*/
void clcd_write(unsigned char byte, unsigned char control_bit)
{
    CLCD_RS = control_bit;    // RS=0 for instruction, RS=1 for data
    CLCD_PORT = byte;         // Put byte on data port

    /* Generate a pulse on the Enable line to latch data */
    CLCD_EN = HI;
    CLCD_EN = LO;

    /* Set port to input to check busy flag */
    PORT_DIR = INPUT;
    CLCD_RW = HI;             // Set RW to read
    CLCD_RS = INSTRUCTION_COMMAND;

    /* Wait until the busy flag goes low */
    do
    {
        CLCD_EN = HI;
        CLCD_EN = LO;
    } while (CLCD_BUSY);

    /* Set back to write mode */
    CLCD_RW = LO;
    PORT_DIR = OUTPUT;
}

/*----------------------------------------------------------
 * Function: init_clcd
 * Description: Initializes the CLCD in 8-bit mode, 2-line display
 *---------------------------------------------------------*/
void init_clcd()
{
    TRISD = 0x00;             // Set PortD as output (data lines)
    TRISC = TRISC & 0xF8;     // Set control lines RC0-RC2 as output

    CLCD_RW = LO;             // Always write mode for initialization

    CURSOR_HOME;              // Move cursor to home position
    TWO_LINE_5x8_MATRIX_8_BIT; // 2-line display, 5x8 matrix
    DISP_ON_AND_CURSOR_OFF;   // Display ON, cursor OFF
    CLEAR_DISP_SCREEN;        // Clear display
}

/*----------------------------------------------------------
 * Function: clcd_print
 * Description: Prints a string starting at a given DDRAM address
 * Parameters:
 *   - data: pointer to string to print
 *   - addr: CLCD DDRAM address to start writing
 *---------------------------------------------------------*/
void clcd_print(const unsigned char *data, unsigned char addr)
{
    clcd_write(addr, INSTRUCTION_COMMAND); // Set cursor position
    while (*data != '\0')
    {
        clcd_write(*data++, DATA_COMMAND); // Write each character
    }
}

/*----------------------------------------------------------
 * Function: clcd_putch
 * Description: Prints a single character at a specified DDRAM address
 * Parameters:
 *   - data: character to print
 *   - addr: CLCD DDRAM address
 *---------------------------------------------------------*/
void clcd_putch(const unsigned char data, unsigned char addr)
{
    clcd_write(addr, INSTRUCTION_COMMAND); // Set cursor position
    clcd_write(data, DATA_COMMAND);        // Write the character
}

