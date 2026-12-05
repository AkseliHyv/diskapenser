#include "states.h"
#include "config.h"
#include "stdio.h"
#include "stdlib.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/clocks.h"
#include "motor.h"
#include "stdint.h"

State dispense_state(void)
{
   static int rotations = 0;
   static uint32_t last_rotation_us = 0;
   const uint32_t current_time_us = time_us_32();

   printf("dispense state\n");

   if (rotations >= 8)
   {
      rotations = 0;
      last_rotation_us = 0;
      return (State){.next = init_lora_state}; // Swap to wait_calibrate_state once implemented
   }

   if (current_time_us - last_rotation_us > DISPENSE_WAIT_US)
   {
      runWithOffset(1);
      rotations++;
      last_rotation_us = current_time_us;
      return (State){.next = detect_pill_state};
   }   
   
   return (State){.next = NULL};
}
