#include "eeprom.h"
#include "states.h"
#include "motor.h"
#include "config.h"
#include "hardware/gpio.h"

State recalibrate_state(dispenser_state_t *dispenser)
{
    while (gpio_get(pinOpto))
    {
        turn_backwards();
    }

    for (int i = 0; i < OFFSET_CCLOCKWISE / 8; i++)
    {
        turn_backwards();
    }

    run(dispenser->rotations_done);

    dispenser->currently_turning = 0;
    store_state(dispenser);

    return (State){.next = dispense_state, .state_name="dispense_state"};
}
