#include "states.h"
#include "eeprom.h"
#include "motor.h"
#include "config.h"
#include <stdio.h>
#include "hardware/gpio.h"
#include <stdlib.h>
#include <stdio.h>
#include "pico/stdlib.h"
#include "lora.h"

State calibrate_state(dispenser_state_t *dispenser)
{
   printf("calibrate...\n");

   int numberOfSteps = 0;

   while(gpio_get(pinOpto) == true){
      turn();
   }

   for(int i = 0; i < 2; i++){
      int temp = 0;
      while(gpio_get(pinOpto) == false){
         turn();
         temp++;
      }
      while(gpio_get(pinOpto) == true){
         turn();
         temp++;
      }
      temp = temp * 8;
      numberOfSteps += temp;
   }
   int meanNumberOfSteps = numberOfSteps / 2;
   setNumberOfSteps(meanNumberOfSteps);
   runWithOffset(8);

   dispenser->steps_per_rev = meanNumberOfSteps;
   dispenser->state = STATE_CALIBRATED;
   send_message("AT+MSG=\"device calibrated\"\r\n", "+MSG: Done");
   store_state(dispenser);

   return (State){.next = wait_dispense_state, .state_name = "wait_dispense_state"};
}
