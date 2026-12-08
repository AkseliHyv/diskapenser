#include "states.h"
#include "hardware/uart.h"
#include <stdio.h>
#include "hardware/gpio.h"
#include "pico/stdlib.h"
#include <string.h>
#include <stdbool.h>
#include "lora.h"
#include "uart.h"

State init_lora_state(void)
{
   uart_init(UART_ID, BAUD_RATE);
   gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
   gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);
   bool connected = false;
   for (int attempt = 0; attempt < 5; attempt++) {
      int len = send_message("AT\r\n", "+AT: OK");
      if(len == 0){
         connected = true;
         break;
      }
   }
    
   if (connected) {
      printf("Connected to LoRa module\n");
      send_message("AT+MODE=LWOTAA\r\n", "+MODE: LWOTAA");
      send_message("AT+KEY=APPKEY,'72b6861c3f8205643ec6223cf4b71a01'\r\n", "+KEY: APPKEY 72b6861c3f8205643ec6223cf4b71a01");
      send_message("AT+CLASS=A\r\n", "+BEACON: DONE");
      send_message("AT+PORT=8\r\n", "+PORT: 8");
      send_message("AT+JOIN\r\n", "+JOIN: Done");
      
      printf("xd\n");

      return (State){.next = NULL};
      //return (State){.next = wait_calibrate_state};
   } else {
      printf("Module not responding\n");
      return (State){.next = NULL};
   }
}
