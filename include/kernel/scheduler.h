#ifndef _KERNEL_SCHEDULER_H
#define _KERNEL_SCHEDULER_H

#include <stdint.h>
#include <stdbool.h>

#include <config.h>

#define SCHEDULER_INTERVAL (TIMER_INTERVAL * 1) 

void scheduler_start();
void scheduler_next(uint32_t* exception_stack);
void scheduler_schedule(uint32_t* exception_stack);
void scheduler_thread_create(void(* func)(void *), const void * arg, unsigned int arg_size);
void scheduler_quit_current_thread(uint32_t* exception_stack);
void scheduler_next_if_idle(uint32_t* exception_stack);

int scheduler_update_getc_waiting_queue(char received_char);
void scheduler_block_current_thread_for_getc(uint32_t* exception_stack);

void scheduler_block_current_thread_for_cycles(uint32_t* exception_stack, unsigned int cycles);
void scheduler_update_sleep_waiting_queue();

#endif 