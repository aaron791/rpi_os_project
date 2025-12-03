#include <arch/bsp/systimer.h>

#include <stdint.h>
#include <stdbool.h>
#include <assert.h>

// Systimer Base Adresse mit peripherie offset
#define SYSTIMER_BASE (0x7E003000 - 0x3F000000)

struct systimer {
    unsigned int CS;   
    unsigned int CLO;  
    unsigned int CHI;  
    unsigned int C0; // für die GPU reserviert   
    unsigned int C1;   
    unsigned int C2; // für die GPU reserviert   
    unsigned int C3;   
};

static volatile struct systimer * const systimer = (struct systimer *)SYSTIMER_BASE;

uint64_t systimer_get_current_time() {
    unsigned int high1, low, high2;

    do {
        high1 = systimer->CHI;  
        low = systimer->CLO;   
        high2 = systimer->CHI; 
    } while (high1 != high2); // Wiederhole, falls ein Überlauf zwischen den Leseoperationen auftrat

    return ((uint64_t)high1 << 32) | low;
}

void systimer_set_timer(unsigned int timer_id, unsigned int timer_duration_ms) {
    assert(timer_id <= 3);

    unsigned int current_time = systimer->CLO;
    switch (timer_id) {
        case 0:
            systimer->C0 = current_time + timer_duration_ms; 
            break;
        case 1:
            systimer->C1 = current_time + timer_duration_ms; 
            break;
        case 2:
            systimer->C2 = current_time + timer_duration_ms; 
            break;
        case 3:
            systimer->C3 = current_time + timer_duration_ms; 
            break;
    }
}

void systimer_set_compare_interrupt_flag(unsigned int timer_id, bool set) {
    assert(timer_id <= 3);
    
    unsigned int mask = 0;
    switch (timer_id) {
        case 0:
            mask = 0b0001;
            break;
        case 1:
            mask = 0x0010;  
            break;
        case 2:
            mask = 0x0100;  
            break;
        case 3:
            mask = 0x1000;  
            break;
    }

    if (set) {
        systimer->CS |= mask;
    } else {
        systimer->CS &= ~mask; 
    }
}

