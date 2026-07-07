
#include <xc.h>
#include "main.h"

void init_uart(void)
{
    /* TX as output */
    TRISC6 = 0;

    /* RX as input */
    TRISC7 = 1;

    BRGH = 1;
    SPBRG = 129;        // 9600 Baud @ 20MHz

    SYNC = 0;
    SPEN = 1;

    TXEN = 1;
    CREN = 1;
}

void putch(unsigned char data)
{
    while(!TXIF);

    TXREG = data;
}

void puts(const char *str)
{
    while(*str)
    {
        putch(*str++);
    }
}