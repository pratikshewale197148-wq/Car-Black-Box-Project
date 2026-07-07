
#include <xc.h>
#include "main.h"
#include "set_time.h"

extern unsigned char operation;

static unsigned char hour;
static unsigned char min;
static unsigned char sec;

void set_time(unsigned char key)
{
    static unsigned char once = 1;
    static unsigned char field = 0;

    if(once)
    {
        get_time(clock_reg);

        hour = ((clock_reg[0] >> 4) * 10) + (clock_reg[0] & 0x0F);
        min  = ((clock_reg[1] >> 4) * 10) + (clock_reg[1] & 0x0F);
        sec  = ((clock_reg[2] >> 4) * 10) + (clock_reg[2] & 0x0F);

        once = 0;
    }

    if(key == SW2)
    {
        field++;

        if(field > 2)
            field = 0;
    }

    if(key == SW1)
    {
        switch(field)
        {
            case 0:
                hour++;
                if(hour == 24)
                    hour = 0;
                break;

            case 1:
                min++;
                if(min == 60)
                    min = 0;
                break;

            case 2:
                sec++;
                if(sec == 60)
                    sec = 0;
                break;
        }
    }

    clcd_print("SET TIME", LINE1(3));

    clcd_putch((hour / 10) + '0', LINE2(0));
    clcd_putch((hour % 10) + '0', LINE2(1));
    clcd_putch(':', LINE2(2));

    clcd_putch((min / 10) + '0', LINE2(3));
    clcd_putch((min % 10) + '0', LINE2(4));
    clcd_putch(':', LINE2(5));

    clcd_putch((sec / 10) + '0', LINE2(6));
    clcd_putch((sec % 10) + '0', LINE2(7));

    if(key == SW4)
    {
        write_ds1307(HOUR_ADDR,
                ((hour / 10) << 4) | (hour % 10));

        write_ds1307(MIN_ADDR,
                ((min / 10) << 4) | (min % 10));

        write_ds1307(SEC_ADDR,
                ((sec / 10) << 4) | (sec % 10));

        clcd_print("                ", LINE1(0));
        clcd_print("                ", LINE2(0));

        clcd_print(" TIME UPDATED ", LINE1(0));
        clcd_print("SUCCESSFULLY", LINE2(2));

        __delay_ms(500);
        __delay_ms(500);
        __delay_ms(500);

        once = 1;
        field = 0;

        operation = 2;
    }
}