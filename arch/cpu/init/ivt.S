.globl _ivt
.balign 64
_ivt:
    b       reset_handler                
    ldr     pc, _undefined_instruction
    ldr     pc, _software_interrupt
    ldr     pc, _prefetch_abort
    ldr     pc, _data_abort
    ldr     pc, _not_used
    ldr     pc, _irq
    ldr     pc, _fiq

_undefined_instruction:   .word undefined_instruction_handler
_software_interrupt:      .word software_interrupt_handler
_prefetch_abort:          .word prefetch_abort_handler
_data_abort:              .word data_abort_handler
_not_used:                .word not_used_handler
_irq:                     .word irq_handler
_fiq:                     .word fiq_handler

.global init_ivt
init_ivt:
    ldr     r0, =_ivt       
    mcr     p15, 0, r0, c12, c0, 0 
    bx      lr