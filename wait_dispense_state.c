#include "states.h"
#include <stdio.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#define DISPENSE_BUTTON_PIN   7
#define READY_LED_PIN         20
#define READY_POLL_MS         10
#define READY_DEBOUNCE_MS     20

static bool dispense_button_pressed(void)
{
    return !gpio_get(DISPENSE_BUTTON_PIN);
}

State wait_dispense_state(dispenser_state_t *dispenser)
{
    gpio_init(DISPENSE_BUTTON_PIN);
    gpio_set_dir(DISPENSE_BUTTON_PIN, GPIO_IN);
    gpio_pull_up(DISPENSE_BUTTON_PIN);

    gpio_init(READY_LED_PIN);
    gpio_set_dir(READY_LED_PIN, GPIO_OUT);
    gpio_put(READY_LED_PIN, 1);
    printf("Calibrated. Press SW_2 to start dispensing\n");

    while (dispense_button_pressed()) {
        sleep_ms(READY_POLL_MS);
    }
    while (true) {
        if (dispense_button_pressed()) {
            sleep_ms(READY_DEBOUNCE_MS);
            if (dispense_button_pressed()) {
                break;
            }
        }
        sleep_ms(READY_POLL_MS);
    }
    gpio_put(READY_LED_PIN, 0);

    dispenser->state = STATE_DISPENSING;
    store_state(dispenser);

    printf("Dispensing started\n");
    return (State){.next = dispense_state, .state_name="dispense_state"};
}
