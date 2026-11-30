#include "headers.h"
#include "states.h"
#include <stdlib.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include <stdio.h>

static void (*state_func)(void) = init_lora_state;

int main(void)
{
   stdio_init_all();
   printf("Started\n");
   while (true)
   {
      state_func();       
   }
}
