#include "headers.h"
#include "states.h"
#include <stdlib.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include <stdio.h>

static state_func current_state = init_lora_state;

int main(void)
{
   stdio_init_all();
   printf("Started\n");

   while (true)
   {
      state_func state = current_state().next; 
      if(state != NULL){
         current_state = state;
      }
   }
}
