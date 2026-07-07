
#include <xc.h>
#include <string.h>
#include "main.h"
#include "login.h"

char password[5];
char stored_password[5];

unsigned char index = 0;
unsigned char attempts = 3;

extern unsigned char operation;

void login(unsigned char key)
{
    static unsigned char once = 1;
    unsigned char i;

    if (once)
    {
        clcd_print("                ", LINE1(0));
        clcd_print("                ", LINE2(0));

        clcd_print("ENTER PASSWORD", LINE1(0));
        clcd_print("____", LINE2(6));

        index = 0;
        once = 0;
    }

    if ((key == SW1) && (index < 4))
    {
        password[index] = '1';
        clcd_putch('*', LINE2(6 + index));
        index++;
        __delay_ms(200);
    }
    else if ((key == SW2) && (index < 4))
    {
        password[index] = '0';
        clcd_putch('*', LINE2(6 + index));
        index++;
        __delay_ms(200);
    }

    if (index == 4)
    {
        password[4] = '\0';

        /* Read password from EEPROM location 100-103 */

        for (i = 0; i < 4; i++)
        {
            stored_password[i] = read_external_eeprom(100 + i);
        }

        stored_password[4] = '\0';

        if (strcmp(password, stored_password) == 0)
        {
            clcd_print("LOGIN SUCCESS ", LINE1(0));
            clcd_print("PLEASE WAIT.. ", LINE2(0));

            __delay_ms(500);
            __delay_ms(500);
            __delay_ms(500);

            attempts = 3;
            index = 0;
            once = 1;

            operation = 2;
        }
        else
        {
            attempts--;

            if (attempts > 0)
            {
                clcd_print("WRONG PASSWORD", LINE1(0));
                clcd_print("ATT LEFT :", LINE2(0));
                clcd_putch(attempts + '0', LINE2(11));

                __delay_ms(500);
                __delay_ms(500);
                __delay_ms(500);

                clcd_print("                ", LINE1(0));
                clcd_print("                ", LINE2(0));

                clcd_print("ENTER PASSWORD", LINE1(0));
                clcd_print("____", LINE2(6));

                index = 0;
            }
            else
            {
                clcd_print("SYSTEM BLOCKED", LINE1(0));
                clcd_print("RESET SYSTEM", LINE2(0));

                while (1);
            }
        }
    }
}