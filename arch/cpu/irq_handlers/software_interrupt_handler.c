#include <arch/cpu/irq_handlers/software_interrupt_handler.h>

#include <stdint.h>

#include <kernel/scheduler.h>

#include <arch/bsp/uart.h>

#include <arch/cpu/cpu_mode_registers.h>
#include <arch/cpu/cpu_state_print.h>

#include <lib/kprintf.h>

void software_interrupt_handler_c(uint32_t* saved_stack) {
    cpsr_disable_irq();

    uint32_t syscall_number = saved_stack[0]; 
    uint32_t arg1 = saved_stack[1];          
    uint32_t arg2 = saved_stack[2];          
    uint32_t arg3 = saved_stack[3];  

    // Systemaufruf vom Benutzermodus
    if(get_curr_spsr_mode() == PSR_USR){
        
        switch (syscall_number) {
            case 0: // exit
                scheduler_quit_current_thread(saved_stack);
                return;

            case 1: // create_thread
                scheduler_thread_create((void (*)(void *))arg1, (void *)arg2, arg3);
                scheduler_next_if_idle(saved_stack);
                return;

            case 2: // getc
                if(uart_buffer_is_empty()){
                    scheduler_block_current_thread_for_getc(saved_stack);
                    return;
                }

                char c = uart_getc_from_buffer();
                saved_stack[0] = (uint32_t)c;
                return;

            case 3: // putc
                uart_putc((char)arg1);
                return;

            case 4: // sleep
                scheduler_block_current_thread_for_cycles(saved_stack, arg1);
                return;

            default: // unbekannter Systemaufruf
                kprintf("\n\n");
                kprintf("Unbekannter Syscall: %u\n", syscall_number);
                {
                    all_mode_regs_t all_mode_regs = get_all_mode_regs();  
                    print_exception_infos(all_mode_regs, "Software Interrupt", saved_stack, false, false, "", 0, 0);
                }
                kprintf("\n");
                scheduler_quit_current_thread(saved_stack);
                return;
        }

    } else {
        // Systemaufruf vom privilegierten Modus
        switch (syscall_number) {
            case 1: // start scheduler
                scheduler_next(saved_stack);
                return;
                
            default: // unbekannter Systemaufruf
                kprintf("\n\n");
                kprintf("Unbekannter Syscall: %u\n", syscall_number);
                
                all_mode_regs_t all_mode_regs = get_all_mode_regs();  
                print_exception_infos(all_mode_regs, "Software Interrupt", saved_stack, false, false, "", 0, 0);
                kprintf("\n");

                while (1) {
                    // anhalten
                }
        }
    }    
}