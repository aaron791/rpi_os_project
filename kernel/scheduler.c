#include <kernel/scheduler.h>

#include <stddef.h>
#include <stdbool.h>
#include <assert.h>

#include <kernel/thread.h>
#include <kernel/process.h>

#include <user/syscall.h>

#include <arch/cpu/cpu_mode_registers.h>

#include <arch/bsp/irq_controller.h>
#include <arch/bsp/systimer.h>

#include <lib/kprintf.h>
#include <lib/list.h>

#include <user/main.h>

static tcb_t *current_thread_tcb = NULL; 
static tcb_t *idle_thread_tcb = NULL;
static bool idling; 

list_create(runqueue);
list_create(getc_waiting_queue);
list_create(sleep_waiting_queue);

void scheduler_next(uint32_t* exception_stack);
void scheduler_thread_create(void (*func)(void *), const void *arg, unsigned int arg_size);
void scheduler_next_if_idle(uint32_t* exception_stack);
void scheduler_quit_current_thread(uint32_t* exception_stack);
void scheduler_schedule(uint32_t* exception_stack);


///////////////////////////////////////
//////// GETC_WAITING_QUEUE ///////////
///////////////////////////////////////

int scheduler_update_getc_waiting_queue(char received_char) {
    if(list_is_empty(getc_waiting_queue)) return 0;

    list_node *node_elem = list_remove_first(getc_waiting_queue);
    tcb_t *waiting_thread_tcb = (tcb_t *)((char *)node_elem - offsetof(tcb_t, list_node));
    
    waiting_thread_tcb->state = THREAD_READY;
    waiting_thread_tcb->r0 = (uint32_t)received_char;  
    list_add_last(runqueue, &(waiting_thread_tcb->list_node));
    return 1;
}

void scheduler_block_current_thread_for_getc(uint32_t* exception_stack) {
    thread_context_save_from_stack(current_thread_tcb, exception_stack);
    current_thread_tcb->state = THREAD_BLOCKED;

    list_add_last(getc_waiting_queue, &(current_thread_tcb->list_node));
    scheduler_next(exception_stack);
}

///////////////////////////////////////
//////// SLEEP_WAITING_QUEUE ///////////
///////////////////////////////////////

void scheduler_block_current_thread_for_cycles(uint32_t* exception_stack, unsigned int cycles) {
    assert(!idling && "Cannot block idle thread!");

    current_thread_tcb->sleep_until = systimer_get_current_time() + (cycles * SCHEDULER_INTERVAL);

    thread_context_save_from_stack(current_thread_tcb, exception_stack);
    current_thread_tcb->state = THREAD_BLOCKED;

    list_add_last(sleep_waiting_queue, &(current_thread_tcb->list_node));
    scheduler_next(exception_stack);
}

void scheduler_update_sleep_waiting_queue() {
    if (list_is_empty(sleep_waiting_queue)) {
        return;
    }

    list_node *current = sleep_waiting_queue->next; 
    list_node *head = sleep_waiting_queue;

    while (current != head) {
        tcb_t *sleeping_thread = (tcb_t *)((char *)current - offsetof(tcb_t, list_node));
        list_node *next = current->next; 

        if (systimer_get_current_time() >= sleeping_thread->sleep_until) {
            list_remove(sleep_waiting_queue, current);
            sleeping_thread->state = THREAD_READY;
            list_add_last(runqueue, &(sleeping_thread->list_node));
        }

        current = next;
    }
}

///////////////////////////////////////
////////// SCHEDULER LOGIC ////////////
///////////////////////////////////////

void idle_thread_main [[gnu::weak]] (void) {
    while (1); // Dummy-Funktion
}

void scheduler_start() {
    // activate systimer
    irq_controller_enable_timer_interrupt(3);
    systimer_set_compare_interrupt_flag(3, false);
    systimer_set_timer(3, SCHEDULER_INTERVAL);

    idling = false;
    idle_thread_tcb = thread_create((void (*)(void*)) idle_thread_main, NULL, 0);

    asm volatile("mov r0, #1" ::: "r0");
    asm volatile("svc 0");

    while (1); // should never reach this point
}

void scheduler_thread_create(void(* func)(void *), const void * arg, unsigned int arg_size){
    tcb_t* new_thread = thread_create(func, arg, arg_size);
    
    // process_t* new_process = process_create();
    // new_process->num_threads++;
    // new_thread->process = new_process;

    list_add_last(runqueue, &(new_thread->list_node));
}

// void scheduler_thread_create_same_addr(void(* func)(void *), const void * arg, unsigned int arg_size){
//     tcb_t* new_thread = thread_create(func, arg, arg_size);
    
//     // curr_process->num_threads++;
//     // new_thread->process = curr_process;

//     list_add_last(runqueue, &(new_thread->list_node));
// }

void scheduler_next(uint32_t* exception_stack) {
    kprintf("\n"); // Kontextwechsel
    
    scheduler_update_sleep_waiting_queue();

    // reset timer
    systimer_set_compare_interrupt_flag(3, false);
    systimer_set_timer(3, SCHEDULER_INTERVAL);
    
    if (list_is_empty(runqueue)) {
        idling = true;
        current_thread_tcb = idle_thread_tcb;
    }
    else {
        idling = false;
        list_node* next_node_elem = list_remove_first(runqueue);
        current_thread_tcb = (tcb_t *)((char *)next_node_elem - offsetof(tcb_t, list_node));
    }
    thread_map_stack_to_mmu(current_thread_tcb);
    // process_map_to_mmu(current_thread_tcb->process);
    thread_context_to_stack(current_thread_tcb, exception_stack);
}

void scheduler_schedule(uint32_t* exception_stack) {
    scheduler_update_sleep_waiting_queue();

    if(list_is_empty(runqueue)){
        // reset timer
        systimer_set_compare_interrupt_flag(3, false);
        systimer_set_timer(3, SCHEDULER_INTERVAL);
        return;
    }

    thread_context_save_from_stack(current_thread_tcb, exception_stack);
    current_thread_tcb->state = THREAD_READY;

    if(!idling){
        list_add_last(runqueue, &(current_thread_tcb->list_node));
    }
    
    scheduler_next(exception_stack);
}

void scheduler_next_if_idle(uint32_t* exception_stack){
    if(idling){
        scheduler_next(exception_stack);
    }
}

void scheduler_quit_current_thread(uint32_t* exception_stack){
    thread_clear(current_thread_tcb);
    // checke ob process gelöscht werden muss
    scheduler_next(exception_stack);
}

