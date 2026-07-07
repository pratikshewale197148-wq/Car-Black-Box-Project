

#include <xc.h>
#include "main.h"
#include "menu.h"

extern unsigned char operation;

char *menu_list[] =
{
    "View Log",
    "Clear Log",
    "Download Log",
    "Set Time",
    "Change Passwd"
};

unsigned char menu_pos = 0;

void menu(unsigned char key)
{
    static unsigned char old_menu = 255;

    if(key == SW2)
    {
        if(menu_pos < 4)
            menu_pos++;
    }
    else if(key == SW1)
    {
        if(menu_pos > 0)
            menu_pos--;
    }

    if(old_menu != menu_pos)
    {
        clcd_print("                ", LINE1(0));
        clcd_print("                ", LINE2(0));

        if(menu_pos == 0)
        {
            clcd_putch('*', LINE1(0));
            clcd_print(menu_list[0], LINE1(2));
            clcd_print(menu_list[1], LINE2(2));
        }
        else if(menu_pos == 4)
        {
            clcd_print(menu_list[3], LINE1(2));
            clcd_putch('*', LINE2(0));
            clcd_print(menu_list[4], LINE2(2));
        }
        else
        {
            clcd_print(menu_list[menu_pos - 1], LINE1(2));
            clcd_putch('*', LINE2(0));
            clcd_print(menu_list[menu_pos], LINE2(2));
        }

        old_menu = menu_pos;
    }

    if(key == SW4)
    {
        switch(menu_pos)
        {
            case 0:
                operation = 3;      // View Log
                break;

            case 1:
                operation = 4;      // Clear Log
                break;

            case 2:
                operation = 5;      // Download Log
                break;

            case 3:
                operation = 6;      // Set Time
                break;

            case 4:
                operation = 7;      // Change Password
                break;
        }
    }
}