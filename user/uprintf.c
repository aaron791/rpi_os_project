#include <user/uprintf.h>

#include <user/syscall.h>

#include <string.h>

#include <stddef.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdbool.h>
#include <limits.h>

#define NUMBER_STRING_BUFFER_SIZE 12



////////////////////////////////////////////////////////////////////////
/////////////////////// Prototypen /////////////////////////////////////
////////////////////////////////////////////////////////////////////////

void uprintf(const char *format, ...);
static void syscall_puts(const char* str);
static void apply_padding(int len, int width, bool zero_padding, char** ptr);
static void print_formatted_number(unsigned int num, int width, bool zero_padding, bool is_negative, int base);
static char* number_to_string(char* string_buffer, unsigned int num, int base, bool is_negative);



////////////////////////////////////////////////////////////////////////
//////////////////////// Hilfsfunktionen ///////////////////////////////
////////////////////////////////////////////////////////////////////////

static void syscall_puts(const char* str){
    if (str == NULL) return;
    while(*str){
        syscall_putc(*str);
        str++;
    }
    
}

static char* number_to_string(char* number_string_buffer, unsigned int num, int base, bool is_negative) {
    const char *digits = "0123456789abcdef";

    do {
        *(--number_string_buffer) = digits[num % base];
        num /= base;
    } while (num > 0);

    if (is_negative) {
        *(--number_string_buffer) = '-';
    }

    return number_string_buffer;
}

static void print_formatted_number(unsigned int num, int width, bool zero_padding, bool is_negative, int base) {
    char number_string_buffer[NUMBER_STRING_BUFFER_SIZE];
    char *current_pos = number_string_buffer + sizeof(number_string_buffer) - 1;
    *current_pos = '\0';

    current_pos = number_to_string(current_pos, num, base, is_negative);
    int string_length = strlen(current_pos);

    apply_padding(string_length, width, zero_padding, &current_pos);
    syscall_puts(current_pos);
}

static void apply_padding(int len, int width, bool zero_padding, char** ptr) {
    char* current_buffer_pos = *ptr;

    if (zero_padding && current_buffer_pos[0] == '-') {
        
        // minuszeichen im buffer überschreiben
        current_buffer_pos++; 
        len--;
        
        // fülle nullen vor den Ziffern auf
        while (len < (width - 1)) {
            current_buffer_pos--;
            *(current_buffer_pos) = '0';
            len++;
        }
        
        current_buffer_pos--;
        *(current_buffer_pos) = '-';

    } else {

        // fülle mit nullen oder leerzeichen
        while (len < width) {
            current_buffer_pos--;
            *(current_buffer_pos) = zero_padding ? '0' : ' ';
            len++;
        }

    }

    *ptr = current_buffer_pos;
}



////////////////////////////////////////////////////////////////////////
/////////////////////// Externe Funktionen /////////////////////////////
////////////////////////////////////////////////////////////////////////

void uprintf(const char *format, ...) {
    va_list args;
    va_start(args, format);

    while (*format) {
        if (*format == '%') {
            format++;
            int width = 0;
            bool zero_padding = false;

            // Überprüfe auf Feldbreite
            if (*format == '0') {
                zero_padding = true;
                format++;
            }

            if (*format == '8') {
                width = 8;
                format++;
            }

            // Verarbeite die Format-Parameter
            switch (*format) {
                case 'c': {
                    unsigned char c = (unsigned char)va_arg(args, int);
                    syscall_putc(c);
                    break;
                }
                case 's': {
                    const char *s = va_arg(args, const char *);
                    syscall_puts(s);
                    break;
                }
                case 'x': {
                    unsigned int x = va_arg(args, unsigned int);
                    print_formatted_number(x, width, zero_padding, false, 16);
                    break;
                }
                case 'i': {
                    int i = va_arg(args, int);
                    bool is_negative = (i < 0);
                    if (is_negative) i = -i;
                    print_formatted_number(i, width, zero_padding, is_negative, 10);
                    break;
                }
                case 'u': {
                    unsigned int u = va_arg(args, unsigned int);
                    print_formatted_number(u, width, zero_padding, false, 10);
                    break;
                }
                case 'p': {
                    void *p = va_arg(args, void *);
                    syscall_puts("0x");
                    print_formatted_number((unsigned int)p, 8, true, false, 16);
                    break;
                }
                case '%': {
                    syscall_putc('%');
                    break;
                }
                default: {
                    syscall_puts("Unknown conversion specifier");
                    syscall_putc(*format);
                    break;
                }
            }
        } else {
            syscall_putc(*format);
        }
        format++;
    }

    va_end(args);
}