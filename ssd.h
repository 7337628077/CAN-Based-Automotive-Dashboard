#ifndef SSD_H
#define SSD_H

#include <xc.h>

/* Maximum number of seven-segment displays (SSD) */
#define MAX_SSD_CNT         4

/* Logical levels for pins */
#define HIGH                1
#define LOW                 0

/* Ports used for SSD data and control */
#define SSD_DATA_PORT       PORTD      // Data lines connected to SSD segments
#define SSD_CNT_PORT        PORTA      // Control lines to enable individual SSDs

/* Common cathode SSD segment values (to display digits and symbols) */
#define ZERO                0xE7
#define ONE                 0x21
#define TWO                 0xCB
#define THREE               0x6B
#define FOUR                0x2D
#define FIVE                0x6E
#define SIX                 0xEE
#define SEVEN               0x23
#define EIGHT               0xEF
#define NINE                0x6F
#define DOT                 0x10      // Decimal point
#define BLANK               0x00      // All segments off
#define M_ONE               0x9D      // Minus one symbol
#define MINUS               0x40      // Minus symbol

/* Function Prototypes */

/* Initialize SSD control lines and data ports */
void init_ssd_control(void);

/* Display data on multiple SSDs in a multiplexed fashion */
void display(unsigned char data[]);

#endif /* SSD_H */



