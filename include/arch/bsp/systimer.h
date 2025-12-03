#ifndef _ARCH_BSP_SYSTIMER_H
#define _ARCH_BSP_SYSTIMER_H

#include <stdbool.h>
#include <stdint.h>

void systimer_set_timer(unsigned int timer_id, unsigned int timer_duration_ms);
void systimer_set_compare_interrupt_flag(unsigned int timer_id, bool set);
uint64_t systimer_get_current_time();

#endif 
