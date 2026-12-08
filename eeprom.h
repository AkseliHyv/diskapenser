#ifndef EEPROM_H_
#define EEPROM_H_
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef enum {
    STATE_NOT_CALIBRATED,
    STATE_CALIBRATED,
    STATE_DISPENSING
} saved_state_t;

typedef struct {
    uint8_t rotations_done;     // +8
    uint8_t currently_turning;  // +8
    uint16_t steps_per_rev;     // +32
    uint8_t pill_log[7];        // +8
    uint8_t state;              // +8
} dispenser_state_t;            // =48 (/61)

void write_eeprom(const uint16_t address, const uint8_t *data_p, size_t length);
void read_eeprom(const uint16_t address, uint8_t *data_p, size_t length);
void store_state(const dispenser_state_t *data_p);
bool read_stored_state(dispenser_state_t *data_p);
uint16_t crc16(const uint8_t *data_p, size_t length);

#endif // EEPROM_H_
