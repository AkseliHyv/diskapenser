#ifndef MOTOR_H_
#define MOTOR_H_

#define division 8
#define steps 8

int getNumberOfSteps();

void setNumberOfSteps(int amount);

void turn();

void run(int n);
void runWithOffset(int n);

#endif // HEADERS_H_
