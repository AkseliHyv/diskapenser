#include "headers.h"
#include "states.h"

static void (*state_func)(void) = wait_calibrate_state;

int main(void)
{
    state_func();
}
