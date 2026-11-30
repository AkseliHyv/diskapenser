#include "headers.h"
#include "states.h"
#include <stdlib.h>
#include <stdbool.h>
#include "pico/stdlib.h"

static void (*state_func)(void) = init_lora_state;

int main(void)
{
   stdio_init_all();
   while (true)
   {
      state_func();       
   }
}
