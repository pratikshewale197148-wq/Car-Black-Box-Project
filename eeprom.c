

#include <xc.h>
#include "main.h"

void init_password(void)
{
    

    if(read_external_eeprom(100) == 0xFF)
    {
        write_external_eeprom(100,'1');
        write_external_eeprom(101,'0');
        write_external_eeprom(102,'1');
        write_external_eeprom(103,'0');
    }
}