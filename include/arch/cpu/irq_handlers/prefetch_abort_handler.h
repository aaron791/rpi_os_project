#ifndef _ARCH_CPU_PREFETCH_ABORT_HANDLER_H
#define _ARCH_CPU_PREFETCH_ABORT_HANDLER_H

#include <stdint.h>

void prefetch_abort_handler_c(uint32_t* saved_stack);

#endif