#include "eeprom.h"
#include "config.h"
#include "states.h"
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

    i2c_write_blocking(I2C, I2C_ADDRESS, buffer, sizeof(buffer), false);
    sleep_ms(WRITE_DELAY_MS);
}

void read_eeprom(const uint16_t address, uint8_t *data_p, size_t length)
{
    const uint8_t address_bytes[2] = {address >> 8, address};

    i2c_write_blocking(I2C, I2C_ADDRESS, address_bytes, 2, true);
    i2c_read_blocking(I2C, I2C_ADDRESS, data_p, length, false);
}

void store_state(const dispenser_state_t *state)
{
    size_t length = sizeof(dispenser_state_t);
    uint8_t buffer[length + 2];
    uint16_t crc = crc16((uint8_t *)state, length);

    for (int i = 0; i < length; i++)
    {
        buffer[i] = ((uint8_t *)state)[i];
    }

    buffer[length] = crc >> 8;
    buffer[length + 1] = crc;

    write_eeprom(STATE_ADDRESS, buffer, sizeof(buffer));
}

bool read_stored_state(dispenser_state_t *state)
{
    size_t length = sizeof(dispenser_state_t);
    uint8_t buffer[length + 2];
    
    read_eeprom(STATE_ADDRESS, buffer, sizeof(buffer));
 
    if (crc16(buffer, length + 2) != 0)
    {
        return false;
    }

    for (int i = 0; i < length; i++)
    {
       ((uint8_t *)state)[i] = buffer[i]; 
    }
    
    return true;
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
