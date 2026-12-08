#include "states.h"
#include "hardware/uart.h"
#include <stdio.h>
#include "uart.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"
#include <string.h>
#include <stdbool.h>

State init_lora_state(dispenser_state_t *dispenser)
{
   uart_init(UART_ID, BAUD_RATE);
   gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
   gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);
   bool connected = false;
   char buffer[BUFFER_SIZE];
   for (int attempt = 0; attempt < 5; attempt++) {
      uart_flush(UART_ID);
      uart_puts(UART_ID, "AT\r\n");
      int len = uart_read_line_timeout(UART_ID, buffer, BUFFER_SIZE, TIMEOUT);
      if (len > 0 && strstr(buffer, "+AT: OK") != NULL) {
         connected = true;
         break;
      }
   }
    
   if (connected) {
      printf("Connected to LoRa module\n");
      return (State){.next = calibrate_state};
   } else {
      printf("Module not responding\n");
      return (State){.next = NULL};
   }
}
