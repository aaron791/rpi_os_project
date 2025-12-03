#include <arch/cpu/irq_handlers/undefined_instruction_handler.h>

#include <stdint.h>

#include <kernel/scheduler.h>

#include <arch/cpu/cpu_mode_registers.h>
#include <arch/cpu/cpu_state_print.h>

#include <lib/kprintf.h>

void undefined_instruction_handler_c(uint32_t* saved_stack) {
    all_mode_regs_t all_mode_regs = get_all_mode_regs();
    kprintf("\n");
    print_exception_infos(all_mode_regs, "Undefined Instruction", saved_stack, false, false, "", 0, 0);
    kprintf("\n");

    if(get_curr_spsr_mode() == PSR_USR){
        scheduler_quit_current_thread(saved_stack);
        return;
    }

    while (1) {
        // anhalten
    }
}