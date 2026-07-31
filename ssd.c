#include <xc.h>
#include "ssd.h"

/*====================================================================
 * Function: init_ssd_control
 * Description: Initializes the SSD ports and control lines.
 *====================================================================*/
void init_ssd_control(void)
{
    /* Set PORTD as output for SSD data lines (D0-D7) */
    TRISD = 0x00;

    /* Set lower nibble of PORTA (RA0-RA3) as output for SSD enable lines */
    TRISA = TRISA & 0xF0;

    /* Initially turn OFF all SSDs */
    SSD_CNT_PORT = SSD_CNT_PORT & 0xF0;
}

/*====================================================================
 * Function: display
 * Description: Displays the data array on multiple SSDs using 
 *              multiplexing technique.
 * Parameters:
 *   data[] - array containing encoded values to display
 *====================================================================*/
void display(unsigned char data[])
{
    unsigned int wait;
    unsigned char digit;

    for (digit = 0; digit < MAX_SSD_CNT; digit++)
    {
        /* Send data to SSD data port */
        SSD_DATA_PORT = data[digit];

        /* Activate the current SSD by setting the corresponding enable line */
        SSD_CNT_PORT = (SSD_CNT_PORT & 0xF0) | (0x01 << digit);

        /* Small delay for visual persistence (~multiplexing time) */
        for (wait = 100; wait--; );
    }
}

