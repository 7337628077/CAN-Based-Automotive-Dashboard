#ifndef ADC_H
#define ADC_H

#include <xc.h>

/*====================================================================
 * File Name    : adc.h
 * Description  : Header file for ADC driver module.
 *                Provides channel definitions and function prototypes
 *                to initialize and read analog inputs.
 * Target MCU   : PIC Microcontroller (XC8 compiler)
 *====================================================================*/

/*--------------------------------------------------------------
 * ADC Channel Definitions
 * These constants can be passed to read_adc() to select the channel
 *--------------------------------------------------------------*/
#define CHANNEL0    0x00
#define CHANNEL1    0x01
#define CHANNEL2    0x02
#define CHANNEL3    0x03
#define CHANNEL4    0x04
#define CHANNEL5    0x05
#define CHANNEL6    0x06
#define CHANNEL7    0x07
#define CHANNEL8    0x08
#define CHANNEL9    0x09
#define CHANNEL10   0x0A

/*--------------------------------------------------------------
 * Function Prototypes
 *--------------------------------------------------------------*/

/**
 * @brief Initialize the ADC module.
 * 
 * Configures ADC:
 * - Right-justified result
 * - Acquisition time (4 TAD)
 * - Conversion clock (Fosc/32)
 * - Voltage references (VSS & VDD)
 * - Turns ON the ADC module
 */
void init_adc(void);

/**
 * @brief Read analog value from the specified ADC channel.
 * 
 * @param channel ADC channel number (0–10)
 * @return 10-bit ADC result as unsigned short
 */
unsigned short read_adc(unsigned char channel);

#endif /* ADC_H */


