#include <arch/cpu/cpu_mode_registers.h>

#include <stdint.h>
#include <assert.h>

#include <lib/kprintf.h>

static psr_mode_t get_curr_psr_mode(void) {
    uint32_t cpsr;
    asm volatile("mrs %[cpsr], cpsr" : [cpsr] "=r" (cpsr));
    return (psr_mode_t)(cpsr & 0b11111); 
}

/////////////////////////////////////
///////////// CPSR //////////////////
/////////////////////////////////////

void cpsr_enable_irq(void) {
    asm volatile("cpsie i");
}

void cpsr_disable_irq(void) {
    asm volatile("cpsid i");
}

/////////////////////////////////////
///////////// SPSR //////////////////
/////////////////////////////////////

void set_curr_spsr(uint32_t spsr) {
    asm volatile("msr SPSR_cxsf, %0" :: "r" (spsr));
}

uint32_t get_curr_spsr(void) {
    uint32_t spsr;
    asm volatile("mrs %[spsr], spsr" : [spsr] "=r" (spsr));
    return spsr;
}

psr_mode_t get_curr_spsr_mode(void) {
    uint32_t spsr;
    asm volatile("mrs %[spsr], spsr" : [spsr] "=r" (spsr));
    return (psr_mode_t)(spsr & 0b11111);
}

/////////////////////////////////////
///////////// USER //////////////////
/////////////////////////////////////

void set_user_lr(uint32_t lr) {
    psr_mode_t curr_mode = (psr_mode_t)get_curr_psr_mode();

    if (curr_mode == PSR_USR) {
        asm volatile("mov lr, %0" :: "r"(lr));
        return;
    }

    asm volatile("msr lr_usr, %0" :: "r"(lr));
}

void set_user_sp(uint32_t sp) {
    psr_mode_t curr_mode = (psr_mode_t)get_curr_psr_mode();

    if (curr_mode == PSR_USR) {
        asm volatile("mov sp, %0" :: "r"(sp));
        return;
    }

    asm volatile("msr sp_usr, %0" :: "r"(sp));
}

///////////////////////////////////////
///////////// GERNAL //////////////////
///////////////////////////////////////

mode_regs_t get_mode_regs(psr_mode_t target_mode) {
    mode_regs_t regs = {0}; 
    psr_mode_t curr_mode = (psr_mode_t) get_curr_psr_mode();

    if (curr_mode == PSR_USR && target_mode != PSR_USR) {
        assert(0 && "Cannot access non-user modes from user mode!");
    }
    
    if (curr_mode == target_mode || (curr_mode == PSR_SYS && target_mode == PSR_USR)) {
        asm volatile(
            "mov %[sp], sp\n"
            "mov %[lr], lr"
            : [sp] "=r" (regs.sp),
              [lr] "=r" (regs.lr)
        );

        if (curr_mode == PSR_USR || curr_mode == PSR_SYS) {
            asm volatile("mrs %[psr], cpsr" : [psr] "=r" (regs.psr));
        }
        else{
            asm volatile("mrs %[psr], spsr" : [psr] "=r" (regs.psr));
        }
        return regs;
    }

    switch (target_mode) {
        case PSR_SYS:
        case PSR_USR:
            asm volatile(
                "mrs %[sp], sp_usr\n"    
                "mrs %[lr], lr_usr\n"
                "mrs %[psr], cpsr"    
                : [sp] "=r" (regs.sp),
                  [lr] "=r" (regs.lr),
                  [psr] "=r" (regs.psr)
            );
            break;
        case PSR_IRQ:
            asm volatile(
                "mrs %[sp], sp_irq\n"    
                "mrs %[lr], lr_irq\n"
                "mrs %[psr], spsr_irq"   
                : [sp] "=r" (regs.sp),
                  [lr] "=r" (regs.lr),
                  [psr] "=r" (regs.psr)
            );
            break;

        case PSR_SVC:
            asm volatile(
                "mrs %[sp], sp_svc\n"    
                "mrs %[lr], lr_svc\n"   
                "mrs %[psr], spsr_svc" 
                : [sp] "=r" (regs.sp),
                  [lr] "=r" (regs.lr),
                  [psr] "=r" (regs.psr)
            );
            break;

        case PSR_ABT:
            asm volatile(
                "mrs %[sp], sp_abt\n"    
                "mrs %[lr], lr_abt\n"  
                "mrs %[psr], spsr_abt"  
                : [sp] "=r" (regs.sp),
                  [lr] "=r" (regs.lr),
                  [psr] "=r" (regs.psr)
            );
            break;

        case PSR_UND:
            asm volatile(
                "mrs %[sp], sp_und\n"    
                "mrs %[lr], lr_und\n" 
                "mrs %[psr], spsr_und"   
                : [sp] "=r" (regs.sp),
                  [lr] "=r" (regs.lr),
                  [psr] "=r" (regs.psr)
            );
            break;

        default:
            assert(0 && "Invalid mode!");
            break;
    }
    return regs;
}

all_mode_regs_t get_all_mode_regs(void) {
    all_mode_regs_t all_regs;
    all_regs.usr_regs = get_mode_regs(PSR_USR);
    all_regs.irq_regs = get_mode_regs(PSR_IRQ);
    all_regs.svc_regs = get_mode_regs(PSR_SVC);
    all_regs.abt_regs = get_mode_regs(PSR_ABT);
    all_regs.und_regs = get_mode_regs(PSR_UND);
    return all_regs;
}
