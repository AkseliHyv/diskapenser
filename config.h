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
#define PILL_SLOTS 7
#define pinA 2
#define pinB 3
#define pinC 6
#define pinD 13
#define OFFSET_CLOCKWISE 130
#define OFFSET_CCLOCKWISE 120

// -- I2C -- //
#define I2C i2c0
#define I2C_BAUD 100000
#define I2C_SDA_PIN 16
#define I2C_SCL_PIN 17

// -- EEPROM -- //
#define I2C_ADDRESS 0x50
#define WRITE_DELAY_MS 5
#define STATE_ADDRESS 0x7FC0

// -- TIMING -- //
#define DISPENSE_WAIT_US 30000000
#define DETECT_WAIT_US 2500000
#define BLINK_SPEED_MS 750          // Time spent on off/on state
#define BLINK_TIMES 5

// -- OTHER -- //
#define PILL_HIT 1
#define PILL_NOT_HIT 2
#define PILL_HIT_UNKNOWN 0

#endif // CONFIG_H_
