#include <arch/bsp/uart.h>

#include <stdbool.h>

#include <lib/ringbuffer.h>

#include <config.h>

// UART Base Adresse mit Peripherie-Offset
#define UART_BASE (0x7E201000 - 0x3F000000)

#define UART_CR_UARTEN 0    // UART Enable (CR)
#define UART_CR_TXE   8     // Transmitter Enable (CR)
#define UART_CR_RXE   9     // Receiver Enable (CR)

#define UART_FR_RXFE  4     // Receive FIFO Empty (FR)
#define UART_FR_TXFF  5     // Transmitter FIFO Full (FR)

#define UART_LCRH_FEN 4     // FIFO Enable (LCRH)

#define UART_IMSC_RXIM 4    // Receive Interrupt Mask (IMSC)
#define UART_RIS_RXRIS 4    // Raw Receive Interrupt Status (RIS)

struct pl011_uart {
    unsigned int DR;        
    unsigned int RSRECR;    
    unsigned int unused0[4];
    unsigned int FR;        
    unsigned int unused1;
    unsigned int ILPR;       
    unsigned int IBRD;       
    unsigned int FBRD;       
    unsigned int LCRH;       
    unsigned int CR;         
    unsigned int IFLS;       
    unsigned int IMSC;       
    unsigned int RIS;        
    unsigned int MIS;        
    unsigned int ICR;        
    unsigned int DMACR;      
    unsigned int unused2[13];
    unsigned int ITCR;      
    unsigned int ITIP;      
    unsigned int ITOP;      
    unsigned int TDR;       
};

static volatile struct pl011_uart * const uart_port = (struct pl011_uart *)UART_BASE;

create_ringbuffer(rx_buffer, UART_INPUT_BUFFER_SIZE);

void uart_putc(char c);
void uart_init(void);
char uart_getc(void);
bool uart_is_rx_interrupt_pending(void);
void uart_clear_rx_interrupt(void);

void uart_init(void) {
    uart_port->CR &= ~(1U << UART_CR_UARTEN);    // 0: Disable UART

    uart_port->LCRH |= (1U << UART_LCRH_FEN);    // 1: Enable FIFO

    uart_port->CR |= (1U << UART_CR_TXE);        // Enable Transmitter
    uart_port->CR |= (1U << UART_CR_RXE);        // Enable Receiver

    uart_port->IMSC |= (1U << UART_IMSC_RXIM);   // 1: Enable Receive Interrupt

    uart_port->CR |= (1U << UART_CR_UARTEN);     // 1: Enable UART
}

char uart_getc(void) {
    while (uart_port->FR & (1U << UART_FR_RXFE)) {}
    unsigned int data = uart_port->DR & 0b11111111;
    return (char)data;
}

void uart_putc(char c) {
    while (uart_port->FR & (1U << UART_FR_TXFF)) {}
    uart_port->DR = (unsigned int)c;
}

//////////////////////////////////
////////// RINGBUFFER ////////////
//////////////////////////////////

bool uart_buffer_is_empty(void) {
    return buff_is_empty(rx_buffer);
}

void uart_write_to_buffer(char c) {
    if (buff_putc(rx_buffer, c)) {
        // Buffer ist voll
    }
}

char uart_getc_from_buffer(void) {
    return buff_getc(rx_buffer);
}

//////////////////////////////////
////////// INTERRUPTS ////////////
//////////////////////////////////

bool uart_is_rx_interrupt_pending(void) {
    return (uart_port->RIS & (1U << UART_RIS_RXRIS)) != 0;
}

void uart_clear_rx_interrupt(void) {
    uart_port->ICR |= (1U << UART_RIS_RXRIS);
}