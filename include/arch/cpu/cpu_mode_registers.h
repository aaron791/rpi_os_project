#ifndef _ARCH_CPU_CPU_MODE_REGISTERS_H
#define _ARCH_CPU_CPU_MODE_REGISTERS_H

#include <stdint.h>

typedef enum {
    PSR_USR = 0b10000, // User mode
    PSR_SYS = 0b11111, // System mode
    PSR_IRQ = 0b10010, // IRQ mode
    PSR_SVC = 0b10011, // Supervisor mode
    PSR_ABT = 0b10111, // Abort mode
    PSR_UND = 0b11011  // Undefined mode  
} psr_mode_t;

typedef struct {
    uint32_t sp;     
    uint32_t lr;
    uint32_t psr;   
} mode_regs_t;

typedef struct {
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r4;
    uint32_t r5;
    uint32_t r6;
    uint32_t r7;
    uint32_t r8;
    uint32_t r9;
    uint32_t r10;
    uint32_t r11;
    uint32_t r12;
    uint32_t pc;
} general_regs_t;

typedef struct {
    mode_regs_t usr_regs;
    mode_regs_t irq_regs;
    mode_regs_t svc_regs;
    mode_regs_t abt_regs;
    mode_regs_t und_regs;
} all_mode_regs_t;

mode_regs_t get_mode_regs(psr_mode_t mode);
all_mode_regs_t get_all_mode_regs(void);

void cpsr_enable_irq(void);
void cpsr_disable_irq(void);

void set_curr_spsr(uint32_t spsr);
uint32_t get_curr_spsr(void);
psr_mode_t get_curr_spsr_mode(void);

void set_user_sp(uint32_t sp);
void set_user_lr(uint32_t lr);

#endif