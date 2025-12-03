#ifndef _ARCH_CPU_SOFTWARE_INTERRUPT_HANDLER_H
#define _ARCH_CPU_SOFTWARE_INTERRUPT_HANDLER_H

#include <stdint.h>

void software_interrupt_handler_c(uint32_t* saved_stack);

#endif