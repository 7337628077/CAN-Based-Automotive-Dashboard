#include <xc.h>

// Function prototype for initializing Timer0
void init_timer0(void);

// Function to configure Timer0 for 8-bit operation with interrupts
void init_timer0(void) {
    /*
     * Timer0 uses the instruction cycle clock (Fosc / 4) as its time base
     */

    /* Configure Timer0 as 8-bit timer */
    T08BIT = 1;

    /* Select internal instruction cycle clock as Timer0 source */
    T0CS = 0;

    /* Enable Timer0 module */
    TMR0ON = 1;

    /* Disable prescaler (Timer0 runs at Fosc/4 directly) */
    PSA = 1;

    /* Load initial value to Timer0 register for fine-tuning delay */
    TMR0 = 6;

    /* Clear Timer0 overflow interrupt flag before enabling */
    TMR0IF = 0;

    /* Enable Timer0 overflow interrupt */
    TMR0IE = 1;
}

