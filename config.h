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

// -- I2C -- //
#define I2C i2c0
#define I2C_BAUD 100000
#define I2C_SDA_PIN 16
#define I2C_SCL_PIN 17

// -- EEPROM -- //
#define I2C_ADDRESS 0x50
#define WRITE_DELAY_MS 5
#define STATE_ADDRESS 0x7FC0
#define STATE_SIZE 2
#define NO_STORED_STATE 255

// -- LOG -- //
#define LOG_ENTRY_SIZE 64
#define LOG_ENTRY_AMOUNT 32
#define LOG_STRING_SIZE 62
#define NO_FREE_ENTRIES -1

// -- TIMING -- //
#define DISPENSE_WAIT_US 30000000
#define DETECT_WAIT_US 2500000
#define BLINK_SPEED_MS 750          // Time spent on off/on state
#define BLINK_TIMES 5

#endif // CONFIG_H_
