#include "eeprom.h"
#include "config.h"
#include "hardware/i2c.h"
#include "hardware/irq.h"
#include "pico/stdlib.h"


void write_eeprom(const uint16_t address, const uint8_t *data_p, size_t length)
{
    uint8_t buffer[length + 2];
    buffer[0] = address >> 8;
    buffer[1] = address;

    for (int i = 0; i < length; i++)
    {
        buffer[2+i] = data_p[i];
    }

    irq_set_enabled(IO_IRQ_BANK0, false);
    i2c_write_blocking(I2C, I2C_ADDRESS, buffer, length + 2, false);
    sleep_ms(WRITE_DELAY_MS);
    irq_set_enabled(IO_IRQ_BANK0, true);
}

void read_eeprom(const uint16_t address, uint8_t *data_p, size_t length)
{
    const uint8_t address_bytes[2] = {address >> 8, address};

    irq_set_enabled(IO_IRQ_BANK0, false);
    i2c_write_blocking(I2C, I2C_ADDRESS, address_bytes, 2, true);
    i2c_read_blocking(I2C, I2C_ADDRESS, data_p, length, false);
    irq_set_enabled(IO_IRQ_BANK0, true);
}

void store_state(const dispenser_state_t *data_p)
{
    size_t length = sizeof(dispenser_state_t);
    /*
    const uint8_t stored_state[STATE_SIZE] = {new_state, ~new_state};
    write_eeprom(STATE_ADDRESS, stored_state, STATE_SIZE);
    */
}

bool read_stored_state(dispenser_state_t *data_p)
{
    size_t length = sizeof(dispenser_state_t);
    /*
    uint8_t stored_state[STATE_SIZE];
    read_eeprom(STATE_ADDRESS, stored_state, STATE_SIZE);

    if (stored_state[0] == (uint8_t)~stored_state[1])
    {
        return stored_state[0];
    }
    return NO_STORED_STATE;
    */
    return false;
}

uint16_t crc16(const uint8_t *data_p, size_t length)
{
    uint8_t x;
    uint16_t crc = 0xFFFF;

    while (length--)
    {
        x = crc >> 8 ^ *data_p++;
        x ^= x >> 4;
        crc = (crc << 8) ^ ((uint16_t)(x << 12)) ^ ((uint16_t)(x << 5)) ^ ((uint16_t)x);
    }
    return crc;
}