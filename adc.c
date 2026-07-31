#include <xc.h>
#include "adc.h"

/*====================================================================
 * Function : init_adc
 * Purpose  : Configure and initialize the ADC module.
 * Description :
 *     - Sets result format (right justified)
 *     - Configures acquisition time
 *     - Selects ADC clock source (Fosc / 32)
 *     - Sets voltage references to VDD and VSS
 *     - Clears ADRESH/ADRESL registers
 *     - Turns ON the ADC module
 *====================================================================*/
void init_adc(void)
{
    /*--------------------------------------------------------------
     * Right-justify the ADC result
     * ADFM = 1 → ADRESH:ADRESL contains 10-bit result (right-justified)
     *--------------------------------------------------------------*/
    ADFM = 1;

    /*--------------------------------------------------------------
     * Acquisition time selection (ACQT2:ACQT0 = 010 → 4 TAD)
     *--------------------------------------------------------------*/
    ACQT2 = 0;
    ACQT1 = 1;
    ACQT0 = 0;

    /*--------------------------------------------------------------
     * ADC conversion clock selection (ADCS2:ADCS0 = 010 → Fosc/32)
     * Fosc = 20 MHz → 1 TAD = 1.6 µs
     *--------------------------------------------------------------*/
    ADCS0 = 0;
    ADCS1 = 1;
    ADCS2 = 0;

    /*--------------------------------------------------------------
     * Ensure ADC conversion is stopped initially
     *--------------------------------------------------------------*/
    GODONE = 0;

    /*--------------------------------------------------------------
     * Voltage reference configuration
     * VCFG1:VCFG0 = 00 → Vref- = VSS, Vref+ = VDD
     *--------------------------------------------------------------*/
    VCFG1 = 0;
    VCFG0 = 0;

    /*--------------------------------------------------------------
     * Clear ADC result registers (optional safety step)
     *--------------------------------------------------------------*/
    ADRESH = 0;
    ADRESL = 0;

    /*--------------------------------------------------------------
     * Enable ADC module
     *--------------------------------------------------------------*/
    ADON = 1;
}

/*====================================================================
 * Function : read_adc
 * Purpose  : Read analog value from specified ADC channel.
 * Parameters :
 *     channel → ADC channel number (0–10)
 * Returns :
 *     10-bit ADC result as unsigned short
 * Description :
 *     - Selects the desired ADC channel
 *     - Starts ADC conversion
 *     - Waits until conversion completes
 *     - Combines ADRESH and ADRESL into 10-bit result
 *====================================================================*/
unsigned short read_adc(unsigned char channel)
{
    unsigned short reg_val;

    /*--------------------------------------------------------------
     * Select ADC channel while preserving upper control bits
     *--------------------------------------------------------------*/
    ADCON0 = (ADCON0 & 0xC3) | (channel << 2);

    /*--------------------------------------------------------------
     * Start ADC conversion and wait for completion
     *--------------------------------------------------------------*/
    GO = 1;
    while (GO);

    /*--------------------------------------------------------------
     * Combine high and low result registers into 10-bit value
     *--------------------------------------------------------------*/
    reg_val = (ADRESH << 8) | ADRESL;

    return reg_val;
}

