#ifndef STATES_H_
#define STATES_H_

void init_lora_state(void);
void wait_calibrate_state(void);
void calibrate_state(void);
void wait_dispense_state(void);
void dispense_state(void);
void detect_pill_state(void);

#endif // HEADERS_H_
