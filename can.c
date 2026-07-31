/* File for CAN configuration, message ID setup, and data transmission/reception */
#include <xc.h>
#include "can.h"
#include "clcd.h"

/* CAN operation mode values */
typedef enum _CanOpMode {
    e_can_op_mode_normal = 0x00,  // Normal operation mode
    e_can_op_mode_loop   = 0x40,  // Loopback mode (for testing)
    e_can_op_mode_config = 0x80   // Configuration mode
} CanOpMode;

/* Initialize the CAN module */
void init_can(void) {
    /* Configure CAN pins */
    TRISB2 = 0;  // RB2 as CAN TX (output)
    TRISB3 = 1;  // RB3 as CAN RX (input)

    /* Enter configuration mode */
    CAN_SET_OPERATION_MODE_NO_WAIT(e_can_op_mode_config);

    /* Wait until CAN module enters configuration mode */
    while (CANSTAT != 0x80);

    /* Set ECAN mode register for mode 0 operation */
    ECANCON = 0x00;

    /* Configure CAN bit timing for 8MHz oscillator */
    BRGCON1 = 0xE1; // SJW=4, TQ, BRP=4
    BRGCON2 = 0x1B; // SEG2PHTS=1, PS1=4TQ, Propagation=4TQ
    BRGCON3 = 0x03; // PS2=4TQ

    /* Enable CAN filters (filter 0 only in this example) */
    RXFCON0 = 0x00;

    /* Enter normal operation mode */
    CAN_SET_OPERATION_MODE_NO_WAIT(e_can_op_mode_normal);

    /* Configure receive buffer 0 for standard receive mode */
    RXB0CON = 0x00;
    RXB0CONbits.RXM0 = 1;
    RXB0CONbits.RXM1 = 1;
}

/* Extract standard message ID from RXB0 registers */
static uint16_t get_msg_id_std(void) {
    uint16_t id = 0;
    id = ((RXB0SIDL >> 5) & 0x7) | (RXB0SIDH << 3);
    return id;
}

/* Set standard message ID into TXB0 registers */
static void set_msg_id_std(unsigned int id) {
    TXB0SIDL = (id & 0x7) << 5;
    TXB0SIDH = (id >> 3);
}

/* Data transmission function (currently commented out) */
/*
void can_transmit(uint16_t msg_id, const uint8_t *data, uint8_t len) {
    uint8_t *ptr;

    // Clear extended identifier
    TXB0EIDH = 0x00;
    TXB0EIDL = 0x00;

    // Set standard message ID
    set_msg_id_std(msg_id);

    // Set data length code
    TXB0DLC = len;

    // Copy data bytes to transmit buffer
    ptr = (uint8_t *)&TXB0D0;
    for (int i = 0; i < len; i++) {
        ptr[i] = data[i];
    }

    // Request buffer to transmit
    TXB0REQ = 1;
}
*/

/* Receive data from CAN bus */
void can_receive(uint16_t *msg_id, uint8_t *data, uint8_t *len) {
    uint8_t *ptr;

    if (RXB0FUL) {  // Check if buffer 0 is full
        // Get message ID from RXB0 registers
        *msg_id = get_msg_id_std();

        // Get the number of data bytes received
        *len = RXB0DLC;

        ptr = (uint8_t *)&RXB0D0;

        // Copy data bytes from RX buffer
        for (int i = 0; i < *len; i++) {
            data[i] = ptr[i];
        }

        RXB0FUL = 0; // Clear buffer full flag
        RXB0IF  = 0; // Clear interrupt flag
    }

    // If no data, len can be considered zero (commented out here)
    // *len = 0;
}


