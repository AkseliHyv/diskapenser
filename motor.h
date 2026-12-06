#ifndef MOTOR_H_
#define MOTOR_H_

#define offset 140
#define division 8
#define steps 8
#define pinOpto 28
#define pinA 2
#define pinB 3
#define pinC 6
#define pinD 13

int getNumberOfSteps();

void setNumberOfSteps(int amount);

void turn();

void run(int n);
void runWithOffset(int n);

#endif // HEADERS_H_
