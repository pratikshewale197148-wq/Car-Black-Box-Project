
#include <xc.h>
#include "main.h"
#include "clear_log.h"

#define LOG_COUNT_ADDR   104

extern unsigned char operation;
extern int event_count;

void clear_log(unsigned char key)
{
    static unsigned char once = 1;

    if(once)
    {
        unsigned char i;

        /* Clear all log data (0 - 99) */
        for(i = 0; i < 100; i++)
        {
            write_external_eeprom(i, 0xFF);
        }

        /* Reset log count */
        event_count = 0;
        write_external_eeprom(LOG_COUNT_ADDR, 0);

        clcd_print(" LOGS CLEARED  ", LINE1(0));
        clcd_print("SUCCESSFULLY   ", LINE2(0));

        __delay_ms(500);
        __delay_ms(500);
        __delay_ms(500);

        once = 1;
        operation = 2;
    }
}