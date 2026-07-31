#ifndef CLCD_H
#define	CLCD_H

/*----------------- CLCD Port Definitions -----------------*/
#define CLCD_PORT           PORTD   // 8-bit data port for CLCD
#define CLCD_EN             RC2     // Enable pin
#define CLCD_RS             RC1     // Register select: 0=Instruction, 1=Data
#define CLCD_RW             RC0     // Read/Write: 0=Write, 1=Read
#define CLCD_BUSY           RD7     // Busy flag pin (D7)
#define PORT_DIR            TRISD7  // Direction register for busy flag (input)

/*----------------- Logic Level Definitions -----------------*/
#define HI                  1
#define LO                  0

#define INPUT               0xFF    // Port direction input
#define OUTPUT              0x00    // Port direction output

/*----------------- CLCD Command/Mode -----------------*/
#define DATA_COMMAND        1       // RS = 1 for data
#define INSTRUCTION_COMMAND 0       // RS = 0 for instruction

/*----------------- Line Addressing -----------------*/
#define LINE1(x)            (0x80 + (x))  // DDRAM address for line 1
#define LINE2(x)            (0xC0 + (x))  // DDRAM address for line 2

/*----------------- Predefined Commands -----------------*/
#define TWO_LINE_5x8_MATRIX_8_BIT   clcd_write(0x38, INSTRUCTION_COMMAND)  // 8-bit, 2-line display
#define CLEAR_DISP_SCREEN           clcd_write(0x01, INSTRUCTION_COMMAND)  // Clear display
#define CURSOR_HOME                 clcd_write(0x02, INSTRUCTION_COMMAND)  // Cursor home
#define DISP_ON_AND_CURSOR_OFF      clcd_write(0x0C, INSTRUCTION_COMMAND)  // Display ON, Cursor OFF

/*----------------- Function Prototypes -----------------*/
void init_clcd(void);                                           // Initialize CLCD
void clcd_print(const unsigned char *data, unsigned char addr); // Print string at given DDRAM address
void clcd_putch(const unsigned char data, unsigned char addr);  // Print single character at given DDRAM address
void clcd_write(unsigned char bit_values, unsigned char control_bit); // Low-level write to CLCD

#endif	/* CLCD_H */


