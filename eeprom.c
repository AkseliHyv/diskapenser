#include "eeprom.h"
#include "config.h"
#include "hardware/i2c.h"
#include "hardware/irq.h"
#include "pico/stdlib.h"


void write_eeprom(const uint16_t address, const uint8_t *data, const int length)
{
    uint8_t buffer[length + 2];
    buffer[0] = address >> 8;
    buffer[1] = address;

    for (int i = 0; i < length; i++)
    {
        buffer[2+i] = data[i];
    }

    irq_set_enabled(IO_IRQ_BANK0, false);
    i2c_write_blocking(I2C, I2C_ADDRESS, buffer, length + 2, false);
    irq_set_enabled(IO_IRQ_BANK0, true);
    sleep_ms(WRITE_DELAY_MS);
}

void read_eeprom(const uint16_t address, uint8_t *data, const int length)
{
    const uint8_t address_bytes[2] = {address >> 8, address};

    irq_set_enabled(IO_IRQ_BANK0, false);
    i2c_write_blocking(I2C, I2C_ADDRESS, address_bytes, 2, true);
    i2c_read_blocking(I2C, I2C_ADDRESS, data, length, false);
    irq_set_enabled(IO_IRQ_BANK0, true);
}

void store_state(const uint8_t new_state)
{
    const uint8_t stored_state[STATE_SIZE] = {new_state, ~new_state};
    write_eeprom(STATE_ADDRESS, stored_state, STATE_SIZE);
}

uint8_t read_stored_state(void)
{
    uint8_t stored_state[STATE_SIZE];
    read_eeprom(STATE_ADDRESS, stored_state, STATE_SIZE);

    if (stored_state[0] == (uint8_t)~stored_state[1])
    {
        return stored_state[0];
    }
    return NO_STORED_STATE;
}