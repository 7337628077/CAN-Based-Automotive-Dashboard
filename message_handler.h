#ifndef MESSAGE_HANDLER_H
#define	MESSAGE_HANDLER_H

#include <stdint.h>  // Include standard integer types

// -------------------- LED STATES --------------------
#define LED_OFF 0    // LED is turned off
#define LED_ON 1     // LED is turned on

// -------------------- INDICATOR MACROS --------------------
// Macros to control indicator LEDs using PORTB bits
#define RIGHT_IND_ON()  (PORTB = PORTB | 0xC0)   // Turn ON right indicator (RB6 & RB7)
#define RIGHT_IND_OFF() (PORTB = PORTB & ~0xC0)  // Turn OFF right indicator
#define LEFT_IND_ON()   (PORTB = PORTB | 0x03)   // Turn ON left indicator (RB0 & RB1)
#define LEFT_IND_OFF()  (PORTB = PORTB & ~0x03)  // Turn OFF left indicator

// -------------------- EXTERNAL VARIABLES --------------------
extern volatile unsigned char led_state, status; // Global variables to track LED status and indicator state

// -------------------- ENUMERATION --------------------
typedef enum {
    e_ind_off,    // No indicator active
    e_ind_left,   // Left indicator active
    e_ind_right   // Right indicator active
} IndicatorStatus;

// -------------------- FUNCTION PROTOTYPES --------------------
/*
 * process_canbus_data:
 *      Reads incoming CAN messages, identifies message type, 
 *      and calls the respective handler function.
 *      Also manages LED blinking based on indicator flags.
 */
void process_canbus_data();

/*
 * handle_speed_data:
 *      Processes speed data received via CAN and updates display.
 */
void handle_speed_data(uint8_t *data, uint8_t len);

/*
 * handle_gear_data:
 *      Processes gear data received via CAN and updates display.
 */
void handle_gear_data(uint8_t *data, uint8_t len);

/*
 * handle_rpm_data:
 *      Processes RPM data received via CAN and updates display.
 */
void handle_rpm_data(uint8_t *data, uint8_t len);

/*
 * handle_engine_temp_data:
 *      Processes engine temperature data received via CAN.
 */
void handle_engine_temp_data(uint8_t *data, uint8_t len);

/*
 * handle_indicator_data:
 *      Processes indicator status received via CAN and updates LEDs.
 */
void handle_indicator_data(uint8_t *data, uint8_t len);

#endif	/* MESSAGE_HANDLER_H */


