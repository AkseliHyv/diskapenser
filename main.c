#include "headers.h"

static void (*state_func)(void) = wait_calibrate_state;

int main(void)
{
    state_func();
}


// state that waits for sw0                                         wait_calibrate_state
// state that calibrates motor                                      calibrate_state
// state that waits for sw0 to start dispensing                     wait_dispense_state
// state that dispenses every 30 seconds                            dispense_state
// optionally: state in between dispenses that detects pillers      detect_pill_state
