#include "ecu2_sensor.h"
#include "adc.h"
#include "new_can.h"
#include "msg_id.h"
#include "ssd.h"
#include "new_clcd.h"
//#include "MATRIX.h"

/*====================================================================
 * Switch Definitions
 *====================================================================*/
#define SWITCH_1       0x0E
#define SWITCH_2       0x0D   
#define SWITCH_3       0x0B

/* Key detection modes */
#define LEVEL_CHANGE   1       // Read the current level/state of keys
#define STATE_CHANGE   0       // Detect edge transitions (state change)

/*====================================================================
 * Global Variables
 *====================================================================*/
static unsigned char ssd[MAX_SSD_CNT];         // SSD display buffer
static unsigned char digit[] = {ZERO, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, MINUS, MINUS};
static unsigned char data[5];                  // Buffer for sensor data
char __flag[2];                                // Indicator flag buffer
unsigned int wait = 0, wait1 = 0;             // Optional software delay counters

/*====================================================================
 * Function : get_rpm
 * Purpose  : Read RPM from ADC and transmit via CAN
 * Description :
 *     - Reads the RPM sensor voltage from ADC channel
 *     - Converts ADC value to RPM
 *     - Formats RPM as ASCII string
 *     - Transmits RPM over CAN bus
 *====================================================================*/
uint16_t get_rpm()
{
    /* Read ADC value and scale */
    unsigned int adc_value = read_adc(RPM_ADC_CHANNEL) / 10.23;

    /* Convert ADC reading to RPM (example formula) */
    int rpm = adc_value * 60;

    /* Convert RPM to ASCII string */
    data[0] = (rpm / 1000) + '0';
    data[1] = ((rpm / 100) % 10) + '0';
    data[2] = ((rpm / 10) % 10) + '0';
    data[3] = (rpm % 10) + '0';
    data[4] = '\0';

    /* Optional: display on CLCD or SSD */
    // clcd_print(data, LINE2(0));
    // display(data);

    /* Transmit RPM over CAN */
    can_transmit(RPM_MSG_ID, data, 4);

    __delay_us(100);
}

/*====================================================================
 * Function : get_engine_temp
 * Purpose  : Read engine temperature (currently placeholder)
 * Description :
 *     - Reads temperature sensor from ADC
 *     - Converts ADC value to temperature
 *     - Formats and transmits via CAN
 *====================================================================*/
uint16_t get_engine_temp()
{
    // Implement engine temperature function
}

/*====================================================================
 * Function : process_indicator
 * Purpose  : Read indicator switch inputs and transmit via CAN
 * Description :
 *     - Reads digital keypad for indicator switches
 *     - Maps pressed switch to corresponding flag
 *     - Transmits flag over CAN bus
 *====================================================================*/
IndicatorStatus process_indicator()
{
    /* Read the key press (state-change detection) */
    unsigned char key = read_digital_keypad(STATE_CHANGE);
    // unsigned char key = read_switches(STATE_CHANGE);

    /* Map key to indicator flag */
    if (key == SWITCH_1)
    {
        __flag[0] = '1';
        __flag[1] = '\0';
    }
    else if (key == SWITCH_3)
    {
        __flag[0] = '3';
        __flag[1] = '\0';
    }
    else if (key == SWITCH_2)
    {
        __flag[0] = '2';
        __flag[1] = '\0';
    }

    /* Transmit indicator status over CAN */
    can_transmit(INDICATOR_MSG_ID, __flag, 1);

    __delay_us(80);
}

