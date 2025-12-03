#ifndef _ARCH_CPU_CP15_REGISTERS_H
#define _ARCH_CPU_CP15_REGISTERS_H

#include <stdint.h>

uint32_t cp15_read_dfsr(void);
uint32_t cp15_read_dfar(void);
uint32_t cp15_read_ifsr(void);
uint32_t cp15_read_ifar(void);
const char* cp15_get_dfsr_status(void);
const char* cp15_get_ifsr_status(void);

void cp15_set_l1_base_address(uint32_t l1_table_addr);
void cp15_set_dacr(void);
void cp15_configure_ttbcr_for_32bit(void);
void cp15_enable_mmu_disable_cache(void);
void cp15_flush_tlb(void);

#endif // _ARCH_CPU_CP15_REGISTERS_H
