#include <arch/cpu/irq_handlers/prefetch_abort_handler.h>

#include <stdint.h>

#include <kernel/scheduler.h>

#include <arch/cpu/cp15_registers.h>
#include <arch/cpu/cpu_mode_registers.h>
#include <arch/cpu/cpu_state_print.h>

#include <lib/kprintf.h>

void prefetch_abort_handler_c(uint32_t* saved_stack) {
    all_mode_regs_t all_mode_regs = get_all_mode_regs();

    const char* ifsr_description = cp15_get_ifsr_status();
    uint32_t instruction_fault_status_register = cp15_read_ifsr();
    uint32_t instruction_fault_address_register = cp15_read_ifar();

    kprintf("\n");
    print_exception_infos(all_mode_regs, "Prefetch Abort", saved_stack, false, true, ifsr_description, instruction_fault_status_register, instruction_fault_address_register);
    kprintf("\n");

    if(get_curr_spsr_mode() == PSR_USR){
        scheduler_quit_current_thread(saved_stack);
        return;
    }

    while (1) {
       // anhalten
    }
}