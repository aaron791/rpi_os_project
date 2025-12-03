#include <kernel/thread.h>

#include <stddef.h>
#include <string.h> 
#include <stdio.h>
#include <assert.h>
#include <stdint.h>

#include <kernel/scheduler.h>
#include <arch/bsp/mmu.h>

#include <arch/cpu/cpu_mode_registers.h>

#include <lib/list.h>
#include <lib/kprintf.h>

#include <user/syscall.h>

#define MAX_THREADS 32
#define THREAD_STACK_SIZE 0x1000 // 4KB
#define DEFAULT_CPSR 0x60000050  // User-Mode, IRQ aktiviert, FIQ deaktiviert

extern uint32_t _stack_user_top;
extern uint32_t _user_stack_start;
extern uint32_t _stack_users_base;

static tcb_t tcbs[MAX_THREADS];

static void thread_setup_stack_args(tcb_t *tcb, const void *data, unsigned int data_size);
tcb_t* thread_create(void (*func)(void*), const void * arg, unsigned int arg_size);
void thread_clear(tcb_t* tcb);
void thread_context_save_from_stack(tcb_t *tcb, uint32_t *irq_stack);
void thread_context_to_stack(tcb_t *tcb, uint32_t *irq_stack);

static void thread_setup_stack_args(tcb_t *tcb, const void *data, unsigned int data_size) {
    if (data == NULL) return;
    
    // erstelle L2-Mapping für den Stack
    create_l2_entry(COPY_USER_STACK, tcb->physical_stack_address, 1, 0b0, 0b11, 1, 1);
    uint32_t tmp_user_sp = COPY_USER_STACK + THREAD_STACK_SIZE;

    // stackpointers anpassen
    unsigned int aligned_size = (data_size + 3) & ~3;
    tmp_user_sp -= aligned_size;
    tcb->sp -= aligned_size;

    memcpy((void *) tmp_user_sp, data, data_size);
}

void syscall_exit [[gnu::weak, noreturn]] (void) {
    while (1); // Dummy-Funktion
    __builtin_unreachable();
}

tcb_t* thread_create(void (*func)(void*), const void * arg, unsigned int arg_size) {
    for (int i = 0; i < MAX_THREADS; i++) {
        if (tcbs[i].state != THREAD_TERMINATED) continue;
        
        tcbs[i].physical_stack_address = (uint32_t)&_stack_users_base + i * THREAD_STACK_SIZE;
        tcbs[i].sp = ((uint32_t)(&_stack_user_top));
        tcbs[i].lr = (uint32_t)syscall_exit;
        tcbs[i].pc = (uint32_t)func;
        tcbs[i].cpsr = DEFAULT_CPSR;
        tcbs[i].sleep_until = 0;
        
        thread_setup_stack_args(&tcbs[i], arg, arg_size);
        tcbs[i].r0 = tcbs[i].sp;

        tcbs[i].state = THREAD_READY;
        return &tcbs[i];
    }
    assert(0 && "No free thread slots available!");
    return NULL;
}

void thread_clear(tcb_t* tcb) {
    if (tcb == NULL) return;
    memset(tcb, 0, sizeof(tcb_t));
}

void thread_context_to_stack(tcb_t *tcb, uint32_t *exception_stack) {
    if (tcb == NULL) return;

    tcb->state = THREAD_RUNNING;

    exception_stack[0] = tcb->r0;
    exception_stack[1] = tcb->r1;
    exception_stack[2] = tcb->r2;
    exception_stack[3] = tcb->r3;
    exception_stack[4] = tcb->r4;
    exception_stack[5] = tcb->r5;
    exception_stack[6] = tcb->r6;
    exception_stack[7] = tcb->r7;
    exception_stack[8] = tcb->r8;
    exception_stack[9] = tcb->r9;
    exception_stack[10] = tcb->r10;
    exception_stack[11] = tcb->r11;
    exception_stack[12] = tcb->r12;
    exception_stack[13] = tcb->pc;
    set_curr_spsr(tcb->cpsr);
    set_user_sp(tcb->sp);
    set_user_lr(tcb->lr);
}

void thread_context_save_from_stack(tcb_t *tcb, uint32_t *exception_stack) {
    if (tcb == NULL) return;

    mode_regs_t usr_mode_regs = get_mode_regs(PSR_USR);
    tcb->sp = usr_mode_regs.sp;
    tcb->lr = usr_mode_regs.lr;
    
    tcb->cpsr = get_curr_spsr();

    tcb->r0 = exception_stack[0];
    tcb->r1 = exception_stack[1];
    tcb->r2 = exception_stack[2];
    tcb->r3 = exception_stack[3];
    tcb->r4 = exception_stack[4];
    tcb->r5 = exception_stack[5];
    tcb->r6 = exception_stack[6];
    tcb->r7 = exception_stack[7];
    tcb->r8 = exception_stack[8];
    tcb->r9 = exception_stack[9];
    tcb->r10 = exception_stack[10];
    tcb->r11 = exception_stack[11];
    tcb->r12 = exception_stack[12];
    tcb->pc = exception_stack[13];
}

void thread_map_stack_to_mmu(tcb_t *tcb) {
    if (tcb == NULL) return;
    create_l2_entry((uint32_t)&_user_stack_start, tcb->physical_stack_address, 0, 0b0, 0b11, 1, 1);
}