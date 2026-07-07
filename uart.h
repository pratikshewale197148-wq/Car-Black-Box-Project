#ifndef UART_H
#define UART_H

void init_uart(void);
void putch(unsigned char data);
void puts(const char *str);

#endif