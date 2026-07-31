#include <xc.h>
#include "new_can.h"
#include "new_clcd.h"

/*====================================================================
 * CAN Operation Mode Enumeration
 *====================================================================*/
typedef enum _CanOpMode {
    e_can_op_mode_normal = 0x00,  // Normal operation mode
    e_can_op_mode_loop   = 0x40,  // Loopback mode (for testing)
    e_can_op_mode_config = 0x80   // Configuration mode
} CanOpMode;

/*====================================================================
 * Function : init_can
 * Purpose  : Initialize ECAN module for standard CAN communication
 * Description :
 *    - Configure TX/RX pins
 *    - Enter configuration mode
 *    - Setup CAN timing for 8MHz
 *    - Enable filters
 *    - Set receive buffer mode
 *====================================================================*/
void init_can(void) {
    /* Configure CAN TX/RX pins */
    TRISB2 = 0; // CAN TX as output
    TRISB3 = 1; // CAN RX as input

    /* Enter CAN module into configuration mode */
    CAN_SET_OPERATION_MODE_NO_WAIT(e_can_op_mode_config);
    while (CANSTAT != 0x80); // Wait until config mode is active

    ECANCON = 0x00; // Enter Mode 0

    /* Initialize CAN timing for 8MHz oscillator */
    BRGCON1 = 0xE1; // SJW=4, BRP=4
    BRGCON2 = 0x1B; // SEG2PHTS=1, PS1=4TQ, PropT=4TQ
    BRGCON3 = 0x03; // PS2=4TQ

    /* Enable filters */
    RXFCON0 = 0x00; // Filter 0 (disabled for simplicity)

    /* Enter normal operation mode */
    CAN_SET_OPERATION_MODE_NO_WAIT(e_can_op_mode_normal);

    /* Configure receive buffer 0 mode (receive all valid messages) */
    RXB0CON = 0x00;
    RXB0CONbits.RXM0 = 1;
    RXB0CONbits.RXM1 = 1;
}

/*====================================================================
 * Function : get_msg_id_std
 * Purpose  : Retrieve standard 11-bit CAN message ID from RX buffer 0
 * Returns  : 16-bit message ID
 *====================================================================*/
static uint16_t get_msg_id_std(void) {
    return ((RXB0SIDL >> 5) & 0x7) | (RXB0SIDH << 3);
}

/*====================================================================
 * Function : set_msg_id_std
 * Purpose  : Set standard 11-bit CAN message ID in TX buffer 0
 * Parameters:
 *    id : 11-bit message ID
 *====================================================================*/
static void set_msg_id_std(unsigned int id) {
    TXB0SIDL = (id & 0x7) << 5;
    TXB0SIDH = (id >> 3);
}

/*====================================================================
 * Function : can_transmit
 * Purpose  : Transmit CAN message on buffer 0
 * Parameters:
 *    msg_id : CAN message ID
 *    data   : Pointer to data bytes
 *    len    : Number of bytes to transmit (max 8)
 *====================================================================*/
void can_transmit(uint16_t msg_id, const uint8_t *data, uint8_t len) {
    uint8_t *ptr;

    /* Clear extended ID (not used in standard 11-bit mode) */
    TXB0EIDH = 0x00;
    TXB0EIDL = 0x00;

    /* Set standard ID */
    set_msg_id_std(msg_id);

    /* Set data length */
    TXB0DLC = len;

    /* Copy data to TX buffer */
    ptr = (uint8_t *)&TXB0D0;
    for (int i = 0; i < len; i++) {
        ptr[i] = data[i];
    }

    /* Request transmission */
    TXB0REQ = 1;
}

/*====================================================================
 * Function : can_receive
 * Purpose  : Receive CAN message from buffer 0
 * Parameters:
 *    msg_id : Pointer to store received message ID
 *    data   : Pointer to store received data bytes
 *    len    : Pointer to store number of received bytes
 *====================================================================*/
void can_receive(uint16_t *msg_id, uint8_t *data, uint8_t *len) {
    uint8_t *ptr;

    if (RXB0FUL) { // Check if RXB0 is full
        /* Retrieve message ID */
        *msg_id = get_msg_id_std();

        /* Retrieve data length */
        *len = RXB0DLC;

        /* Copy data from RX buffer */
        ptr = (uint8_t *)&RXB0D0;
        for (int i = 0; i < *len; i++) {
            data[i] = ptr[i];
        }

        /* Clear buffer flags */
        RXB0FUL = 0;
        RXB0IF = 0;
    }
}


