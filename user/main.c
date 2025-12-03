#include <user/main.h>

#include <stddef.h>

#include <config.h>

#include <user/syscall.h>

extern uint32_t _text_kernel_start;
extern uint32_t _data_kernel_start;
extern uint32_t _stack_supervisor_top;

void idle_thread_main(void) {
    while (1);
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winfinite-recursion"
static void stackoverflow [[gnu::optimize("-O0")]] (void) {
    stackoverflow();
}
#pragma GCC diagnostic pop

static int user_data = 42;

// Dummy-Funktionen
void read_kernel_data() {
    volatile uint32_t value = *((volatile uint32_t *)&_data_kernel_start);
	syscall_putc(value & 0xFF); // Dummy-Ausgabe des Wertes
}

void read_kernel_text() {
    volatile uint32_t value = *((volatile uint32_t *)&_text_kernel_start);
	syscall_putc(value & 0xFF); // Dummy-Ausgabe des Wertes
}

void read_kernel_stack() {
    volatile uint32_t value = *((volatile uint32_t *)&_stack_supervisor_top);
	syscall_putc(value & 0xFF); // Dummy-Ausgabe des Wertes
}

void read_mmio() {
    volatile uint32_t *mmio_address = (volatile uint32_t *)0x3E201000; // UART-Base-Adresse
    volatile uint32_t value = *mmio_address;
	syscall_putc(value & 0xFF); // Dummy-Ausgabe des Wertes
}

void read_invalid_addr() {
    volatile uint32_t *invalid_address = (volatile uint32_t *)0xDEADBEEF;
    volatile uint32_t value = *invalid_address;
	syscall_putc(value & 0xFF); // Dummy-Ausgabe des Wertes
}

void user_prog(void *arg) {
    char c = *((char *) arg);
    test_user(c);
    volatile char var = 'a';

    switch (c) {
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wpedantic"
        // cppcheck-suppress nullPointer
        case 'n': var = *((volatile char *) NULL); break; // read from NULL
        case 'p': ((void (*)(void)) NULL)(); break; // jump to NULL
        case 'd': read_kernel_data(); break;
        case 'k': read_kernel_text(); break;
        case 'K': read_kernel_stack(); break;
        case 'g': read_mmio(); break;
        case 'c': *((char *) user_prog) = var; break; // write to user text
        case 's': stackoverflow(); break;
        case 'u': read_invalid_addr(); break;
        case 'x': ((void (*)(void)) &user_data)(); break; // jump to user data
        #pragma GCC diagnostic pop
    }

    for (unsigned int i = 0; i < 10; i++) {
        syscall_putc(c);
        if (c >= 'A' && c <= 'Z') {
            for (volatile unsigned int j = 0; j < BUSY_WAIT_COUNTER; j++) {}
        } else {
            syscall_sleep(2);
        }
    }
}

void main(void) {
    while (1) {
        char c = syscall_getc();
        syscall_create_thread(user_prog, &c, sizeof(c));
    }
}