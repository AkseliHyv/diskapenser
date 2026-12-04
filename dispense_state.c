#include "states.h"
#include <stdio.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "motor.h"

State dispense_state(void)
{
   printf("dispense state\n");
   sleep_ms(500);
   run(8);
   sleep_ms(500);
   run(4);
   return (State){.next = NULL};
}
