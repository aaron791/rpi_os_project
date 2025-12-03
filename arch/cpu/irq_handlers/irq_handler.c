#include <arch/cpu/irq_handlers/irq_handler.h>

#include <stdint.h>
#include <stddef.h>

#include <kernel/scheduler.h>

#include <arch/bsp/irq_controller.h>
#include <arch/bsp/systimer.h>
#include <arch/bsp/uart.h>

#include <arch/cpu/cpu_mode_registers.h>
#include <arch/cpu/cpu_state_print.h>

#include <lib/kprintf.h>

#include <config.h>

extern uint32_t _text_user_start;
extern uint32_t _text_kernel_start;

void irq_handler_c(uint32_t* saved_stack) {

    // Systimer 1 Interrupt
    if (irq_controller_is_timer_interrupt_pending(1)) {
        kprintf("!");

        systimer_set_compare_interrupt_flag(1, false);
        systimer_set_timer(1, TIMER_INTERVAL);
        cpsr_enable_irq();
        return;
    }

    // Systimer 3 Interrupt 
    if(irq_controller_is_timer_interrupt_pending(3)) {
        scheduler_schedule(saved_stack);
        cpsr_enable_irq();
        return;
    }

    // UART-Interrupt
    if (irq_controller_is_uart_interrupt_pending()) {
        if (uart_is_rx_interrupt_pending()) {

            char received_char = uart_getc();

            switch (received_char) {
                
                #pragma GCC diagnostic push
                #pragma GCC diagnostic ignored "-Wpedantic"
                #pragma GCC diagnostic ignored "-Wnull-dereference"

                case 'N':
                    kprintf("\nLesender Zugriff auf Null-Pointer!\n");
                    // cppcheck-suppress nullPointer
                    volatile int read_value = *((volatile int *) NULL);
                    (void)read_value; // Dummy-Nutzung, um die Warnung zu vermeiden
                    
                    return;
                
                case 'P': 
                    kprintf("\nSprung auf Null-Pointer!\n");
                    
                    ((void (*)(void)) NULL)();

                    return;
                
                case 'C':
                    kprintf("\nSchreibender Zugriff auf eigenen Code!\n");

                    *(volatile uint32_t *)&_text_kernel_start = 0xDEADBEEF;

                    return;

                case 'U':
                    kprintf("\nLesender Zugriff auf nicht zugeordnete Adresse!\n");

                    volatile uint32_t *invalid_addr = (uint32_t *)0xDEADBEEF;
                    volatile uint32_t invalid_value = *invalid_addr;
                    (void)invalid_value; // Dummy-Nutzung, um die Warnung zu vermeiden

                    return; 
                
                case 'X':
                    kprintf("\nSprung auf User Code!\n");

                    void (*user_func)() = (void (*)())&_text_user_start;
                    user_func();

                    return;

                default:
                    break;  

                #pragma GCC diagnostic pop
            }
            
            int successful = scheduler_update_getc_waiting_queue(received_char);
            if(successful) {
                scheduler_next_if_idle(saved_stack);
            }
            else {
                uart_write_to_buffer(received_char);
            }
            cpsr_enable_irq();
            return;
            
        }
    }

}