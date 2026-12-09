#include "states.h"
#include <stdio.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "lora.h"

#define CALIB_BUTTON_PIN   9
#define WAIT_LED_PIN       20
#define WAIT_BLINK_MS      250
#define WAIT_POLL_MS       10
#define WAIT_DEBOUNCE_MS   20

static bool calib_button_pressed(void)
{
    return !gpio_get(CALIB_BUTTON_PIN);
}

State wait_calibrate_state(dispenser_state_t *dispenser)
{
    gpio_init(CALIB_BUTTON_PIN);
    gpio_set_dir(CALIB_BUTTON_PIN, GPIO_IN);
    gpio_pull_up(CALIB_BUTTON_PIN);
    gpio_init(WAIT_LED_PIN);
    gpio_set_dir(WAIT_LED_PIN, GPIO_OUT);
      
      send_message("AT+MSG=\"Waiting on calibration\"\r\n", "+MSG: Done");
    printf("Waiting for calibration: press SW_0\n");
    while (calib_button_pressed()) {
        sleep_ms(WAIT_POLL_MS);
    }
    bool led_on = true;
    gpio_put(WAIT_LED_PIN, led_on);
    uint64_t last_toggle = time_us_64();

    while (true) {
        uint64_t now = time_us_64();
        if (now - last_toggle >= (uint64_t)WAIT_BLINK_MS * 1000) {
            led_on = !led_on;
            gpio_put(WAIT_LED_PIN, led_on);
            last_toggle = now;
        }
        if (calib_button_pressed()) {
            sleep_ms(WAIT_DEBOUNCE_MS);
            if (calib_button_pressed()) {
                break;
            }
        }
        sleep_ms(WAIT_POLL_MS);
    }

    gpio_put(WAIT_LED_PIN, 0);
    printf("Button pressed, starting calibration\n");
    return (State){.next = calibrate_state, .state_name="calibrate_state"};
}
