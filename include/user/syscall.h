#ifndef _USER_SYSCALL_H
#define _USER_SYSCALL_H

#include <stdint.h>

void syscall_exit [[noreturn]] (void);
void syscall_create_thread(void (*f)(void *), void *args, uint32_t arg_size);
char syscall_getc(void);
void syscall_putc(char c);
void syscall_sleep(unsigned int cycles);
void syscall_undefined(void);

#endif