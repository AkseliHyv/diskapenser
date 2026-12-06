#ifndef STATES_H_
#define STATES_H_

typedef struct State State;
typedef State (*state_func)(void);

struct State {
    state_func next;
};

State init_lora_state(void);
State wait_calibrate_state(void);
State calibrate_state(void);
State wait_dispense_state(void);
State dispense_state(void);

#endif // HEADERS_H_
