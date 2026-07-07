
#include <xc.h>
#include "main.h"
#include "view_log.h"

#define LOG_COUNT_ADDR   104

extern unsigned char operation;

void view_log(unsigned char key)
{
    static unsigned char index = 0;
    unsigned char address;
    unsigned char data[10];
    unsigned char i;
    unsigned char log_count;

    /* Read number of logs from EEPROM */
    log_count = read_external_eeprom(LOG_COUNT_ADDR);

    if(log_count == 0xFF || log_count == 0)
    {
        clcd_print(" NO LOGS FOUND ", LINE1(0));
        clcd_print("                ", LINE2(0));

        if(key == SW4)
        {
            index = 0;
            operation = 2;
        }
        return;
    }

    if(key == SW2)
    {
        if(index < (log_count - 1))
            index++;
    }
    else if(key == SW1)
    {
        if(index > 0)
            index--;
    }
    else if(key == SW4)
    {
        index = 0;
        operation = 2;
        return;
    }

    address = index * 10;

    for(i = 0; i < 10; i++)
    {
        data[i] = read_external_eeprom(address + i);
    }

    clcd_print("# TIME  EV SP", LINE1(0));

    clcd_putch(index + '0', LINE2(0));

    clcd_putch(data[0], LINE2(2));
    clcd_putch(data[1], LINE2(3));
    clcd_putch(':', LINE2(4));
    clcd_putch(data[2], LINE2(5));
    clcd_putch(data[3], LINE2(6));
    clcd_putch(':', LINE2(7));
    clcd_putch(data[4], LINE2(8));
    clcd_putch(data[5], LINE2(9));

    clcd_putch(data[6], LINE2(11));
    clcd_putch(data[7], LINE2(12));

    clcd_putch(data[8], LINE2(14));
    clcd_putch(data[9], LINE2(15));
}