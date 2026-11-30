#ifndef UART_H_
#define UART_H_

#include "hardware/uart.h"
#include "pico/stdlib.h"

#define UART_ID uart0
#define BAUD_RATE 9600
#define UART_TX_PIN 0
#define UART_RX_PIN 1

#define TIMEOUT 500000
#define BUFFER_SIZE 128

void uart_flush(uart_inst_t *uart){
   while(uart_is_readable(uart)){
      (void)uart_getc(uart);
   }
}

int uart_read_line_timeout(uart_inst_t *uart, char *buffer, size_t max_len, uint32_t timeout) {
   size_t idx = 0;
   absolute_time_t deadline = make_timeout_time_us(timeout);

   while (!time_reached(deadline)) {
      if (uart_is_readable(uart)) {
         char c = uart_getc(uart);
         if (idx < max_len - 1) {
            buffer[idx++] = c;
         }
         if (c == '\n') {
            buffer[idx] = '\0';
            return (int)idx;
         }
      }
   }
   buffer[idx] = '\0';
   return -1;
}

#endif // HEADERS_H_
