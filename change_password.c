

#include <string.h>
#include <xc.h>
#include "main.h"
#include "change_password.h"

extern unsigned char operation;

void change_password(unsigned char key)
{
    static unsigned char once = 1;
    static unsigned char stage = 0;
    static unsigned char index = 0;

    static char pass1[5];
    static char pass2[5];

    unsigned char i;

    if(once)
    {
        clcd_print("                ", LINE1(0));
        clcd_print("                ", LINE2(0));

        clcd_print("ENTER NEW PASS", LINE1(0));
        clcd_print("____", LINE2(6));

        stage = 0;
        index = 0;
        once = 0;
    }

    if((key == SW1) && (index < 4))
    {
        if(stage == 0)
            pass1[index] = '1';
        else
            pass2[index] = '1';

        clcd_putch('*', LINE2(6 + index));
        index++;

        __delay_ms(200);
    }
    else if((key == SW2) && (index < 4))
    {
        if(stage == 0)
            pass1[index] = '0';
        else
            pass2[index] = '0';

        clcd_putch('*', LINE2(6 + index));
        index++;

        __delay_ms(200);
    }

    if(index == 4)
    {
        if(stage == 0)
        {
            pass1[4] = '\0';

            stage = 1;
            index = 0;

            clcd_print("                ", LINE1(0));
            clcd_print("                ", LINE2(0));

            clcd_print("CONFIRM PASS", LINE1(0));
            clcd_print("____", LINE2(6));
        }
        else
        {
            pass2[4] = '\0';

            if(strcmp(pass1, pass2) == 0)
            {
                for(i = 0; i < 4; i++)
                {
                    /* Store password at EEPROM address 100-103 */
                    write_external_eeprom(100 + i, pass1[i]);
                }

                clcd_print("                ", LINE1(0));
                clcd_print("                ", LINE2(0));

                clcd_print("PASSWORD", LINE1(3));
                clcd_print("CHANGED", LINE2(4));

                __delay_ms(500);
                __delay_ms(500);
                __delay_ms(500);
            }
            else
            {
                clcd_print("                ", LINE1(0));
                clcd_print("                ", LINE2(0));

                clcd_print("PASSWORD", LINE1(3));
                clcd_print("NOT MATCH", LINE2(3));

                __delay_ms(500);
                __delay_ms(500);
                __delay_ms(500);
            }

            once = 1;
            operation = 2;
        }
    }
}