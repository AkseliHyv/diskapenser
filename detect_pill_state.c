#include "states.h"
#include "detect.h"
#include "config.h"
#include "stdint.h"
#include "stdio.h"
#include "stdbool.h"
#include "hardware/clocks.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"

State detect_pill_state(void)
{
    static uint32_t waited_since_us = 0;
    uint32_t current_time_us = time_us_32();

    printf("detect state\n");

    if (waited_since_us == 0)
    {
        waited_since_us = current_time_us;
    }

    if (current_time_us - waited_since_us > DETECT_WAIT_US)
    {
        printf("Could not detect pill\n");
        blink_led();
        waited_since_us = 0;
        return (State){.next = dispense_state};
    }

    if (gpio_get(SENSOR_PIN))
    {
        printf("pill detected\n");
        waited_since_us = 0;
        return (State){.next = dispense_state};
    }

    return (State){.next = NULL};
}

void blink_led(void)
{
    bool led_on = false;
    uint8_t leds[3] = {LED_1_PIN, LED_2_PIN, LED_3_PIN};
    
    for (int i = 0; i < BLINK_TIMES * 2; i++)
    {
        led_on = !led_on;
        for (int l = 0; l < 3; l++)
        {
            gpio_put(leds[l], led_on);
        }
        sleep_ms(BLINK_SPEED_MS);
    }
}