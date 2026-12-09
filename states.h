#ifndef STATES_H_
#define STATES_H_
#include "eeprom.h"

typedef struct State State;
typedef State (*state_func)(dispenser_state_t *);

struct State {
   char* state_name;
   state_func next;
};

dispenser_state_t* get_dispenser();
state_func get_current_state();

int is_connected();
void set_connected(int value);

void change_state(state_func state, char* state_name);
bool init_lora_state(void);
State wait_calibrate_state(dispenser_state_t *dispenser);
State calibrate_state(dispenser_state_t *dispenser);
State wait_dispense_state(dispenser_state_t *dispenser);
State dispense_state(dispenser_state_t *dispenser);
State recalibrate_state(dispenser_state_t *dispenser);

#endif // HEADERS_H_
