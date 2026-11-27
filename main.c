#include "headers.h"
#include "states.h"

static void (*state_func)(void) = init_lora_state;

int main(void)
{
    state_func();
}
