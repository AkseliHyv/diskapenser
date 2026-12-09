#include "states.h"
#include "eeprom.h"
#include "lora.h"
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
   static uint32_t last_rotation_us = 0;
   const uint32_t current_time_us = time_us_32();

   gpio_set_irq_enabled_with_callback(SENSOR_PIN, GPIO_IRQ_EDGE_FALL, true, pill_irq);

   if (pill_msg_pending)
   {
      pill_msg_pending = false;
      dispenser->pill_log[dispenser->rotations_done - 1] = PILL_HIT;
      store_state(dispenser);
      printf("Pill detected\n");
      send_message("AT+MSG=\"Pill dispensed\"\r\n", "+MSG: Done");

   }

   if (dispenser->rotations_done >= PILL_SLOTS && !awaiting_pill)
   {
      dispenser->rotations_done = 0;
      for (int i = 0; i < PILL_SLOTS; i++)
      {
        dispenser->pill_log[i] = PILL_HIT_UNKNOWN;
      }
      dispenser->state = STATE_NOT_CALIBRATED;
      store_state(dispenser);

      last_rotation_us = 0;
      send_message("AT+MSG=\"dispenser empty\"\r\n", "+MSG: Done");
      return (State){.next = wait_calibrate_state, .state_name="wait_calibrate_state"};
   }

   if (last_rotation_us == 0)
   {
      last_rotation_us = current_time_us;
   }

   if (current_time_us - last_rotation_us > DETECT_WAIT_US && awaiting_pill)
   {
      awaiting_pill = false;
      dispenser->pill_log[dispenser->rotations_done - 1] = PILL_NOT_HIT;
      store_state(dispenser);
      printf("Could not detect pill\n");
      send_message("AT+MSG=\"Pill not dispensed\"\r\n", "+MSG: Done");
      handle_blinking();
   }

   if (current_time_us - last_rotation_us > DISPENSE_WAIT_US)
   {
      awaiting_pill = true;

      dispenser->currently_turning = 1;
      store_state(dispenser);

      run(1);

      dispenser->currently_turning = 0;
      dispenser->rotations_done++;
      store_state(dispenser);

      last_rotation_us = current_time_us;
   }
   
   return (State){.next = NULL, .state_name="No state"};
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
