#ifndef _ARCH_BSP_UART_H
#define _ARCH_BSP_UART_H

#include <stdbool.h>

void uart_init(void);
char uart_getc(void);
void uart_putc(char c);

bool uart_buffer_is_empty(void);
void uart_write_to_buffer(char c);
char uart_getc_from_buffer(void);

bool uart_is_rx_interrupt_pending(void);
void uart_clear_rx_interrupt(void);

#endif 
