#include "eeprom.h"
#include "log.h"
#include "config.h"
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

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

bool log_entry_is_valid(const uint8_t *entry)
{
    if (entry[0] == '\0')
    {
        return false;
    }

    for (int c = 1; c < LOG_STRING_SIZE; c++)
    {
        if (entry[c] == '\0')
        {
            return crc16(entry, c + 3) == 0;
        }
    }
    return false;
}

int find_free_entry(void)
{
    uint8_t entry[LOG_ENTRY_SIZE];
    for (int i = 0; i < LOG_ENTRY_AMOUNT; i++)
    {
        read_eeprom(i * LOG_ENTRY_SIZE, entry, LOG_ENTRY_SIZE);
        if (!log_entry_is_valid(entry))
        {
            return i;
        }
    }
    return NO_FREE_ENTRIES;
}

void write_log(const char *string)
{
    uint8_t entry[LOG_ENTRY_SIZE];
    int index = find_free_entry();
    if (index == NO_FREE_ENTRIES)
    {
        erase_log();
        index = 0;
    }

    const size_t string_length = strlen(string);

    for (int c = 0; c < string_length; c++)
    {
        entry[c] = string[c];
    }
    entry[string_length] = '\0';

    const uint16_t crc = crc16(entry, string_length + 1);
    entry[string_length + 1] = (uint8_t)(crc >> 8);
    entry[string_length + 2] = (uint8_t)crc;

    write_eeprom(index * LOG_ENTRY_SIZE, entry, string_length + 3);
}

void read_log(void)
{
    uint8_t entry[LOG_ENTRY_SIZE];
    for (int i = 0; i < LOG_ENTRY_AMOUNT; i++)
    {
        read_eeprom(i * LOG_ENTRY_SIZE, entry, LOG_ENTRY_SIZE);
        if (!log_entry_is_valid(entry))
        {
            return;
        }
        printf("%s\n", (char *)entry);
    }
}

void erase_log(void)
{
    const uint8_t zero = 0;
    for (int i = 0; i < LOG_ENTRY_AMOUNT; i++)
    {
        write_eeprom(i * LOG_ENTRY_SIZE, &zero, 1);
    }
}
