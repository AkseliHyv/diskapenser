#include "states.h"
#include "lora.h"
#include <stdio.h>

static dispenser_state_t dispenser = {0};
static state_func current_state;

static int connected = 1;

dispenser_state_t* get_dispenser(){
   return &dispenser;
}

state_func get_current_state(){
   return current_state;
}

void change_state(state_func state, char* state_name){
   char cmd[128];
   snprintf(cmd, sizeof(cmd), "AT+MSG=\"State changed to: %s\"\r\n", state_name);
   send_message(cmd, "+MSG: Done");
   current_state = state; 
}

int is_connected(){
   return connected;
}

void set_connected(int value){
   connected = value;
}
