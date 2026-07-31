#ifndef CAN_H
#define CAN_H

#include <stdint.h>

/* -------------------- ECAN Defines -------------------- */
/* Access ECAN mode bits */
#define F_ECAN_MODE2_FP   (CANCON & 0x0F)

/* FIFO status flags for receive buffers */
#define F_ECANFIFO_0      RXB0CONbits.RXFUL
#define F_ECANFIFO_1      RXB1CONbits.RXFUL
#define F_ECANFIFO_2      B0CONbits.RXFUL
#define F_ECANFIFO_3      B1CONbits.RXFUL
#define F_ECANFIFO_4      B2CONbits.RXFUL
#define F_ECANFIFO_5      B3CONbits.RXFUL
#define F_ECANFIFO_6      B4CONbits.RXFUL
#define F_ECANFIFO_7      B5CONbits.RXFUL

/* Set ECAN operation mode without waiting for mode change */
#define CAN_SET_OPERATION_MODE_NO_WAIT(mode) \
{                                           \
    CANCON &= 0x1F; /* Clear previous mode bits */ \
    CANCON |= mode;  /* Set new mode */          \
}

/* -------------------- CAN Buffer Offsets -------------------- */
/* Useful offsets for message buffer access */
#define EIDH  0   // Extended ID high byte
#define EIDL  1   // Extended ID low byte
#define SIDH  2   // Standard ID high byte
#define SIDL  3   // Standard ID low byte
#define DLC   4   // Data Length Code
#define D0    5   // Data byte 0
#define D1    6
#define D2    7
#define D3    8
#define D4    9
#define D5    10
#define D6    11
#define D7    12

/* -------------------- Function Prototypes -------------------- */
void init_can(void);                       // Initialize CAN module
//void can_transmit(uint16_t msg_id, const uint8_t *data, uint8_t len);  // Transmit data (currently commented)
void can_receive(uint16_t *msg_id, uint8_t *data, uint8_t *len); // Receive CAN data

#endif  /* CAN_H */


