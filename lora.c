#include "lora.h"
#include "uart.h"
#include "hardware/uart.h"
#include <string.h>

int send_message(const char* message, const char* test){
   uart_flush(UART_ID);
   uart_puts(UART_ID, message);
   int success = 0;
   char buffer[BUFFER_SIZE];
   success = uart_read_line_timeout(UART_ID, buffer, BUFFER_SIZE, TIMEOUT); 
   if (success == 1 && strstr(buffer, test) != NULL) {
      success = 1; 
   }else{
      success = 0;
   }
   return success;
}
