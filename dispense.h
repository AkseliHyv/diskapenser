#ifndef DISPENSE_H_
#define DISPENSE_H_
#include <stdint.h>

void pill_irq(unsigned int gpio, uint32_t events);
void handle_blinking(void);

#endif // DISPENSE_H_
