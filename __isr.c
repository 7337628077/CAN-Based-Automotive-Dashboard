#include <xc.h>

/* External variable to toggle every second */
extern int sec_state;

/*====================================================================
 * Function : isr
 * Purpose  : Interrupt Service Routine for Timer0
 * Description :
 *     Handles Timer0 overflow interrupts to generate a software-based
 *     time delay (~1 second). Toggles sec_state every second.
 *====================================================================*/
void __interrupt() isr(void)
{
    /* Software counter to extend Timer0 period */
    static unsigned short count;

    /*--------------------------------------------------------------
     * Timer0 Overflow Interrupt Handling
     *--------------------------------------------------------------*/
    if (TMR0IF)   // Check if Timer0 overflow flag is set
    {
        /* Reload Timer0 to maintain precise timing */
        TMR0 = TMR0 + 8;  // Adjust this value to fine-tune the interrupt period

        /* Increment software counter */
        if (count++ == 20000)  // Counts up to generate ~1-second delay
        {
            count = 0;          // Reset counter
            sec_state = !sec_state;  // Toggle the state every second
        }

        /* Clear Timer0 interrupt flag to allow next interrupt */
        TMR0IF = 0;
    }
}

