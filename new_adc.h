#ifndef NEW_ADC_H
#define	NEW_ADC_H

/*====================================================================
 * File Name    : new_adc.h
 * Description  : Header file for ADC driver functions and definitions.
 *                It defines channel constants and declares functions
 *                to initialize and read values from the ADC module.
 * Target MCU   : PIC Microcontroller (compatible with XC8 compiler)
 *====================================================================*/

/*--------------------------------------------------------------
 * ADC Channel Definitions
 * Each constant represents an analog channel number.
 * These can be passed as arguments to read_adc(channel).
 *--------------------------------------------------------------*/
#define CHANNEL0        0x00    // AN0 channel
#define CHANNEL1        0x01    // AN1 channel
#define CHANNEL2        0x02    // AN2 channel
#define CHANNEL3        0x03    // AN3 channel
#define CHANNEL4        0x04    // AN4 channel
#define CHANNEL5        0x05    // AN5 channel
#define CHANNEL6        0x06    // AN6 channel
#define CHANNEL7        0x07    // AN7 channel
#define CHANNEL8        0x08    // AN8 channel
#define CHANNEL9        0x09    // AN9 channel
#define CHANNEL10       0x0A    // AN10 channel

/*--------------------------------------------------------------
 * Function Prototypes
 *--------------------------------------------------------------*/

/**
 * @brief Initialize the ADC module.
 * 
 * Configures ADC settings such as:
 * - Result format (right justified)
 * - Clock source (Fosc / 32)
 * - Voltage reference (VDD & VSS)
 * - Acquisition time (4 TAD)
 * 
 * Must be called once before any ADC conversion.
 */
void init_adc(void);

/**
 * @brief Reads analog value from a specified channel.
 * 
 * @param channel  Analog channel number (0–10)
 * @return 10-bit ADC result as unsigned short
 * 
 * Selects the desired ADC channel, starts conversion,
 * waits until completion, and returns the result.
 */
unsigned short read_adc(unsigned char channel);

#endif	/* NEW_ADC_H */


