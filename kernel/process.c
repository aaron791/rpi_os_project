#include <kernel/process.h>

#include <string.h> 
#include <assert.h>
#include <stddef.h>

#include <arch/bsp/mmu.h>
#include <kernel/thread.h>

#include <lib/kprintf.h>
#include <string.h>

process_t processes[MAX_PROCESSES];

void process_init() {
    for (uint32_t i = 0; i < MAX_PROCESSES; i++) {
        uint32_t base_address = (uint32_t)&_address_spaces_base + i * 2 * 0x100000;
        processes[i].data_user_start_address = base_address;
        processes[i].bss_user_start_address  = base_address + 0x100000;
        processes[i].id = i;
        processes[i].state = PROCESS_FREE;
        processes[i].num_threads = 0;

        kprintf("Process ID: %u\n", processes[i].id);
        kprintf("Data User Start Address: %p\n", processes[i].data_user_start_address);
        kprintf("BSS User Start Address: %p\n", processes[i].bss_user_start_address);
    }
}

process_t* get_free_process() {
    for (uint32_t i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].state == PROCESS_FREE) {
            return &processes[i];
        }
    }
    assert(0 && "No free process available");
    return NULL; // Sollte nie erreicht werden
}

process_t* process_create() {
    process_t* process = get_free_process();
    process->state = PROCESS_NOT_FREE;
    process->num_threads = 0;
    process_copy_user_bss_and_user_data(process);
    return process;
}

void process_clear(process_t* process) {
    process->state = PROCESS_FREE;
    process->num_threads = 0;
}


////////////////////////////////////////////
/////////copy bss and data//////////////////
////////////////////////////////////////////

void test_copy_bss_and_data(uint32_t* data_original, uint32_t* data_copy, size_t data_size, uint32_t* bss_orignal, uint32_t* bss_copy, size_t bss_size){
   
    if (memcmp(data_copy, data_original, data_size * sizeof(uint32_t)) == 0) {
        kprintf(" TEST: .data wurde korrekt kopiert.\n");
    } else {
        kprintf(" FEHLER: .data wurde nicht korrekt kopiert!\n");
    }

    if (memcmp(bss_copy, bss_orignal, bss_size * sizeof(uint32_t)) == 0) {
        kprintf("TEST: .bss wurde korrekt kopiert.\n");
    } else {
        kprintf("FEHLER: .bss wurde nicht korrekt kopiert!\n");
    }
}

void process_copy_user_bss_and_user_data(process_t* process){
    if (!process) return;

    memcpy((void*)(process->data_user_start_address),(void*)COPY_USER_DATA_ADDRESS, 0x100000);
    memcpy((void*)(process->bss_user_start_address), (void*) COPY_USER_BSS_ADDRESS, 0x100000);
    test_copy_bss_and_data((uint32_t*)COPY_USER_DATA_ADDRESS, (uint32_t*)process->data_user_start_address, 0x100000, (uint32_t*)COPY_USER_BSS_ADDRESS, (uint32_t*)process->bss_user_start_address, 0x100000);
}




////////////////////////////////////////////
/////////process_switch/////////////////////
////////////////////////////////////////////



void process_map_to_mmu(process_t* new_process) {
    if (!new_process) return;

    uint32_t new_data_phys_addr = new_process->data_user_start_address;
    uint32_t new_bss_phys_addr = new_process->bss_user_start_address;

    create_l1_entry((uint32_t)&_data_user_start, new_data_phys_addr, 0b0, 0b11, 1, 1);
    create_l1_entry((uint32_t)&_bss_user_start, new_bss_phys_addr, 0b0, 0b11, 1, 1);
}
