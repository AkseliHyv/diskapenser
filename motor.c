#include <stdio.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include <time.h>
#include "config.h"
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

static int numberOfSteps = 0;

int getNumberOfSteps(){
   return numberOfSteps + OFFSET_CLOCKWISE;
}

void setNumberOfSteps(int amount){
   numberOfSteps = amount;
}

void turn(){
   for (int step = 0; step < 8; step++) {
       for (int i = 0; i < 4; i++) {
           gpio_put(pins[i], (motor_instructions[step] >> i) & 1);
       }
       sleep_ms(1);
   }
}

void turn_backwards(void) {
    for (int step = 7; step >= 0; step--)
    {
        for (int i = 0; i < 4; i++) {
            gpio_put(pins[i], (motor_instructions[step] >> i) & 1);
        } 
        sleep_ms(1);
    }
}


void run(int n){
   int cycle = n * numberOfSteps / division / steps;
   printf("%d\n", cycle);
   for(int i = 0; i < cycle; i++){
      turn();
   }
}

void runWithOffset(int n){
   int cycle = n * getNumberOfSteps() / division / steps;
   printf("%d\n", cycle);
   for(int i = 0; i < cycle; i++){
      turn();
   }
}

void recalibrate(uint8_t revert_to) {
   while (gpio_get(pinOpto))
   {
      turn_backwards();
   }

   for (int i = 0; i < OFFSET_CCLOCKWISE / 8; i++)
   {
      turn_backwards();
   }

   run(revert_to);
}
