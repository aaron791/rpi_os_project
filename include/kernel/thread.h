#ifndef _KERNEL_THREAD_H
#define _KERNEL_THREAD_H

#include <stdint.h>
#include <stdbool.h>

#include <lib/list.h>
#include <kernel/process.h>

typedef enum {
    THREAD_TERMINATED,
    THREAD_READY,
    THREAD_RUNNING,
    THREAD_BLOCKED
} thread_state_t;

typedef struct tcb {
    uint32_t r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, sp, lr, pc;
    uint32_t cpsr;
    thread_state_t state;
    process_t *process;
    uint32_t physical_stack_address;
    list_node list_node;
    uint64_t sleep_until;
} tcb_t;

tcb_t* thread_create(void (*func)(void*), const void * arg, unsigned int arg_size);
void thread_clear(tcb_t* tcb);
void thread_context_save_from_stack(tcb_t *tcb, uint32_t *irq_stack);
void thread_context_to_stack(tcb_t *tcb, uint32_t *irq_stack);
void thread_map_stack_to_mmu(tcb_t *tcb);
#endif //_KERNEL_THREAD_H