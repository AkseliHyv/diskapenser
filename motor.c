#include <stdio.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include <time.h>
#include "motor.h"

const uint pins[4] = {pinA, pinB, pinC, pinD};

const uint8_t motor_instructions[8] = {
   0b0001, 
   0b0011, 
   0b0010, 
   0b0110, 
   0b0100, 
   0b1100, 
   0b1000, 
   0b1001
};

void turn(){
   for (int step = 0; step < 8; step++) {
       for (int i = 0; i < 4; i++) {
           gpio_put(pins[i], (motor_instructions[step] >> i) & 1);
       }
       sleep_ms(1);
   }
}
