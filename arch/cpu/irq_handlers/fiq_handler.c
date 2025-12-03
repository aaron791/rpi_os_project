#include <arch/cpu/irq_handlers/fiq_handler.h>

#include <stdint.h>

#include <lib/kprintf.h>

void fiq_handler_c(uint32_t* saved_stack) {
    uint32_t exception_source_addr = saved_stack[13];
    kprintf("fiq_handler\n");
    kprintf("Exception source address: 0x%08x\n", exception_source_addr);
    while (1) {
        // anhalten
    }
}