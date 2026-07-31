#include <xc.h>
#include "adc.h"
#include "ssd.h"
#include "msg_id.h"
#include "new_can.h"
#include "digital_keypad.h"
#include "ecu2_sensor.h"
//#include "new_clcd.h"
//#include "MATRIX.h"

/*====================================================================
 * Keypad detection mode constants
 * LEVEL_CHANGE: read current key level
 * STATE_CHANGE: detect edge (press event)
 *====================================================================*/
#define LEVEL_CHANGE 1       
#define STATE_CHANGE 0       

/* Key switch definitions (digital keypad) */
#define SWITCH_1   0x0E
#define SWITCH_2   0x0D   
#define SWITCH_3   0x0B

/* Function prototype for timer0 initialization */
void init_timer0(void);

/*====================================================================
 * Global Variables
 *====================================================================*/
int sec_state = 0;             // Timer0 state toggle variable
int rpm_id = 0, len = 0, indicator_id = 0; // CAN message IDs and length
static unsigned char rpm_data[5];          // RPM data to transmit/receive
char indicator_data[5];                     // Indicator data
int flag = 0;                               // Indicator flag (1:left, 2:off, 3:right)
unsigned long int delay = 0;               // General delay counter

/* Seven segment display variables */
static unsigned char ssd[MAX_SSD_CNT];
static unsigned char digit[] = {ZERO, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, MINUS, MINUS};

/*====================================================================
 * Initialization function
 *====================================================================*/
void init_config(void)
{
    /* Configure RB7 as input, rest as output initially low */
    TRISB = TRISB | 0x80;   // RB7 input for future use
    PORTB = 0x00;

    /* Configure analog/digital pins */
    ADCON1 = 0x0F;          // All pins digital by default

    /* Initialize peripherals */
    //init_matrix_keypad();  // Optional matrix keypad init
    //init_ssd_control();    // Optional SSD init
    init_adc();              // Initialize ADC module
    init_digital_keypad();   // Initialize simple digital keypad
    init_can();              // Initialize CAN module
    init_timer0();           // Initialize Timer0
    //init_clcd();           // Optional CLCD initialization

    //RB0 = 1;               // Example test output
}

/*====================================================================
 * Main loop
 *====================================================================*/
void main(void) 
{
    init_config(); // Initialize all peripherals

    while (1) 
    {
        /*--------------------------
         * RPM Sensor handling
         *--------------------------*/
        get_rpm(); // Read ADC, convert to RPM, and transmit via CAN

        // Uncomment to receive RPM data via CAN and display on SSD
        /*
        can_receive(&rpm_id, rpm_data, &len);
        rpm_data[4] = '\0';
        if (RPM_MSG_ID == rpm_id) {
            display(rpm_data);
        }
        */

        /*--------------------------
         * Indicator handling
         *--------------------------*/
        process_indicator(); // Read keypad for indicator switch, transmit via CAN

        // Uncomment to receive indicator status via CAN
        /*
        can_receive(&indicator_id, indicator_data, &len);
        if (INDICATOR_MSG_ID == indicator_id) {
            if(indicator_data[0] == '1') flag = 1;   // Left indicator
            else if(indicator_data[0] == '2') flag = 2; // All off
            else if(indicator_data[0] == '3') flag = 3; // Right indicator
        }

        // Blink indicators based on Timer0 state
        if (sec_state) {
            if (flag == 1) { LEFT_IND_ON(); RIGHT_IND_OFF(); }
            else if (flag == 2) { LEFT_IND_OFF(); RIGHT_IND_OFF(); }
            else if (flag == 3) { LEFT_IND_OFF(); RIGHT_IND_ON(); }
        } else {
            if (flag == 1) LEFT_IND_OFF();
            else if (flag == 3) RIGHT_IND_OFF();
        }
        */
    }
}



