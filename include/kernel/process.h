#ifndef _KERNEL_PROCESS_H
#define _KERNEL_PROCESS_H

#define MAX_PROCESSES 8

#include <stdint.h>

extern uint32_t _address_spaces_base;
extern uint32_t _data_user_start, _data_user_end;
extern uint32_t _bss_user_start, _bss_user_end;

typedef enum {
    PROCESS_FREE,
    PROCESS_NOT_FREE,
    PROCESS_RUNNING
} process_state_t;

typedef struct {
    uint32_t id; 
    process_state_t state;
    uint32_t data_user_start_address;
    uint32_t bss_user_start_address; 
    uint32_t num_threads;
} process_t;

void process_init();
process_t* process_create();
void process_clear(process_t* process);
void process_map_to_mmu(process_t* new_process);

#endif 