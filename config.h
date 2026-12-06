#ifndef CONFIG_H_
#define CONFIG_H_

// -- LED -- //
#define LED_1_PIN 20
#define LED_2_PIN 21
#define LED_3_PIN 22

// -- SENSORS -- //
#define SENSOR_PIN 27
#define pinOpto 28

// -- MOTOR -- //
#define pinA 2
#define pinB 3
#define pinC 6
#define pinD 13

// -- TIMING -- //
#define DISPENSE_WAIT_US 30000000
#define DETECT_WAIT_US 2500000
#define BLINK_SPEED_MS 750          // Time spent on off/on state
#define BLINK_TIMES 5

#endif // CONFIG_H_
