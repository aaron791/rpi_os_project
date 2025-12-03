#ifndef _ARCH_CPU_FIQ_HANDLER_H
#define _ARCH_CPU_FIQ_HANDLER_H

#include <stdint.h>

void fiq_handler_c(uint32_t* saved_stack);

#endif