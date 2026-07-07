

#include <xc.h>
#include "main.h"
#include "event.h"

unsigned char clock_reg[3];
unsigned char speed[3] = {0};

char *event[] =
{
    "ON",
    "GN",
    "G1",
    "G2",
    "G3",
    "G4",
    "GR",
    "C "
};

int pos = 0;
unsigned int adc_val;

void dashboard(unsigned char key)
{
    static unsigned char once = 1;

    clcd_print(" TIME     EV  SP", LINE1(0));

    /* Read RTC */
    get_time(clock_reg);
    display_time(clock_reg);

    /* Read Speed */
    adc_val = read_adc(CHANNEL0) / 10.23;

    speed[0] = (adc_val / 10) + '0';
    speed[1] = (adc_val % 10) + '0';
    speed[2] = '\0';

    /* Store ON event only once after power ON */
    if(once)
    {
        store_event();
        once = 0;
    }

    /* Gear Increment */
    if(key == SW1)
    {
        if(pos == 7)
            pos = 1;

        if(pos < 6)
        {
            pos++;
            store_event();
        }
    }

    /* Gear Decrement */
    else if(key == SW2)
    {
        if(pos == 7)
            pos = 1;

        if(pos > 1)
        {
            pos--;
            store_event();
        }
    }

    /* Collision */
    else if(key == SW3)
    {
        pos = 7;
        store_event();
    }

    clcd_print(event[pos], LINE2(10));
    clcd_print((char *)speed, LINE2(14));
}