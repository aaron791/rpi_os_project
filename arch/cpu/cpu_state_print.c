#include <arch/cpu/cpu_state_print.h>

#include <stdbool.h>
#include <stdint.h>

#include <arch/cpu/cpu_mode_registers.h>

#include <lib/kprintf.h>


char check_bit(uint32_t psr, uint32_t mask, char flag_char) {
    return (psr & mask) ? flag_char : '_';
}

const char* get_mode_name(uint32_t psr) {
    switch (psr & 0x1F) {
        case 0b10000: return "      User";
        case 0b10001: return "       FIQ";
        case 0b10010: return "       IRQ";
        case 0b10011: return "Supervisor";
        case 0b10111: return "     Abort";
        case 0b11011: return " Undefined";
        case 0b11111: return "    System";
        default: return      "   Invalid";
    }
}

void print_psr(uint32_t psr, bool is_spsr) {
    kprintf("%c%c%c%c %c %c%c%c",
        check_bit(psr, (1U << 31), 'N'), 
        check_bit(psr, (1U << 30), 'Z'), 
        check_bit(psr, (1U << 29), 'C'), 
        check_bit(psr, (1U << 28), 'V'), 
        is_spsr ? check_bit(psr, (1U << 9), 'E') : '_', 
        check_bit(psr, (1U << 7), 'I'), 
        check_bit(psr, (1U << 6), 'F'), 
        check_bit(psr, (1U << 5), 'T')  
    );

    const char* mode_name = get_mode_name(psr);
    kprintf(" %s", mode_name);
    kprintf(" 0x%08x", psr);
}

void print_cp15_dfsr(const char* dfsr_description, uint32_t data_fault_status_register, uint32_t data_fault_address_register){
    

    kprintf("Data Fault Status Register: 0x%08x -> %s\n", data_fault_status_register, dfsr_description);
    kprintf("Data Fault Adress Register: 0x%08x\n", data_fault_address_register);
}

void print_cp15_ifsr(const char* ifsr_description, uint32_t instruction_fault_status_register, uint32_t instruction_fault_address_register){
    
    kprintf("Instruction Fault Status Register: 0x%08x -> %s\n", instruction_fault_status_register, ifsr_description);
    kprintf("Instruction Fault Adress Register: 0x%08x\n", instruction_fault_address_register);
}

void print_exception_infos(all_mode_regs_t all_mode_regs, const char* exception_name, uint32_t* saved_stack, bool is_data_abort, bool is_prefetch_abort, const char* description, uint32_t fault_status_register, uint32_t fault_address_register) {
    kprintf("############ EXCEPTION ############\n");
    uint32_t exception_source_addr = saved_stack[13];
    kprintf("%s an Adresse: 0x%08x\n", exception_name, exception_source_addr);

    if(is_data_abort) {
        print_cp15_dfsr(description, fault_status_register, fault_address_register);
    }

    if(is_prefetch_abort) {
        print_cp15_ifsr(description, fault_status_register, fault_address_register);
    }

    
    kprintf("\n>> Registerschnappschuss <<\n");
    kprintf("R0: 0x%08x R5: 0x%08x R10: 0x%08x\n", saved_stack[0], saved_stack[5], saved_stack[10]);
    kprintf("R1: 0x%08x R6: 0x%08x R11: 0x%08x\n", saved_stack[1], saved_stack[6], saved_stack[11]);
    kprintf("R2: 0x%08x R7: 0x%08x R12: 0x%08x\n", saved_stack[2], saved_stack[7], saved_stack[12]);
    kprintf("R3: 0x%08x R8: 0x%08x\n", saved_stack[3], saved_stack[8]);
    kprintf("R4: 0x%08x R9: 0x%08x\n", saved_stack[4], saved_stack[9]);
 
    kprintf("\n>> Modusspezifische Register <<\n");
    kprintf("User/System | LR: 0x%08x | SP: 0x%08x | CPSR: ", all_mode_regs.usr_regs.lr, all_mode_regs.usr_regs.sp);
    print_psr(all_mode_regs.usr_regs.psr, false);
    kprintf("\nIRQ         | LR: 0x%08x | SP: 0x%08x | SPSR: ", all_mode_regs.irq_regs.lr, all_mode_regs.irq_regs.sp);
    print_psr(all_mode_regs.irq_regs.psr, true);
    kprintf("\nAbort       | LR: 0x%08x | SP: 0x%08x | SPSR: ", all_mode_regs.abt_regs.lr, all_mode_regs.abt_regs.sp);
    print_psr(all_mode_regs.abt_regs.psr, true);
    kprintf("\nUndefined   | LR: 0x%08x | SP: 0x%08x | SPSR: ", all_mode_regs.und_regs.lr, all_mode_regs.und_regs.sp);
    print_psr(all_mode_regs.und_regs.psr, true);
    kprintf("\nSupervisor  | LR: 0x%08x | SP: 0x%08x | SPSR: ", all_mode_regs.svc_regs.lr, all_mode_regs.svc_regs.sp);
    print_psr(all_mode_regs.svc_regs.psr, true);
    kprintf("\n");
}