#include <arch/cpu/irq_handlers/reset_handler.h>

#include <lib/kprintf.h>

void reset_handler_c(void) {
    kprintf("reset_handler\n");
    while (1) {
        // anhalten
    }
}