#include "states.h"
#include <stdio.h>

State calibrate_state(void)
{
   printf("calibrating...\n");
   return (State){.next = NULL};
}
