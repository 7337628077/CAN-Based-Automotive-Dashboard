#include <xc.h>
extern int sec_state;  // Global variable toggled every ~1 second

void __interrupt() isr(void)
{
    static unsigned short count;  // Software counter for longer delays

    // --- Timer0 Interrupt Handling ---
    if (TMR0IF)  // Check if Timer0 overflow interrupt flag is set
    {
        TMR0 = TMR0 + 8;  // Reload Timer0 to fine-tune the next interrupt period

        // Increment software counter and toggle sec_state after desired count
        if (count++ == 20000)  // Adjust 20000 depending on timer config and Fosc
        {
            count = 0;          // Reset software counter
            sec_state = !sec_state;  // Toggle sec_state (acts like 1 Hz signal)
        }

        TMR0IF = 0;  // Clear Timer0 overflow interrupt flag to allow next interrupt
    }
}

