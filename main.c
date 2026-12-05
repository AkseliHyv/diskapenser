#include "states.h"
#include "config.h"
#include <stdlib.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include <stdio.h>

static state_func current_state = init_lora_state;

int main(void)
{
   stdio_init_all();

   gpio_init(LED_1_PIN);
   gpio_init(LED_2_PIN);
   gpio_init(LED_3_PIN);

   gpio_set_dir(LED_1_PIN, GPIO_OUT);
   gpio_set_dir(LED_2_PIN, GPIO_OUT);
   gpio_set_dir(LED_3_PIN, GPIO_OUT);

   printf("Started\n");

   while (true)
   {
      state_func state = current_state().next; 
      if(state != NULL){
         current_state = state;
      }
   }
}
