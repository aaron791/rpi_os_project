#include <arch/cpu/cp15_registers.h>

////////////////////////////////////////////////
//////////////// dfsr und ifsr /////////////////
////////////////////////////////////////////////

static const char* dfsr_fault_lookup[] = {
    "No function, reset value",           // 0b00000
    "Alignment fault",                    // 0b00001
    "Debug event fault",                  // 0b00010
    "Access Flag fault on Section",       // 0b00011
    "Cache maintenance operation fault",  // 0b00100
    "Translation fault on Section",       // 0b00101
    "Access Flag fault on Page",          // 0b00110
    "Translation fault on Page",          // 0b00111
    "Precise External Abort",             // 0b01000
    "Domain fault on Section",            // 0b01001
    "No function",                        // 0b01010
    "Domain fault on Page",               // 0b01011
    "External abort on Section",          // 0b01100
    "Permission fault on Section",        // 0b01101
    "External abort on Page",             // 0b01110
    "Permission fault on Page",           // 0b01111
    "No function",                        // 0b10000
    "No function",                        // 0b10001
    "Imprecise External Abort",           // 0b10010
    "No function",                        // 0b10011
    "No function",                        // 0b10100
    "No function",                        // 0b10101
    "No function",                        // 0b10110
    "No function",                        // 0b10111
    "No function",                        // 0b11000
    "No function",                        // 0b11001
    "No function",                        // 0b11010
    "No function",                        // 0b11011
    "No function",                        // 0b11100
    "No function",                        // 0b11101
    "No function",                        // 0b11110
    "No function"                         // 0b11111
};

static const char* ifsr_fault_lookup[] = {
    "No function, reset value",           // 0b00000
    "No function",                        // 0b00001
    "Debug event fault",                  // 0b00010
    "Access Flag fault on Section",       // 0b00011
    "No function",                        // 0b00100
    "Translation fault on Section",       // 0b00101
    "Access Flag fault on Page",          // 0b00110
    "Translation fault on Page",          // 0b00111
    "Precise External Abort",             // 0b01000
    "Domain fault on Section",            // 0b01001
    "No function",                        // 0b01010
    "Domain fault on Page",               // 0b01011
    "External abort on Section",          // 0b01100
    "Permission fault on Section",        // 0b01101
    "External abort on Page",             // 0b01110
    "Permission fault on Page",           // 0b01111
    "No function",                        // 0b10000
    "No function",                        // 0b10001
    "No function",                        // 0b10010
    "No function",                        // 0b10011
    "No function",                        // 0b10100
    "No function",                        // 0b10101
    "No function",                        // 0b10110
    "No function",                        // 0b10111
    "No function",                        // 0b11000
    "No function",                        // 0b11001
    "No function",                        // 0b11010
    "No function",                        // 0b11011
    "No function",                        // 0b11100
    "No function",                        // 0b11101
    "No function",                        // 0b11110
    "No function"                         // 0b11111
};

const char* cp15_get_dfsr_status(void) {
    uint32_t dfsr = cp15_read_dfsr();     
    uint32_t fault_source = dfsr & 0b11111;
    return dfsr_fault_lookup[fault_source]; 
}

const char* cp15_get_ifsr_status(void) {
    uint32_t dfsr = cp15_read_ifsr();     
    uint32_t fault_source = dfsr & 0b11111;
    return ifsr_fault_lookup[fault_source]; 
}

uint32_t cp15_read_dfsr(void) {
    uint32_t dfsr_value;
    asm volatile(
        "mrc p15, 0, %0, c5, c0, 0"  
        : "=r"(dfsr_value)           
    );
    return dfsr_value;
}

uint32_t cp15_read_dfar(void) {
    uint32_t dfar_value;
    asm volatile(
        "mrc p15, 0, %0, c6, c0, 0"  
        : "=r"(dfar_value)           
    );
    return dfar_value;              
}

uint32_t cp15_read_ifsr(void) {
    uint32_t ifsr_value;
    asm volatile(
        "mrc p15, 0, %0, c5, c0, 1"  
        : "=r"(ifsr_value)           
    );
    return ifsr_value;               
}

uint32_t cp15_read_ifar(void) {
    uint32_t ifar_value;
    asm volatile(
        "mrc p15, 0, %0, c6, c0, 2"  
        : "=r"(ifar_value)           
    );
    return ifar_value;               
}

////////////////////////////////////////////////
//////////////////// MMU ///////////////////////
////////////////////////////////////////////////

void cp15_set_l1_base_address(uint32_t l1_table_addr) {
    uint32_t ttbr0 = (l1_table_addr & 0xFFFFC000);
    asm volatile("MCR p15, 0, %0, c2, c0, 0" : : "r"(ttbr0)); 
}

void cp15_set_dacr() {
    uint32_t dacr = 0b00000000000000000000000000000001;  
    asm volatile("MCR p15, 0, %0, c3, c0, 0" : : "r"(dacr));
}

void cp15_configure_ttbcr_for_32bit() {
    uint32_t ttbcr = 0;
    asm volatile("MCR p15, 0, %0, c2, c0, 2" : : "r"(ttbcr)); 
}

void cp15_enable_mmu_disable_cache() {
    uint32_t sctlr;
    asm volatile("MRC p15, 0, %0, c1, c0, 0" : "=r"(sctlr));  
    sctlr |= (1 << 0);      // Setzt das MMU Enable Bit (Bit 0)
    sctlr &= ~(1 << 12);    // Deaktiviert den I-Cache (Instruction Cache)
    sctlr &= ~(1 << 2);     // Deaktiviert den C-Cache (Data Cache)
    asm volatile("MCR p15, 0, %0, c1, c0, 0" : : "r"(sctlr));
}

void cp15_flush_tlb() {
    asm volatile ("mcr p15, 0, %0, c8, c7, 0" : : "r" (0) : "memory");
}