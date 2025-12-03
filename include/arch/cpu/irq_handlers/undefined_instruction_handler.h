#ifndef _ARCH_CPU_UNDEFINED_INSTRUCTION_HANDLER_H
#define _ARCH_CPU_UNDEFINED_INSTRUCTION_HANDLER_H

#include <stdint.h>

void undefined_instruction_handler_c(uint32_t* saved_stack);

#endif