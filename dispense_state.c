#include "states.h"
#include "config.h"
#include "dispense.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/clocks.h"
#include "motor.h"

static volatile bool awaiting_pill = false;
static volatile bool pill_msg_pending = false;

static uint8_t leds[3] = {LED_1_PIN, LED_2_PIN, LED_3_PIN};

State dispense_state(dispenser_state_t *dispenser)
{
   static int rotations = 0;
   static uint32_t last_rotation_us = 0;
   const uint32_t current_time_us = time_us_32();

   gpio_set_irq_enabled_with_callback(SENSOR_PIN, GPIO_IRQ_EDGE_FALL, true, pill_irq);

   if (pill_msg_pending)
   {
      pill_msg_pending = false;
      printf("Pill detected\n");
   }

   if (rotations >= 7 && !awaiting_pill)
   {
      rotations = 0;
      last_rotation_us = 0;
      return (State){.next = init_lora_state}; // Swap to wait_calibrate_state once implemented
   }

   if (last_rotation_us == 0)
   {
      last_rotation_us = current_time_us;
   }

   if (current_time_us - last_rotation_us > DETECT_WAIT_US && awaiting_pill)
   {
      awaiting_pill = false;
      printf("Could not detect pill\n");
      handle_blinking();
   }

   if (current_time_us - last_rotation_us > DISPENSE_WAIT_US)
   {
      rotations++;
      awaiting_pill = true;
      last_rotation_us = current_time_us;
      runWithOffset(1);
   }
   
   return (State){.next = NULL};
}

void handle_blinking(void)
{
   for (int i = 0; i < BLINK_TIMES * 2; i++)
   {
      for (int l = 0; l < 3; l++)
      {
            gpio_put(leds[l], !(i % 2));
      }
      sleep_ms(BLINK_SPEED_MS);
   }
}

void pill_irq(unsigned int gpio, uint32_t events)
{
   if (awaiting_pill)
   {
      awaiting_pill = false;
      pill_msg_pending = true;
   }
}
