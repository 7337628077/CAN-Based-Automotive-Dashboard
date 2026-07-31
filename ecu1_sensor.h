#ifndef ECU1_SENSOR_H
#define	ECU1_SENSOR_H

#include <stdint.h>
#include <xc.h>

/*==============================================================
 * File : ecu1_sensor.h
 * Purpose : Header file for ECU1 Sensor Module
 * Description :
 *     Contains constants, macros, and function declarations
 *     for reading vehicle speed and gear position sensors,
 *     and transmitting this data over the CAN network.
 *==============================================================*/

/*--------------------------------------------------------------
 * Configuration Constants
 *--------------------------------------------------------------*/

/* Maximum gear value (for manual transmission simulation) */
#define MAX_GEAR               6

/* ADC channel used for reading the speed sensor signal */
#define SPEED_ADC_CHANNEL      0x04   // Corresponds to ADC Channel 4 input

/*--------------------------------------------------------------
 * Key / Switch Definitions
 *--------------------------------------------------------------*/
/* These macros link logical switch names to actual hardware inputs.
 * The switches are used for gear control and collision detection.
 */
#define GEAR_UP                SWITCH1   // Increment gear (Next gear)
#define GEAR_DOWN              SWITCH2   // Decrement gear (Previous gear)


/*--------------------------------------------------------------
 * Function Prototypes
 *--------------------------------------------------------------*/

/**
 * @brief Reads vehicle speed from ADC and transmits it over CAN.
 * @return uint16_t - The measured speed value (in approximate km/h).
 */
uint16_t get_speed(void);

/**
 * @brief Reads gear position input from matrix keypad and transmits it over CAN.
 * @return unsigned char - Current gear index or identifier.
 */
unsigned char get_gear_pos(void);

#endif	/* ECU1_SENSOR_H */


