#include <arch/bsp/uart.h>

#include <stddef.h>

#include <config.h>

#include <kernel/scheduler.h>
#include <kernel/process.h>

#include <arch/bsp/irq_controller.h>
#include <arch/bsp/systimer.h>
#include <arch/bsp/mmu.h>

#include <arch/cpu/cpu_mode_registers.h>

#include <lib/kprintf.h>

void main [[gnu::weak]] (void) {
    while (1); // Dummy-Funktion
}

void start_kernel [[noreturn]] (void) {
    cpsr_enable_irq();

    // uart 
    irq_controller_enable_uart_interrupt();
    uart_init();   
    
    // mmu
    mmu_init();

    // process
    process_init();

    // systimer 
    irq_controller_enable_timer_interrupt(1);
    systimer_set_compare_interrupt_flag(1, false);
    systimer_set_timer(1, TIMER_INTERVAL);

    kprintf("=== Betriebssystem gestartet ===\n");
    test_kernel();
    
    scheduler_thread_create((void (*)(void*)) main, NULL, 0);
    scheduler_start();

    while(1);
}

