#include <arch/bsp/irq_controller.h>

#include <stdint.h>
#include <assert.h>

// Basisadresse des ARM-Interrupt-Controllers mit Peripherie-Offset
#define IRQ_CONTROLLER_BASE (0x7E00B000 - 0x3F000000 + 0x200)

#define TIMER0_IRQ_BIT 0
#define TIMER1_IRQ_BIT 1
#define TIMER2_IRQ_BIT 2
#define TIMER3_IRQ_BIT 3
#define UART_IRQ_BIT 57

struct irq_controller {
    unsigned int IRQ_BASIC_PENDING;  
    unsigned int IRQ_PENDING_1;      
    unsigned int IRQ_PENDING_2;      
    unsigned int FIQ_CONTROL;        
    unsigned int ENABLE_IRQS_1;      
    unsigned int ENABLE_IRQS_2;      
    unsigned int ENABLE_BASIC_IRQS;  
    unsigned int DISABLE_IRQS_1;     
    unsigned int DISABLE_IRQS_2;     
    unsigned int DISABLE_BASIC_IRQS; 
};

static volatile struct irq_controller * const irq_controller = (struct irq_controller *)IRQ_CONTROLLER_BASE;

// Frage: Was ist mit FIQ? Aktivieren oder nicht aktivieren? Wenn ja welche Source setzen? 

void irq_controller_enable_timer_interrupt(uint32_t timer_id) {
    assert(timer_id <= 3);
    switch (timer_id) {
        case 0:
            irq_controller->ENABLE_IRQS_1 |= (1U << TIMER0_IRQ_BIT);
            break;
        case 1:
            irq_controller->ENABLE_IRQS_1 |= (1U << TIMER1_IRQ_BIT);
            break;
        case 2:
            irq_controller->ENABLE_IRQS_1 |= (1U << TIMER2_IRQ_BIT);
            break;
        case 3:
            irq_controller->ENABLE_IRQS_1 |= (1U << TIMER3_IRQ_BIT);
            break;
    }
}

void irq_controller_enable_uart_interrupt() {
    irq_controller->ENABLE_IRQS_2 |= (1U << (UART_IRQ_BIT - 32));
}

bool irq_controller_is_timer_interrupt_pending(uint32_t timer_id) {
    assert(timer_id <= 3);
    switch (timer_id) {
        case 0:
            return irq_controller->IRQ_PENDING_1 & (1U << TIMER0_IRQ_BIT);
        case 1:
            return irq_controller->IRQ_PENDING_1 & (1U << TIMER1_IRQ_BIT);
        case 2:
            return irq_controller->IRQ_PENDING_1 & (1U << TIMER2_IRQ_BIT);
        case 3:
            return irq_controller->IRQ_PENDING_1 & (1U << TIMER3_IRQ_BIT);
        default:
            return false;
    }
}

bool irq_controller_is_uart_interrupt_pending() {
    return (irq_controller->IRQ_PENDING_2 & (1U << (UART_IRQ_BIT - 32)));
}


