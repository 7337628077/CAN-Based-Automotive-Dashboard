#include <xc.h>
#include <string.h>
#include "message_handler.h"
#include "msg_id.h"
#include "can.h"
#include "clcd.h"

// Global variables
volatile unsigned char led_state = LED_OFF, status = e_ind_off; // LED and indicator status
unsigned int id = 0, len = 0; // CAN message id and data length
unsigned char data[5];        // Buffer to store CAN message data
int flag = 0;                 // Indicator flag (1 = left, 2 = off, 3 = right)
int sec_state = 0;            // Toggled by Timer0 ISR

/* Handle Speed CAN message */
void handle_speed_data(uint8_t *data, uint8_t len)
{
    clcd_print(data, LINE2(0)); // Display speed on CLCD starting at LINE2(0)
}

/* Handle Gear CAN message */
void handle_gear_data(uint8_t *data, uint8_t len) 
{
    clcd_print(data, LINE2(4)); // Display gear on CLCD starting at LINE2(4)
}

/* Handle RPM CAN message */
void handle_rpm_data(uint8_t *data, uint8_t len) 
{
    clcd_print(data, LINE2(7)); // Display RPM on CLCD starting at LINE2(7)
}

/* Handle Engine Temperature CAN message */
void handle_engine_temp_data(uint8_t *data, uint8_t len) 
{
    // TODO: Implement engine temperature display
}

/* Handle Indicator CAN message */
void handle_indicator_data(uint8_t *data, uint8_t len) 
{
    if(data[0] == '1'){                // If left indicator ON
        flag = 1;                      // Set flag for left indicator
        clcd_print("<-", LINE2(12));   // Display arrow for left indicator
    }
    else if(data[0] == '2'){           // If indicators OFF
        flag = 2;                      // Set flag for both OFF
        clcd_print("--", LINE2(12));   // Display neutral state
    }
    else if(data[0] == '3'){           // If right indicator ON
        flag = 3;                      // Set flag for right indicator
        clcd_print("->", LINE2(12));   // Display arrow for right indicator
    }
}

/* Main function to process all CAN bus messages */
void process_canbus_data() 
{   
    can_receive(&id, data, &len);     // Receive CAN message and store ID, data, and length
    
    data[len] = '\0';                 // Null terminate for safe string display on CLCD
    
    if(SPEED_MSG_ID == id){           // If received message is SPEED
        handle_speed_data(data, len); // Call speed handler
    }
    else if(GEAR_MSG_ID == id){       // If received message is GEAR
        handle_gear_data(data, len);  // Call gear handler
    }
    else if(RPM_MSG_ID == id){        // If received message is RPM
        handle_rpm_data(data, len);   // Call RPM handler
    }
    else if(INDICATOR_MSG_ID == id){  // If received message is INDICATOR
        handle_indicator_data(data, len); // Call indicator handler
    }
    
    // LED blink logic based on sec_state and indicator flag
    if(sec_state){                     // If sec_state is HIGH (LED ON half cycle)
        if(flag == 1){                 // Left indicator ON
            LEFT_IND_ON();             // Turn on left indicator LED
            RIGHT_IND_OFF();           // Ensure right LED is off
        }
        else if(flag == 2){            // Both indicators OFF
            LEFT_IND_OFF();            // Turn off left LED
            RIGHT_IND_OFF();           // Turn off right LED
        }
        else if(flag == 3){            // Right indicator ON
            LEFT_IND_OFF();            // Turn off left LED
            RIGHT_IND_ON();            // Turn on right LED
        }
    }
    else {                             // If sec_state is LOW (LED OFF half cycle)
        if(flag == 1){                 // Left indicator was ON
            LEFT_IND_OFF();            // Turn off left LED
        }
        else if(flag == 3){            // Right indicator was ON
            RIGHT_IND_OFF();           // Turn off right LED
        }
    }
}

