#include <xc.h>
#include "new_adc.h"

/*====================================================================
 * Function : init_adc
 * Purpose  : Configure and initialize the ADC module.
 * Description :
 *     This function sets up the ADC with right-justified results,
 *     appropriate acquisition time, clock frequency, and reference voltages.
 *     It then enables the ADC for subsequent conversions.
 *====================================================================*/
void init_adc(void)
{
    /*--------------------------------------------------------------
     * Configure ADC result formatting
     * ADFM = 1 → Right justified (ADRESH:ADRESL)
     *--------------------------------------------------------------*/
    ADFM = 1;

    /*--------------------------------------------------------------
     * Acquisition time selection (ACQT bits)
     * ACQT2:ACQT1:ACQT0 = 010 → 4 TAD acquisition time
     *--------------------------------------------------------------*/
    ACQT2 = 0;
    ACQT1 = 1;
    ACQT0 = 0;

    /*--------------------------------------------------------------
     * ADC conversion clock selection (ADCS bits)
     * ADCS2:ADCS1:ADCS0 = 010 → Fosc / 32
     * For Fosc = 20 MHz → 1 TAD = 1.6 µs
     *--------------------------------------------------------------*/
    ADCS0 = 0;
    ADCS1 = 1;
    ADCS2 = 0;

    /*--------------------------------------------------------------
     * Ensure ADC conversion is initially stopped
     *--------------------------------------------------------------*/
    GODONE = 0;

    /*--------------------------------------------------------------
     * Voltage reference configuration
     * VCFG1:VCFG0 = 00 → Vref- = VSS, Vref+ = VDD
     *--------------------------------------------------------------*/
    VCFG1 = 0;
    VCFG0 = 0;

    /*--------------------------------------------------------------
     * Clear result registers (optional safety step)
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
 * Purpose  : Perform ADC conversion on a specified channel.
 * Parameters :
 *     channel → ADC channel number (0 to 13 depending on MCU)
 * Returns :
 *     10-bit ADC result (unsigned short)
 * Description :
 *     The function selects the desired channel, starts conversion,
 *     waits until completion, and returns the final 10-bit result.
 *====================================================================*/
unsigned short read_adc(unsigned char channel)
{
    unsigned short reg_val;

    /*--------------------------------------------------------------
     * Select ADC input channel
     * Keep upper bits (ADCON0[7:6]) unchanged using mask 0xC3
     * and set new channel value in bits 5:2
     *--------------------------------------------------------------*/
    ADCON0 = (ADCON0 & 0xC3) | (channel << 2);

    /*--------------------------------------------------------------
     * Start ADC conversion
     * GO/DONE bit set to 1 → Starts conversion
     * Wait until GO becomes 0 → Conversion complete
     *--------------------------------------------------------------*/
    GO = 1;
    while (GO);

    /*--------------------------------------------------------------
     * Combine high and low result registers (10-bit result)
     *--------------------------------------------------------------*/
    reg_val = (ADRESH << 8) | ADRESL;

    return reg_val;
}

