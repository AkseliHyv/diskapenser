#include "states.h"
#include "motor.h"
#include <stdio.h>
#include "hardware/gpio.h"
#include <stdlib.h>
#include <stdio.h>
#include "pico/stdlib.h"

State calibrate_state(void)
{
   printf("calibrate...");

   gpio_init(pinOpto);
   gpio_set_dir(pinOpto, GPIO_IN);
   gpio_pull_up(pinOpto);

   gpio_init(pinA);
   gpio_init(pinB);
   gpio_init(pinC);
   gpio_init(pinD);

   gpio_set_dir(pinA, GPIO_OUT);
   gpio_set_dir(pinB, GPIO_OUT);
   gpio_set_dir(pinC, GPIO_OUT);
   gpio_set_dir(pinD, GPIO_OUT);

   while(gpio_get(pinOpto) == true){
      turn();
   }

   for(int i = 0; i < 3; i++){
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
   }
   return (State){.next = dispense_state};
}
