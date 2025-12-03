#ifndef _ARCH_BSP_IRQ_CONTROLLER_H
#define _ARCH_BSP_IRQ_CONTROLLER_H

#include <stdint.h>
#include <stdbool.h>

void irq_controller_enable_timer_interrupt(uint32_t timer_id);
void irq_controller_enable_uart_interrupt();

bool irq_controller_is_timer_interrupt_pending(uint32_t timer_id);
bool irq_controller_is_uart_interrupt_pending();

#endif 