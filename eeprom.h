#ifndef EEPROM_H_
#define EEPROM_H_
#include <stdint.h>

typedef struct {
    uint8_t rotations_done;
    uint8_t currently_turning;
    uint8_t steps_per_rev;
    uint8_t pill_log[7];
} dispenser_state_t;

#endif // EEPROM_H_
