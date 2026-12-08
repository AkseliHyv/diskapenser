#include "states.h"
#include "config.h"
#include "motor.h"
#include "eeprom.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "lora.h"

void init(void);

static dispenser_state_t dispenser = {0};
static state_func current_state;

int main(void)
{
   init();
   while (!init_lora_state()) {};
    
   send_message("AT+MSG=\"device booted\"", "+MSG: Done");

   while (true)
   {
      state_func state = current_state(&dispenser).next;
      if(state != NULL){
         current_state = state;
      }
   }
}

// We can move this to a separate file
void init(void)
{
   stdio_init_all();
 
   gpio_init(pinOpto);

   gpio_init(pinA);
   gpio_init(pinB);
   gpio_init(pinC);
   gpio_init(pinD);
   gpio_init(LED_1_PIN);
   gpio_init(LED_2_PIN);
   gpio_init(LED_3_PIN);
   gpio_init(SENSOR_PIN);
   
   gpio_set_dir(pinA, GPIO_OUT);
   gpio_set_dir(pinB, GPIO_OUT);
   gpio_set_dir(pinC, GPIO_OUT);
   gpio_set_dir(pinD, GPIO_OUT);
   gpio_set_dir(LED_1_PIN, GPIO_OUT);
   gpio_set_dir(LED_2_PIN, GPIO_OUT);
   gpio_set_dir(LED_3_PIN, GPIO_OUT);
   gpio_set_dir(SENSOR_PIN, GPIO_IN);
   gpio_set_dir(pinOpto, GPIO_IN);
   
   gpio_pull_up(SENSOR_PIN);
   gpio_pull_up(I2C_SDA_PIN);
   gpio_pull_up(I2C_SCL_PIN);
   gpio_pull_up(pinOpto);

   i2c_init(I2C, I2C_BAUD);
   gpio_set_function(I2C_SDA_PIN, GPIO_FUNC_I2C);
   gpio_set_function(I2C_SCL_PIN, GPIO_FUNC_I2C);

   if (!read_stored_state(&dispenser))
   {
      printf("Currently stored state is corrupted.\n");
      send_message("AT+MSG=\"stored state is corrupted\"", "+MSG: Done");
      current_state = wait_calibrate_state;
   }
   else
   {
      switch (dispenser.state)
      {
         case (STATE_NOT_CALIBRATED):
            send_message("AT+MSG=\"recovered not calibrated state\"", "+MSG: Done");
            current_state = wait_calibrate_state;
            break;
         case (STATE_CALIBRATED):
            send_message("AT+MSG=\"recovered calibrating state\"", "+MSG: Done");
            current_state = wait_dispense_state;
            setNumberOfSteps(dispenser.steps_per_rev);
            break;
         case (STATE_DISPENSING):
            send_message("AT+MSG=\"recovered dispensing state\"", "+MSG: Done");
            current_state = dispense_state;
            setNumberOfSteps(dispenser.steps_per_rev);
            if (dispenser.currently_turning)
            {
               printf("Device was turned off mid-rotation.\n");
               send_message("AT+MSG=\"device was turned off mid-rotation\"", "+MSG: Done");
               current_state = recalibrate_state;
            }
            break;
         default:
            current_state = wait_calibrate_state;
            break;
      }
   }
}
