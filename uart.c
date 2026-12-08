#include <stdint.h>
#include "hardware/uart.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "pico/stdlib.h"

void uart_flush(uart_inst_t *uart){
   while(uart_is_readable(uart)){
      (void)uart_getc(uart);
   }
}

int uart_read_line_timeout(uart_inst_t *uart, char *buffer, size_t max_len, uint32_t timeout) {
   size_t idx = 0;
   int overflow = 1;
   absolute_time_t deadline = make_timeout_time_us(timeout);

   while (!time_reached(deadline)) {
      if (uart_is_readable(uart)) {
         char c = uart_getc(uart);
         if(c == '\r'){
            continue;
         }
         if (c == '\n') {
            buffer[idx] = '\0';
            return overflow == 0 ? -1 : 0;
         }
         if (idx < max_len - 1) {
            buffer[idx++] = c;
         }else{
            overflow = 1;
         }
      }
   }
   buffer[idx] = '\0';
   return -1;
}
