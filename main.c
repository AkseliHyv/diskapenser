#include "states.h"
#include "config.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

static state_func current_state = init_lora_state;

int main(void)
{
   stdio_init_all();

   gpio_init(LED_1_PIN);
   gpio_init(LED_2_PIN);
   gpio_init(LED_3_PIN);
   gpio_init(SENSOR_PIN);

   gpio_set_dir(LED_1_PIN, GPIO_OUT);
   gpio_set_dir(LED_2_PIN, GPIO_OUT);
   gpio_set_dir(LED_3_PIN, GPIO_OUT);
   gpio_set_dir(SENSOR_PIN, GPIO_IN);

   gpio_pull_up(SENSOR_PIN);
   gpio_pull_up(I2C_SDA_PIN);
   gpio_pull_up(I2C_SCL_PIN);

   i2c_init(I2C, I2C_BAUD);
   gpio_set_function(I2C_SDA_PIN, GPIO_FUNC_I2C);
   gpio_set_function(I2C_SCL_PIN, GPIO_FUNC_I2C);
   
   printf("Started\n");

   while (true)
   {
      state_func state = current_state().next; 
      if(state != NULL){
         current_state = state;
      }
   }
}
