#include <xc.h>

// Function prototype for initializing Timer0
void init_timer0(void);

/* 
 * Function: init_timer0
 * ---------------------
 * Configures and enables Timer0 for interrupt-driven timing.
 * Timer0 is set to 8-bit mode, uses the internal clock (Fosc/4), 
 * and interrupts are enabled for overflow events.
 */
void init_timer0(void)
{
    /* Enable global and peripheral interrupts */
    GIE = 1;    // Global Interrupt Enable
    PEIE = 1;   // Peripheral Interrupt Enable

    /* Configure Timer0 as 8-bit timer */
    T08BIT = 1;  // 1 = 8-bit mode, 0 = 16-bit mode

    /* Select internal clock source (instruction cycle clock Fosc/4) */
    T0CS = 0;    // 0 = Internal instruction cycle clock, 1 = External clock

    /* Enable Timer0 */
    TMR0ON = 1;  // 1 = Timer0 ON

    /* Disable prescaler (direct clock to timer) */
    PSA = 1;     // 1 = Prescaler assigned to WDT, 0 = Prescaler assigned to Timer0

    /* Initialize Timer0 register with starting value */
    TMR0 = 6;    // Load initial count for fine-tuning delay

    /* Clear Timer0 interrupt flag */
    TMR0IF = 0;  // 0 = Clear overflow flag

    /* Enable Timer0 overflow interrupt */
    TMR0IE = 1;  // 1 = Enable Timer0 interrupt
}

