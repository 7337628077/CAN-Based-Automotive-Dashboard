#include <xc.h>
#include "ecu1_sensor.h"
#include "can.h"
#include "msg_id.h"
#include "new_adc.h"
#include "new_matrix.h"
#include "new_clcd.h"

/*==============================================================
 * File : ecu1_sensor.c
 * Purpose : Implements sensor data reading (Speed & Gear position)
 *            for ECU1 and transmits over CAN bus.
 *==============================================================*/

/*--------------------------------------------------------------
 * Global Variables
 *--------------------------------------------------------------*/

/* Data buffer used to store and send speed values as ASCII */
char data[5];

/* Index used to track current gear position */
int index = 0;

/* Lookup table of gear events for CAN transmission */
char event[9][3] = {"ON", "GN", "G1", "G2", "G3", "G4", "G5", "GR"};

/* Flag used to handle reverse gear and reset logic */
int flag = 0;

/*--------------------------------------------------------------
 * Function: get_speed
 * Purpose : Reads analog speed sensor data via ADC channel,
 *           converts to readable value, and transmits it via CAN.
 *--------------------------------------------------------------*/
uint16_t get_speed()
{
    /* Read analog speed sensor value from ADC channel 4 */
    int speed = read_adc(CHANNEL4) / 10.33;  // Convert ADC value to approximate speed

    /* Convert integer speed value to ASCII characters for transmission */
    data[0] = (speed / 10) + '0';  // Tens place
    data[1] = (speed % 10) + '0';  // Ones place
    data[2] = '\0';                // Null terminator for safety

    /* Transmit speed data via CAN bus using predefined message ID */
    can_transmit(SPEED_MSG_ID, data, 2);

    /* Small delay to ensure stable CAN transmission */
    __delay_ms(100);
}

/*--------------------------------------------------------------
 * Function: get_gear_pos
 * Purpose : Reads matrix keypad input to determine current gear
 *           position and transmits the gear status over CAN bus.
 *--------------------------------------------------------------*/
unsigned char get_gear_pos()
{
    unsigned char key;      // Variable to store detected key
	static unsigned int i;   // Optional counter (not used actively)

	/* Read matrix keypad state for any key press */
	key = read_switches(STATE_CHANGE);
    
    /* If a valid key is pressed */
	if (key != ALL_RELEASED)
	{
        /*------------------------------------------------------
         * MK_SW1 : Increment gear (next gear)
         *------------------------------------------------------*/
		if (key == MK_SW1)
        {
            index++;

            /* If flag is set (reverse gear active), reset logic */
            if (flag)
            {
                if (index >= 8)
                    index = 1;  // Wrap around to gear 1
                flag = 0;
            }

            /* Restrict upper limit of index (max gear = 7) */
            if (index >= 8)
                index = 7;
        }

        /*------------------------------------------------------
         * MK_SW2 : Decrement gear (previous gear)
         *------------------------------------------------------*/
        else if (key == MK_SW2)
        {
            index--;

            /* Handle reverse-to-forward transition */
            if (flag)
            {
                if (index >= 8)
                    index = 1;
                flag = 0;
            }

            /* Restrict lower limit of index (min = 0) */
            if (index <= 0)
                index = 0;
        }

        /*------------------------------------------------------
         * MK_SW3 : Set Reverse Gear
         *------------------------------------------------------*/
        else if (key == MK_SW3)
        {
            index = 8;  // Set to 'GR' (Reverse gear)
            flag = 1;   // Set reverse flag
        }
	}
   
    /* Transmit current gear event string via CAN bus */
    can_transmit(GEAR_MSG_ID, event[index], 2);

    /* Small delay to ensure CAN transmission stability */
    __delay_ms(80);
}

