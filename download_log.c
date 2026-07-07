
#include <xc.h>
#include "main.h"
#include "download_log.h"

#define LOG_COUNT_ADDR 104

void download_log(void)
{
    unsigned char i;
    unsigned char addr;
    unsigned char log_count;
    unsigned char data[10];

    log_count = read_external_eeprom(LOG_COUNT_ADDR);

    puts("\r\n========================\r\n");
    puts("TIME     EV SP\r\n");
    puts("========================\r\n");

    if(log_count == 0 || log_count == 0xFF)
    {
        puts("NO LOGS AVAILABLE\r\n");
        return;
    }

    for(i = 0; i < log_count; i++)
    {
        addr = i * 10;

        data[0] = read_external_eeprom(addr++);
        data[1] = read_external_eeprom(addr++);
        data[2] = read_external_eeprom(addr++);
        data[3] = read_external_eeprom(addr++);
        data[4] = read_external_eeprom(addr++);
        data[5] = read_external_eeprom(addr++);
        data[6] = read_external_eeprom(addr++);
        data[7] = read_external_eeprom(addr++);
        data[8] = read_external_eeprom(addr++);
        data[9] = read_external_eeprom(addr++);

        putch(data[0]);
        putch(data[1]);
        putch(':');
        putch(data[2]);
        putch(data[3]);
        putch(':');
        putch(data[4]);
        putch(data[5]);
        putch(' ');

        putch(data[6]);
        putch(data[7]);
        putch(' ');

        putch(data[8]);
        putch(data[9]);

        puts("\r\n");
    }

    puts("========================\r\n");
}