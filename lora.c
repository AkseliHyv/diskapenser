#include "lora.h"
#include "uart.h"
#include "hardware/uart.h"
#include "states.h"
#include <string.h>
#include <stdio.h>

int send_message(const char* message, const char* test){
   uart_flush(UART_ID);
   uart_puts(UART_ID, message);
   int success = -1;
   int status = -1;
   char buffer[BUFFER_SIZE];
   while(success == -1){
      status = uart_read_line_timeout(UART_ID, buffer, BUFFER_SIZE, TIMEOUT);
      printf("step %s\n", buffer);
      if (status == 0 && strcmp(buffer, test) == 0) {
         success = 0; 
      }else if(status == 1){
         success = 1;
      }

   }
   printf("exits %s\n", buffer);
   return success;
}
