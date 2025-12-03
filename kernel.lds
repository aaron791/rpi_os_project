ENTRY(_start)

SECTIONS
{   
    . = 0x00008000;
    .text.kernel ALIGN(0x100000) : {
        build/kernel/*.o(.text) 
        build/arch/*.o(.text)      
        build/lib/*.o(.text)
    }
    _text_kernel_start = ADDR(.text.kernel);
    _text_kernel_end = (SIZEOF(.text.kernel) == 0) ? _text_kernel_start : (_text_kernel_start + SIZEOF(.text.kernel) - 1);

    .text.user ALIGN(0x100000) : {
        build/user/*.o(.text)
    }
    _text_user_start = ADDR(.text.user);
    _text_user_end = (SIZEOF(.text.user) == 0) ? _text_user_start : (_text_user_start + SIZEOF(.text.user) - 1);

    .rodata.kernel ALIGN(0x100000) : {
        build/kernel/*.o(.rodata)
        build/arch/*.o(.rodata)
        build/lib/*.o(.rodata)
    }
    _rodata_kernel_start = ADDR(.rodata.kernel);
    _rodata_kernel_end = (SIZEOF(.rodata.kernel) == 0) ? _rodata_kernel_start : (_rodata_kernel_start + SIZEOF(.rodata.kernel) - 1);

    .rodata.user ALIGN(0x100000) : {
        build/user/*.o(.rodata)
    }
    _rodata_user_start = ADDR(.rodata.user);
    _rodata_user_end = (SIZEOF(.rodata.user) == 0) ? _rodata_user_start : (_rodata_user_start + SIZEOF(.rodata.user) - 1);

    .data.kernel ALIGN(0x100000) : {
        build/kernel/*.o(.data)
        build/arch/*.o(.data)
        build/lib/*.o(.data)
    }
    _data_kernel_start = ADDR(.data.kernel);
    _data_kernel_end = (SIZEOF(.data.kernel) == 0) ? _data_kernel_start : (_data_kernel_start + SIZEOF(.data.kernel) - 1);

    .data.user ALIGN(0x100000) : {
        build/user/*.o(.data)
    }
    _data_user_start = ADDR(.data.user);
    _data_user_end = (SIZEOF(.data.user) == 0) ? _data_user_start : (_data_user_start + SIZEOF(.data.user) - 1);

    .bss.kernel ALIGN(0x100000) (NOLOAD) : {
        build/kernel/*.o(.bss)
        build/arch/*.o(.bss)
        build/lib/*.o(.bss)
    }
    _bss_kernel_start = ADDR(.bss.kernel);
    _bss_kernel_end = (SIZEOF(.bss.kernel) == 0) ? _bss_kernel_start : (_bss_kernel_start + SIZEOF(.bss.kernel) - 1);

    .bss.user ALIGN(0x100000) (NOLOAD) : {
        build/user/*.o(.bss)
    }
    _bss_user_start = ADDR(.bss.user);
    _bss_user_end = (SIZEOF(.bss.user) == 0) ? _bss_user_start : (_bss_user_start + SIZEOF(.bss.user) - 1);

    .stacks.kernel ALIGN(0x100000) : {
        _guard_page_1_start = .;
        . += 0x100000;

        _stack_supervisor_start = .;
        _stack_supervisor_top = . + 0x100000;
        . += 0x100000;

        _guard_page_2_start = .;
        . += 0x100000;

        _stack_irq_start = .;
        _stack_irq_top = . + 0x100000;
        . += 0x100000;

        _guard_page_3_start = .;
        . += 0x100000;

        _stack_abort_start = .;
        _stack_abort_top = . + 0x100000;
        . += 0x100000;

        _guard_page_4_start = .;
        . += 0x100000;

        _stack_undefined_start = .;
        _stack_undefined_top = . + 0x100000;
        . += 0x100000;

        _guard_page_5_start = .;
        . += 0x100000;
    }
    _stacks_kernel_start = ADDR(.stacks.kernel);
    _stacks_kernel_end = (SIZEOF(.stacks.kernel) == 0) ? _stacks_kernel_start : (_stacks_kernel_start + SIZEOF(.stacks.kernel) - 1);

    .stacks.user ALIGN(0x100000) : {
        . = ALIGN(0x1000); /* 4KB Alignment */

        _user_guard_page_before_start = .;
        . += 0x1000;
        _user_stack_start = .;
        . += 0x1000;
        _stack_user_top = .;
        _user_guard_page_after_start = .;
        . += 0x1000;

        _stack_users_base = .;
        . += 32 * 0x1000;
    }
    _stacks_user_start = ADDR(.stacks.user);
    _stacks_user_end = (SIZEOF(.stacks.user) == 0) ? _stacks_user_start : (_stacks_user_start + SIZEOF(.stacks.user) - 1);

    .address_spaces ALIGN(0x100000) : {
        _address_spaces_base = .;
        . += 8 * 2 * 0x100000; /* user data 1MB, user bss 1MB, 8 spaces */
    }
    _address_spaces_start = ADDR(.address_spaces);
    _address_spaces_end = (SIZEOF(.address_spaces) == 0) ? _address_spaces_start : (_address_spaces_start + SIZEOF(.address_spaces) - 1);

}