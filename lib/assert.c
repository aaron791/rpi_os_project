#include <assert.h>

#include <lib/kprintf.h>

void __assert_func(const char *file, int line, const char *func, const char *expr) {
    kprintf("ASSERTION FAILED: %s\n", expr);
    kprintf("  at %s:%i in function %s\n", file, line, func);

    while (1) {

    }
}
