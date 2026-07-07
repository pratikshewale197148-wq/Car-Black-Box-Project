

#pragma config WDTE = OFF

#include <xc.h>
#include "main.h"

unsigned char operation = 0;

void init_config(void)
{
    init_adc();
    init_clcd();
    init_digital_keypad();

    init_i2c(100000);
    init_ds1307();

    init_uart();

    init_password();
}

void main(void)
{
    unsigned char key;

    init_config();

    while(1)
    {
        key = read_digital_keypad(STATE);

        switch(operation)
        {
            case 0:

                dashboard(key);

                if(key == SW4)
                {
                    clcd_print("                ", LINE1(0));
                    clcd_print("                ", LINE2(0));
                    operation = 1;
                }

                break;

            case 1:

                login(key);

                break;

            case 2:

                menu(key);

                break;

            case 3:

                view_log(key);

                break;

            case 4:

                clear_log(key);

                break;

            case 5:

                download_log();

                operation = 2;

                break;

            case 6:

                set_time(key);

                break;

            case 7:

                change_password(key);

                break;
        }
    }
}