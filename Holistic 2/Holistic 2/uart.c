#include "drivers.h"

#define UBRR_9600  103u                        /* 9600 baud at 16 MHz */

void uart_init(void)
{
    UBRR0 = UBRR_9600;
    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);    /* 8N1 */
}
static void uart_put(char c)
{
    while (!(UCSR0A & (1 << UDRE0))) { }
    UDR0 = c;
}

void uart_print(const char *s)
{
    while (*s) { uart_put(*s++); }
}

void uart_print_tenths(int16_t v)
{
    char buf[8];
    uint8_t n = 0;
    uint16_t u;

    if (v < 0) { uart_put('-'); u = (uint16_t)(-v); }
    else       { u = (uint16_t)v; }

    buf[n++] = (char)('0' + u % 10u);
    buf[n++] = '.';
    u /= 10u;
    do { buf[n++] = (char)('0' + u % 10u); u /= 10u; } while (u);
    while (n) { uart_put(buf[--n]); }
}
