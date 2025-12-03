.global undefined_instruction_handler
undefined_instruction_handler:            
    stmfd sp!, {r0-r12, lr}      

    mov r0, sp
    bl undefined_instruction_handler_c            
    
    ldmfd sp!, {r0-r12, pc}^

.global software_interrupt_handler
software_interrupt_handler:         
    stmfd sp!, {r0-r12, lr}   

    mov r0, sp
    bl software_interrupt_handler_c             

    ldmfd sp!, {r0-r12, pc}^

.global prefetch_abort_handler
prefetch_abort_handler:          
    stmfd sp!, {r0-r12, lr}    
    
    mov r0, sp  
    bl prefetch_abort_handler_c             
    
    ldmfd sp!, {r0-r12, pc}^

.global data_abort_handler
data_abort_handler:
    sub lr, lr, #4               
    stmfd sp!, {r0-r12, lr}    

    mov r0, sp  
    bl data_abort_handler_c             
    
    ldmfd sp!, {r0-r12, pc}^

.global irq_handler
irq_handler:
    sub lr, lr, #4               
    stmfd sp!, {r0-r12, lr}      
    
    mov r0, sp
    bl irq_handler_c             
    
    ldmfd sp!, {r0-r12, pc}^

.global fiq_handler
fiq_handler:
    sub lr, lr, #4               
    stmfd sp!, {r0-r12, lr}    

    mov r0, sp
    bl fiq_handler_c             

    ldmfd sp!, {r0-r12, pc}^

.global reset_handler
reset_handler:
    b reset_handler

.global not_used_handler
not_used_handler:
    b not_used_handler
