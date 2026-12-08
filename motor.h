#ifndef MOTOR_H_
#define MOTOR_H_
#include "states.h"
#include "eeprom.h"

#define division 8
#define steps 8

int getNumberOfSteps();

void setNumberOfSteps(int amount);

void turn();
void turn_backwards(void);

void run(int n);
void runWithOffset(int n);

#endif // HEADERS_H_
