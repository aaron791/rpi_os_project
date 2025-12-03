#ifndef _ARCH_BSP_MMU_H
#define _ARCH_BSP_MMU_H

#define L1_TABLE_SIZE 4096
#define L2_TABLE_SIZE 256  
#define NUM_L2_TABLES 32


#define XN_ON 1
#define XN_OFF 0

#define PXN_ON 1
#define PXN_OFF 0

#define AP_NO_NO          (0b000) // No Access (System) - No Access (User)
#define AP_RW_NO          (0b001) // Read/Write (System) - No Access (User)
#define AP_RO_NO          (0b101) // Read-Only (System) - No Access (User)
#define AP_RO_RO          (0b111) // Read-Only (System) - Read-Only (User)
#define AP_RW_RO          (0b010) // Read/Write (System) - Read-Only (User)
#define AP_RW_RW          (0b011) // Read/Write (System) - Read/Write (User)


#include <stdint.h>

#define COPY_USER_STACK        0x02000000
#define COPY_USER_BSS_ADDRESS  0x02100000
#define COPY_USER_DATA_ADDRESS 0x02200000

extern uint32_t _text_kernel_start;
extern uint32_t _text_kernel_end;

extern uint32_t _text_user_start;
extern uint32_t _text_user_end;

extern uint32_t _rodata_kernel_start;
extern uint32_t _rodata_kernel_end;

extern uint32_t _rodata_user_start;
extern uint32_t _rodata_user_end;

extern uint32_t _data_kernel_start;
extern uint32_t _data_kernel_end;

extern uint32_t _data_user_start;
extern uint32_t _data_user_end;

extern uint32_t _bss_kernel_start;
extern uint32_t _bss_kernel_end;

extern uint32_t _bss_user_start;
extern uint32_t _bss_user_end;

// kernel stacks
extern uint32_t _stacks_kernel_start;
extern uint32_t _stacks_kernel_end;

extern uint32_t _guard_page_1_start;
extern uint32_t _stack_supervisor_start;
extern uint32_t _guard_page_2_start;
extern uint32_t _stack_irq_start;
extern uint32_t _guard_page_3_start;
extern uint32_t _stack_abort_start;
extern uint32_t _guard_page_4_start;
extern uint32_t _stack_undefined_start;
extern uint32_t _guard_page_5_start;

extern uint32_t _stack_supervisor_top;
extern uint32_t _stack_irq_top;
extern uint32_t _stack_abort_top;
extern uint32_t _stack_undefined_top;

// user stacks
extern uint32_t _stacks_user_start;
extern uint32_t _stacks_user_end;

extern uint32_t _user_guard_page_before_start;
extern uint32_t _user_stack_start;
extern uint32_t _stack_user_top;
extern uint32_t _user_guard_page_after_start;

// adress spaces
extern uint32_t _address_spaces_base;
extern uint32_t _address_spaces_start;
extern uint32_t _address_spaces_end;


typedef union {
    uint32_t raw; 
    struct {
        uint32_t PXN : 1;            // Execute Never (PXN) [0] (setzt das 0-bit)
        uint32_t SBO : 1;            // should be one (immer 1) [1]
        uint32_t B : 1;              // Bufferable (B) [2]
        uint32_t C : 1;              // Cacheable (C) [3]
        uint32_t XN : 1;             // Execute Never (XN) [4]
        uint32_t Domain : 4;         // Domain [8:5]
        uint32_t IMPL : 1;           // Implementer Defined (IMPL) [9] (Must be Zero)
        uint32_t AP1 : 2;            // Access Permission [1:0] [11:10]
        uint32_t TEX : 3;            // Memory Type Extension (TEX) [14:12]
        uint32_t AP2 : 1;            // Access Permission [2] [15]
        uint32_t S : 1;              // Shared (S) [16]
        uint32_t nG : 1;             // nG (Not Global) [17]
        uint32_t SBZ : 1;            // [18] should be zero (immer 0) 
        uint32_t NS : 1;             // [19] Non-Secure (NS) 
        uint32_t base_address : 12;  // [31:20] Basisadresse der Sektion
    } l1_section_entry; 
    struct {
        uint32_t SBO : 1;            // Sollte immer 1 sein (SBO) [0]
        uint32_t SBZ1 : 1;           // Sollte immer 0 sein (SBZ) [1]
        uint32_t PXN : 1;            // PXN [2] (Privilege Execute Never)
        uint32_t NS : 1;             // Non-Secure (NS) [3]
        uint32_t SBZ2 : 1;           // Sollte immer 0 sein (SBZ) [4]
        uint32_t Domain : 4;         // Domain [8:5]
        uint32_t IMPL : 1;           // Implementierungsbereich [9] (immer 0)
        uint32_t base_address : 22;  // Basisadresse der L2-Tabelle [31:10]
    } l2_table_entry; 
} l1_table_t;


typedef union {
    uint32_t raw; 
    struct {
        uint32_t XN : 1;             // XN [0] (Execute Never)   
        uint32_t SBO : 1;            // Sollte immer 1 sein (SBO) [1]
        uint32_t B : 1;              // Bufferable (B) [2]
        uint32_t C : 1;              // Cacheable (C) [3]
        uint32_t AP1 : 2;            // Access Permission (AP) [4:5]
        uint32_t TEX : 3;            // Memory Type Extension (TEX) [6:8]
        uint32_t AP2 : 1;            // Access Permission Extended (APX) [9]
        uint32_t S : 1;              // Shared (S) [10]
        uint32_t nG : 1;             // Not Global (NG) [11]
        uint32_t base_address : 20;  // Basisadresse (oberste Bits) [12:31]
    } l2_small_page_entry; 
} l2_table_t;

void mmu_init(void);
void create_l1_entry(uint32_t virtual_address, uint32_t physical_address, uint32_t AP2, uint32_t AP1, uint32_t XN, uint32_t PXN);
void create_l2_entry(uint32_t virtual_address, uint32_t physical_address, uint32_t l2_table_id, uint32_t AP2, uint32_t AP1, uint32_t XN, uint32_t PXN);

#endif