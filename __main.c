#include <xc.h>
#include <stdint.h>
#include "can.h"
#include "clcd.h"
#include "msg_id.h"
#include "message_handler.h"

// Function prototype for Timer0 initialization
void init_timer0(void);

/* Initialize onboard LEDs and CAN pins */
static void init_leds() {
    TRISB = 0x08; // RB2 (CAN TX) -> output, RB3 (CAN RX) -> input, other pins as outputs
    PORTB = 0x00; // Turn off all LEDs initially
}

/* Initialize peripherals and modules */
static void init_config(void) {
    init_clcd();   // Initialize character LCD
    init_can();    // Initialize CAN bus module
    init_leds();   // Initialize LEDs

    // Enable Peripheral and Global interrupts
    PEIE = 1;
    GIE = 1;

    init_timer0(); // Initialize Timer0 for periodic tasks

    // Display column headers on the CLCD
    clcd_print("SPD GR RPM  IND", LINE1(0));
}

void main(void) {
    // Initialize all peripherals and configuration
    init_config();

    /* Main ECU1 loop */
    while (1) {
        // Continuously read CAN Bus messages and handle them
        process_canbus_data();

        // Optional: small delay to reduce CPU usage and allow other tasks
        // __delay_ms(10);
    }

    // Note: main never returns in embedded applications
    return;
}

