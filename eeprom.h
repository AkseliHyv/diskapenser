#ifndef EEPROM_H_
#define EEPROM_H_
#include <stdint.h>

typedef struct {
    uint8_t rotations_done;
    uint8_t currently_turning;
    uint8_t steps_per_rev;
    uint8_t pill_log[7];
} dispenser_state_t;

void write_eeprom(const uint16_t address, const uint8_t *data, const int length);
void read_eeprom(const uint16_t address, uint8_t *data, const int length);
void store_state(const uint8_t new_state);
uint8_t read_stored_state(void);

#endif // EEPROM_H_
