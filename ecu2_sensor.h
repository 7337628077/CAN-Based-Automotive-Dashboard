#ifndef ECU2_SENSOR_H
#define ECU2_SENSOR_H

#include <stdint.h>
#include "digital_keypad.h"
#include <xc.h>

/*====================================================================
 * File Name    : ecu2_sensor.h
 * Description  : Header file for ECU2 sensor module.
 *                Provides RPM, engine temperature, and indicator
 *                switch interface.
 * Target MCU   : PIC Microcontroller (XC8 compiler)
 *====================================================================*/

/*--------------------------------------------------------------
 * ADC Channels
 *--------------------------------------------------------------*/
#define RPM_ADC_CHANNEL         0x04
#define ENG_TEMP_ADC_CHANNEL    0x06

/*--------------------------------------------------------------
 * LED / Indicator Macros
 *--------------------------------------------------------------*/
#define LED_OFF     0
#define LED_ON      1

/* Turn ON/OFF right indicator LEDs (RB6 & RB7) */
#define RIGHT_IND_ON()   (PORTB = PORTB | 0xC0)
#define RIGHT_IND_OFF()  (PORTB = PORTB & ~0xC0)

/* Turn ON/OFF left indicator LEDs (RB0 & RB1) */
#define LEFT_IND_ON()    (PORTB = PORTB | 0x03)
#define LEFT_IND_OFF()   (PORTB = PORTB & ~0x03)

/*--------------------------------------------------------------
 * Indicator Status Enum
 *--------------------------------------------------------------*/
typedef enum {
    e_ind_off,      // No indicator active
    e_ind_left,     // Left indicator active
    e_ind_right     // Right indicator active
} IndicatorStatus;

/*--------------------------------------------------------------
 * External Variables
 *--------------------------------------------------------------*/
extern volatile IndicatorStatus prev_ind_status;   // Previous indicator status
extern volatile IndicatorStatus cur_ind_status;    // Current indicator status
extern volatile unsigned char led_state;           // LED state flag

/*--------------------------------------------------------------
 * Function Prototypes
 *--------------------------------------------------------------*/

/**
 * @brief Read RPM from the sensor, convert, and transmit via CAN.
 * @return 16-bit RPM value
 */
uint16_t get_rpm();

/**
 * @brief Read engine temperature from the sensor, convert, and transmit via CAN.
 * @return 16-bit temperature value
 */
uint16_t get_engine_temp();

/**
 * @brief Process the indicator switch input and transmit indicator status via CAN.
 * @return Current indicator status as IndicatorStatus enum
 */
IndicatorStatus process_indicator();

#endif /* ECU2_SENSOR_H */


