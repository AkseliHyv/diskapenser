#ifndef UART_H_
#define UART_H_

#include <stdint.h>
#include "hardware/uart.h"

#define UART_ID uart1
#define BAUD_RATE 9600
#define UART_TX_PIN 4
#define UART_RX_PIN 5

#define TIMEOUT 25000000
#define BUFFER_SIZE 128

void uart_flush(uart_inst_t *uart);

int uart_read_line_timeout(uart_inst_t *uart, char *buffer, size_t max_len, uint32_t timeout);

#endif // HEADERS_H_
