#include <xc.h>
#include "main.h"

void init_i2c(unsigned long baud)
{
    SSPCON = 0x28;          // I2C Master mode
    SSPCON2 = 0x00;
    SSPSTAT = 0x00;

    SSPADD = (FOSC / (4 * baud)) - 1;

    SSPEN = 1;
}

static void i2c_wait_for_idle(void)
{
    while(R_nW || (SSPCON2 & 0x1F));
}

void i2c_start(void)
{
    i2c_wait_for_idle();
    SEN = 1;
}

void i2c_rep_start(void)
{
    i2c_wait_for_idle();
    RSEN = 1;
}

void i2c_stop(void)
{
    i2c_wait_for_idle();
    PEN = 1;
}

int i2c_write(unsigned char data)
{
    i2c_wait_for_idle();

    SSPBUF = data;

    while(BF);

    i2c_wait_for_idle();

    return !ACKSTAT;
}

unsigned char i2c_read(unsigned char ack)
{
    unsigned char data;

    i2c_wait_for_idle();

    RCEN = 1;

    while(!BF);

    data = SSPBUF;

    i2c_wait_for_idle();

    ACKDT = ack ? 0 : 1;

    ACKEN = 1;

    while(ACKEN);      // Wait for ACK/NACK to complete

    return data;
}