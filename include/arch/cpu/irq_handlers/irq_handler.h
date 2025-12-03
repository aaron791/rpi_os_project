#ifndef _ARCH_CPU_IRQ_HANDLER_H
#define _ARCH_CPU_IRQ_HANDLER_H

#include <stdint.h>

void irq_handler_c(uint32_t* saved_stack);

#endif