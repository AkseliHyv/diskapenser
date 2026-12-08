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

int main(void)
{
   init();
   while (!init_lora_state()) {};
    
   send_message("AT+MSG=\"device booted\"", "+MSG: Done");

   while (true)
   {
      State state = get_current_state()(get_dispenser());
      if(state.next != NULL){
         change_state(state.next, state.state_name);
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

   if (!read_stored_state(get_dispenser()))
   {
      printf("Currently stored state is corrupted.\n");
      send_message("AT+MSG=\"stored state is corrupted\"", "+MSG: Done");
      change_state(wait_calibrate_state, "wait_calibrate_state");
   }
   else
   {
      switch (get_dispenser()->state)
      {
         case (STATE_NOT_CALIBRATED):
            send_message("AT+MSG=\"recovered not calibrated state\"", "+MSG: Done");
            change_state(wait_calibrate_state, "wait_calibrate_state");
            break;
         case (STATE_CALIBRATED):
            send_message("AT+MSG=\"recovered calibrating state\"", "+MSG: Done");
            change_state(wait_dispense_state, "wait_dispense_state");
            setNumberOfSteps(get_dispenser()->steps_per_rev);
            break;
         case (STATE_DISPENSING):
            send_message("AT+MSG=\"recovered dispensing state\"", "+MSG: Done");
            change_state(dispense_state, "dispense_state");
            setNumberOfSteps(get_dispenser()->steps_per_rev);
            if (get_dispenser()->currently_turning)
            {
               printf("Device was turned off mid-rotation.\n");
               send_message("AT+MSG=\"device was turned off mid-rotation\"", "+MSG: Done");
               change_state(recalibrate_state, "recalibrate_state");
            }
            break;
         default:
            change_state(wait_calibrate_state, "wait_calibrate_state");
            break;
      }
   }
}
