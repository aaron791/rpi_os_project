#include <arch/bsp/mmu.h>

#include <stdint.h>

#include <lib/kprintf.h>

#include <kernel/diagnose_mmu.h>

#include <arch/cpu/cp15_registers.h>

static l1_table_t l1_table[L1_TABLE_SIZE] __attribute__((aligned(0x4000)));
static l2_table_t l2_tables[NUM_L2_TABLES][L2_TABLE_SIZE] __attribute__((aligned(0x400)));;

////////////////////////////////////////////////////
/////////////////// L1 Tabelle /// /////////////////
////////////////////////////////////////////////////

static void mmu_init_l1_table(void) {
    for (uint32_t i = 0; i < L1_TABLE_SIZE; i++) {
        l1_table[i].raw = 0;
    }
}

void create_l1_entry(uint32_t virtual_address, uint32_t physical_address, uint32_t AP2, uint32_t AP1, uint32_t XN, uint32_t PXN) {
    // Die virtuelle Adresse ist wie folgt aufgebaut:
    //      Bits 31-20 (0x123)  = Index der L1-Tabelle
    //      Bits 19-0 (0x00000) = Offset (bei uns null)
    
    if (virtual_address & 0xFFFFF) {
        kprintf("Error: Virtual address %p is not aligned to 1 MB boundary!\n", virtual_address);
        return;
    }

    if (physical_address & 0xFFFFF) {
        kprintf("Error: Physical address %p is not aligned to 1 MB boundary!\n", physical_address);
        return;
    }

    uint32_t l1_index = virtual_address >> 20;

    // configure L1 entry
    l1_table[l1_index].l1_section_entry.PXN = PXN;
    l1_table[l1_index].l1_section_entry.SBO = 1;
    l1_table[l1_index].l1_section_entry.B = 0;
    l1_table[l1_index].l1_section_entry.C = 0;
    l1_table[l1_index].l1_section_entry.XN = XN;
    l1_table[l1_index].l1_section_entry.Domain = 0;
    l1_table[l1_index].l1_section_entry.IMPL = 0;
    l1_table[l1_index].l1_section_entry.AP1 = AP1;
    l1_table[l1_index].l1_section_entry.TEX = 0;
    l1_table[l1_index].l1_section_entry.AP2 = AP2;
    l1_table[l1_index].l1_section_entry.S = 0;
    l1_table[l1_index].l1_section_entry.nG = 0;
    l1_table[l1_index].l1_section_entry.SBZ = 0;
    l1_table[l1_index].l1_section_entry.NS = 0;
    l1_table[l1_index].l1_section_entry.base_address = physical_address >> 20;

    cp15_flush_tlb();
    kprintf("L1 table entry created for virtual address %p, physical address %p\n", 
            virtual_address, physical_address);
}

static void map_section_to_l1(uint32_t* start_label, uint32_t* end_label, uint32_t AP2, uint32_t AP1, uint32_t XN, uint32_t PXN) {
    uint32_t start_addr = (uint32_t)start_label;
    uint32_t end_addr = (uint32_t)end_label;

    if (start_addr == end_addr) return;

    uint32_t start_index = start_addr >> 20;
    uint32_t end_index = end_addr >> 20;

    for (uint32_t i = start_index; i <= end_index; i++) {
        create_l1_entry(i << 20, i << 20, AP2, AP1, XN, PXN);
    }
}

////////////////////////////////////////////////////
/////////////////// L2 Tabelle /// /////////////////
////////////////////////////////////////////////////


static void mmu_init_l2_table(void){
    for (int i = 0; i < 32; i++) {
        for (int j = 0; j < L2_TABLE_SIZE; j++) {
            l2_tables[i][j].raw = 0;
        }
    }
}

void create_l2_entry(uint32_t virtual_address, uint32_t physical_address, uint32_t l2_table_id, uint32_t AP2, uint32_t AP1, uint32_t XN, uint32_t PXN) {
    // Die virtuelle Adresse ist wie folgt aufgebaut:
    //      Bits 31-20 (0x123) = Index der L1-Tabelle
    //      Bits 19-12 (0x11)  = Index der L2-Tabelle
    //      Bits 11-0  (0x000) = Offset (bei uns null)

    if (virtual_address & 0xFFF) {
        kprintf("Error: Virtual address %p is not aligned to 4 KB boundary!\n", virtual_address);
        return;
    }
    
    if (physical_address & 0xFFF) {
        kprintf("Error: Physical address %p is not aligned to 4 KB boundary!\n", physical_address);
        return;
    }

    uint32_t l1_index = virtual_address >> 20;
    uint32_t l2_index = (virtual_address >> 12) & 0xFF;

    // configure L2 entry
    l2_tables[l2_table_id][l2_index].l2_small_page_entry.XN = XN;
    l2_tables[l2_table_id][l2_index].l2_small_page_entry.SBO = 1;
    l2_tables[l2_table_id][l2_index].l2_small_page_entry.B = 0;
    l2_tables[l2_table_id][l2_index].l2_small_page_entry.C = 0;
    l2_tables[l2_table_id][l2_index].l2_small_page_entry.AP1 = AP1;
    l2_tables[l2_table_id][l2_index].l2_small_page_entry.TEX = 0;
    l2_tables[l2_table_id][l2_index].l2_small_page_entry.AP2 = AP2;
    l2_tables[l2_table_id][l2_index].l2_small_page_entry.S = 0;
    l2_tables[l2_table_id][l2_index].l2_small_page_entry.nG = 0;
    l2_tables[l2_table_id][l2_index].l2_small_page_entry.base_address = physical_address >> 12;

    // configure L1 entry
    uint32_t l2_table_base_address = (uint32_t)&l2_tables[l2_table_id];

    l1_table[l1_index].l2_table_entry.SBO = 1; 
    l1_table[l1_index].l2_table_entry.SBZ1 = 0; 
    l1_table[l1_index].l2_table_entry.PXN = PXN;
    l1_table[l1_index].l2_table_entry.NS = 0;
    l1_table[l1_index].l2_table_entry.SBZ2 = 0;
    l1_table[l1_index].l2_table_entry.Domain = 0;
    l1_table[l1_index].l2_table_entry.IMPL = 0;
    l1_table[l1_index].l2_table_entry.base_address = l2_table_base_address >> 10;

    cp15_flush_tlb();
    kprintf("L2 table entry created for virtual address %p, physical address %p, L2 table ID %u\n", 
            virtual_address, physical_address, l2_table_id);
}

static uint32_t calculate_virtual_address(uint32_t l1_index, uint32_t l2_index) {
    return (l1_index << 20) | (l2_index << 12);
}

////////////////////////////////////////////////////
//////////////// Konfig Mapping ////////////////////
////////////////////////////////////////////////////

static void config_mapping(void) {
    mmu_init_l1_table();
    mmu_init_l2_table();

    // text, rodata, data, bss
    map_section_to_l1(&_text_kernel_start, &_text_kernel_end,     0b1, 0b01, 0, 0); // System-Nur-Lesen & ausführbar (Text Kernel)
    map_section_to_l1(&_text_user_start, &_text_user_end,         0b1, 0b11, 0, 1); // Beide Lesen & nur User kann ausführen (Text User) 

    map_section_to_l1(&_rodata_kernel_start, &_rodata_kernel_end, 0b1, 0b01, 1, 1); // System-Nur-Lesen & nicht ausführbar (Rodata Kernel)
    map_section_to_l1(&_rodata_user_start, &_rodata_user_end,     0b1, 0b11, 1, 1); // Beide Lesen & nicht ausführbar (Rodata User)   

    map_section_to_l1(&_data_kernel_start, &_data_kernel_end,     0b0, 0b01, 1, 1); // System-Lesen/Schreiben & nicht ausführbar (Data Kernel) 
    map_section_to_l1(&_data_user_start, &_data_user_end,         0b0, 0b11, 1, 1); // Beide Lesen/Schreiben & nicht ausführbar (Data User)   
    
    map_section_to_l1(&_bss_kernel_start, &_bss_kernel_end,       0b0, 0b01, 1, 1); // System-Lesen/Schreiben & nicht ausführbar (BSS Kernel)
    map_section_to_l1(&_bss_user_start, &_bss_user_end,           0b0, 0b11, 1, 1); // Beide Lesen/Schreiben & nicht ausführbar (BSS User)    

    // kernel stacks
    create_l1_entry((uint32_t) &_guard_page_1_start,    (uint32_t) &_guard_page_1_start,    0b0, 0b00, 1, 1); // No Access & nicht ausführbar (Guard Page 1)
    create_l1_entry((uint32_t) &_stack_supervisor_start,(uint32_t) &_stack_supervisor_start,0b0, 0b01, 1, 1); // System-Lesen/Schreiben & nicht ausführbar (Stacks Kernel)
    create_l1_entry((uint32_t) &_guard_page_2_start,    (uint32_t) &_guard_page_2_start,    0b0, 0b00, 1, 1); // No Access & nicht ausführbar (Guard Page 2)
    create_l1_entry((uint32_t) &_stack_irq_start,       (uint32_t) &_stack_irq_start,       0b0, 0b01, 1, 1); // System-Lesen/Schreiben & nicht ausführbar (Stacks Kernel)
    create_l1_entry((uint32_t) &_guard_page_3_start,    (uint32_t) &_guard_page_3_start,    0b0, 0b00, 1, 1); // No Access & nicht ausführbar (Guard Page 3)
    create_l1_entry((uint32_t) &_stack_abort_start,     (uint32_t) &_stack_abort_start,     0b0, 0b01, 1, 1); // System-Lesen/Schreiben & nicht ausführbar (Stacks Kernel)
    create_l1_entry((uint32_t) &_guard_page_4_start,    (uint32_t) &_guard_page_4_start,    0b0, 0b00, 1, 1); // No Access & nicht ausführbar (Guard Page 4)
    create_l1_entry((uint32_t) &_stack_undefined_start, (uint32_t) &_stack_undefined_start, 0b0, 0b01, 1, 1); // System-Lesen/Schreiben & nicht ausführbar (Stacks Kernel)
    create_l1_entry((uint32_t) &_guard_page_5_start,    (uint32_t) &_guard_page_5_start,    0b0, 0b00, 1, 1); // No Access & nicht ausführbar (Guard Page 5)

    // user stacks
    create_l2_entry((uint32_t)&_user_guard_page_before_start,   (uint32_t)&_user_guard_page_before_start  , 0, 0b0, 0b00, 1, 1);
    create_l2_entry((uint32_t)&_user_stack_start,               (uint32_t)&_user_stack_start              , 0, 0b0, 0b11, 1, 1);
    create_l2_entry((uint32_t)&_user_guard_page_after_start,    (uint32_t)&_user_guard_page_after_start   , 0, 0b0, 0b00, 1, 1);
    
    // copy user stacks
    create_l2_entry(COPY_USER_STACK,        (uint32_t)&_user_stack_start, 1, 0b0, 0b11, 1, 1);

    // copy bss und user data
    create_l1_entry(COPY_USER_BSS_ADDRESS,  (uint32_t)&_bss_user_start,  0b0, 0b11, 1, 1); // Beide Lesen/Schreiben & nicht ausführbar (BSS User)    
    create_l1_entry(COPY_USER_DATA_ADDRESS, (uint32_t)&_data_user_start, 0b0, 0b11, 1, 1); // Beide Lesen/Schreiben & nicht ausführbar (Data User)   

    // peripheriegeräte 
    create_l1_entry(0x3F000000, 0x3F000000, 0b0, 0b01, 1, 1); // System-Nur-Lesen & ausführbar (Peripherigeräte)
    create_l1_entry(0x3F200000, 0x3F200000, 0b0, 0b01, 1, 1); // System-Nur-Lesen & ausführbar (Peripherigeräte)
}

////////////////////////////////////////////////////
/////////////////// Konfig MMU /// /////////////////
////////////////////////////////////////////////////

static void print_labels(void) {

    kprintf("\nText Kernel Start:       %p\n", &_text_kernel_start);
    kprintf("Text Kernel End:         %p\n", &_text_kernel_end);

    kprintf("Text User Start:         %p\n", &_text_user_start);
    kprintf("Text User End:           %p\n", &_text_user_end);

    kprintf("Rodata Kernel Start:     %p\n", &_rodata_kernel_start);
    kprintf("Rodata Kernel End:       %p\n", &_rodata_kernel_end);

    kprintf("Rodata User Start:       %p\n", &_rodata_user_start);
    kprintf("Rodata User End:         %p\n", &_rodata_user_end);

    kprintf("Data Kernel Start:       %p\n", &_data_kernel_start);
    kprintf("Data Kernel End:         %p\n", &_data_kernel_end);

    kprintf("Data User Start:         %p\n", &_data_user_start);
    kprintf("Data User End:           %p\n", &_data_user_end);

    kprintf("BSS Kernel Start:        %p\n", &_bss_kernel_start);
    kprintf("BSS Kernel End:          %p\n", &_bss_kernel_end);

    kprintf("BSS User Start:          %p\n", &_bss_user_start);
    kprintf("BSS User End:            %p\n\n", &_bss_user_end);

    // Kernel Stacks
    kprintf("Stacks Kernel Start:     %p\n", &_stacks_kernel_start);
    kprintf("Stacks Kernel End:       %p\n", &_stacks_kernel_end);
    
    kprintf("Guard Page 1 Start:      %p\n", &_guard_page_1_start);
    kprintf("Stack Supervisor Start:  %p\n", &_stack_supervisor_start);
    kprintf("Stack Supervisor Top:    %p\n", &_stack_supervisor_top);

    kprintf("Guard Page 2 Start:      %p\n", &_guard_page_2_start);
    kprintf("Stack IRQ Start:         %p\n", &_stack_irq_start);
    kprintf("Stack IRQ Top:           %p\n", &_stack_irq_top);

    kprintf("Guard Page 3 Start:      %p\n", &_guard_page_3_start);
    kprintf("Stack Abort Start:       %p\n", &_stack_abort_start);
    kprintf("Stack Abort Top:         %p\n", &_stack_abort_top);

    kprintf("Guard Page 4 Start:      %p\n", &_guard_page_4_start);
    kprintf("Stack Undefined Start:   %p\n", &_stack_undefined_start);
    kprintf("Stack Undefined Top:     %p\n", &_stack_undefined_top);
    kprintf("Guard Page 5 Start:      %p\n\n", &_guard_page_5_start);

    // User Stacks
    kprintf("Stacks User Start:       %p\n", &_stacks_user_start);
    kprintf("Stacks User End:         %p\n", &_stacks_user_end);
    kprintf("Stack User Top:          %p\n\n", &_stack_user_top);

    kprintf("Adress Space Base:       %p\n", &_address_spaces_base);
    kprintf("Address Space Start:     %p\n", &_address_spaces_start);
    kprintf("Address Space End:       %p\n\n", &_address_spaces_end);

}

void mmu_init(void) {
    print_labels();
    config_mapping(); // fill L1 and L2 tables

    cp15_set_l1_base_address((uint32_t)l1_table);
    cp15_set_dacr();
    cp15_configure_ttbcr_for_32bit();
    cp15_enable_mmu_disable_cache();
    cp15_flush_tlb();
}