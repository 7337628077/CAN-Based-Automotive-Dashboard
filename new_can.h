#ifndef NEW_CAN_H
#define NEW_CAN_H

#include <stdint.h>

/*====================================================================
 * File Name    : new_can.h
 * Description  : Header file for CAN (ECAN) module for PIC microcontroller.
 *                Provides initialization, transmit, and receive functions.
 *====================================================================*/

/* CAN FIFO Status Flags */
#define F_ECAN_MODE2_FP   (CANCON & 0x0F)
#define F_ECANFIFO_0      RXB0CONbits.RXFUL
#define F_ECANFIFO_1      RXB1CONbits.RXFUL
#define F_ECANFIFO_2      B0CONbits.RXFUL
#define F_ECANFIFO_3      B1CONbits.RXFUL
#define F_ECANFIFO_4      B2CONbits.RXFUL
#define F_ECANFIFO_5      B3CONbits.RXFUL
#define F_ECANFIFO_6      B4CONbits.RXFUL
#define F_ECANFIFO_7      B5CONbits.RXFUL

/* Macro to set CAN operation mode without waiting */
#define CAN_SET_OPERATION_MODE_NO_WAIT(mode) \
{                                           \
    CANCON &= 0x1F;                         \
    CANCON |= mode;                          \
}

/* CAN Register offsets (for TX/RX buffers) */
#define EIDH    0
#define EIDL    1
#define SIDH    2
#define SIDL    3
#define DLC     4
#define D0      5
#define D1      6
#define D2      7
#define D3      8
#define D4      9
#define D5      10
#define D6      11
#define D7      12

/*====================================================================
 * Function Prototypes
 *====================================================================*/

/**
 * @brief Initialize the CAN module with standard configuration.
 *        Sets TX/RX pins, CAN timing, and buffer modes.
 */
void init_can(void);

/**
 * @brief Transmit a CAN message on buffer 0.
 * 
 * @param msg_id : 11-bit standard CAN message ID
 * @param data   : Pointer to array of data bytes (max 8)
 * @param len    : Number of data bytes to transmit
 */
void can_transmit(uint16_t msg_id, const uint8_t *data, uint8_t len);

/**
 * @brief Receive a CAN message from buffer 0.
 * 
 * @param msg_id : Pointer to store received message ID
 * @param data   : Pointer to store received data bytes
 * @param len    : Pointer to store number of received bytes
 */
void can_receive(uint16_t *msg_id, uint8_t *data, uint8_t *len);

#endif /* NEW_CAN_H */


