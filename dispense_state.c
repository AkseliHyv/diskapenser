#include "states.h"
#include <stdio.h>
#include <stdlib.h>

State dispense_state(void)
{
   printf("dispense state\n");
   return (State){.next = NULL};
}
