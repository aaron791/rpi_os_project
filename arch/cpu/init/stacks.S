.global _stack_supervisor_top
.global _stack_irq_top
.global _stack_abort_top
.global _stack_undefined_top
.global _stack_user_top

.global init_stack_pointers
init_stack_pointers:
    ldr sp, =_stack_supervisor_top
    
    ldr r0, =_stack_irq_top
    msr sp_irq, r0

    ldr r0, =_stack_abort_top
    msr sp_abt, r0

    ldr r0, =_stack_undefined_top
    msr sp_und, r0

    ldr r0, =_stack_user_top
    msr sp_usr, r0

    bx lr