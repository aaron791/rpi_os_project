#ifndef _ARCH_CPU_CPU_STATE_PRINT_H
#define _ARCH_CPU_CPU_STATE_PRINT_H

#include <stdbool.h>    
#include <stdint.h>     

#include <arch/cpu/cpu_mode_registers.h>

void print_psr(uint32_t psr, bool is_spsr);
void print_cp15_dfsr(const char* dfsr_description, uint32_t data_fault_status_register, uint32_t data_fault_address_register);
void print_cp15_ifsr(const char* ifsr_description, uint32_t instruction_fault_status_register, uint32_t instruction_fault_address_register);
void print_exception_infos(all_mode_regs_t all_mode_regs, const char* exception_name, uint32_t* saved_stack, bool is_data_abort, bool is_prefetch_abort, const char* description, uint32_t fault_status_register, uint32_t fault_address_register);

#endif 