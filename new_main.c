/*
name:RAJAT RAMESH NAIK
batch :25012_052
project:automotive can dashboard
*/

#include <xc.h>
#include "new_clcd.h"
#include "new_matrix.h"
#include "new_adc.h"
#include "can.h"
#include "ecu1_sensor.h"
#include "msg_id.h"

/*====================================================================
 * Global Variables
 *====================================================================*/

/* Gear index and lookup table for gear events */
int index = 0;
char event[9][3] = {"ON", "GN", "G1", "G2", "G3", "G4", "G5", "GR"};

/* CAN message IDs and data lengths */
unsigned int msg_id = 0, len = 0, gear_id = 0;

/* Buffers for CAN data transmission */
char speed_data[5];
char gear_data[5];

/*====================================================================
 * Function : init_config
 * Purpose  : Initialize all peripherals for ECU1
 *====================================================================*/
void init_config(void)
{
    /* Initialize 4x3/4x4 matrix keypad */
    init_matrix_keypad();

    /* Initialize ADC module for speed sensor input */
    init_adc();

    /* Initialize CAN module for message transmission */
    init_can();

    /* Initialize CLCD (optional, currently commented) */
    // init_clcd();
    
    /* Optional startup messages on CLCD */
    // clcd_print("SPEED    ", LINE1(0));
    // clcd_print("GEAR", LINE1(9));
}

/*====================================================================
 * Function : main
 * Purpose  : Main ECU1 loop for reading sensors and transmitting data
 *====================================================================*/
void main(void)
{
    /* Initialize all modules and peripherals */
    init_config();
  
    unsigned short adc_reg_val;
    unsigned char ch;
    
    /* Infinite loop for sensor reading and CAN transmission */
    while(1)
    {
        /*----------------------------------------------------------
         * Read vehicle speed from ADC and transmit via CAN
         *----------------------------------------------------------*/
        get_speed();

        /* Optional: Receive speed data from CAN bus */
        // can_receive(&msg_id, speed_data, &len);
        // speed_data[2] = '\0';
        // if (SPEED_MSG_ID == msg_id) {
        //     clcd_print(speed_data, LINE2(1));
        // }

        /*----------------------------------------------------------
         * Read gear position from matrix keypad and transmit via CAN
         *----------------------------------------------------------*/
        get_gear_pos();

        /* Optional: Receive gear data from CAN bus */
        // can_receive(&gear_id, gear_data, &len);
        // gear_data[2] = '\0';
        // if (GEAR_MSG_ID == gear_id) {
        //     clcd_print(gear_data, LINE2(10));
        // }
    }
}

