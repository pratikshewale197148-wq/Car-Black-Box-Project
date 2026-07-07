

#include <xc.h>
#include "main.h"
#include "event.h"

#define LOG_COUNT_ADDR   104

int event_count;
static unsigned char address;

void store_event(void)
{
    unsigned char hr, min, sec;

    /* Read current log count from EEPROM */
    event_count = read_external_eeprom(LOG_COUNT_ADDR);

    if(event_count == 0xFF)
        event_count = 0;

    address = event_count * 10;

    if(address >= 100)
        address = 0;

    /* Hour */
    hr = ((clock_reg[0] >> 4) & 0x03) + '0';
    write_external_eeprom(address++, hr);

    hr = (clock_reg[0] & 0x0F) + '0';
    write_external_eeprom(address++, hr);

    /* Minute */
    min = ((clock_reg[1] >> 4) & 0x07) + '0';
    write_external_eeprom(address++, min);

    min = (clock_reg[1] & 0x0F) + '0';
    write_external_eeprom(address++, min);

    /* Second */
    sec = ((clock_reg[2] >> 4) & 0x07) + '0';
    write_external_eeprom(address++, sec);

    sec = (clock_reg[2] & 0x0F) + '0';
    write_external_eeprom(address++, sec);

    /* Event */
    write_external_eeprom(address++, event[pos][0]);
    write_external_eeprom(address++, event[pos][1]);

    /* Speed */
    write_external_eeprom(address++, speed[0]);
    write_external_eeprom(address++, speed[1]);

    if(event_count < 10)
        event_count++;

    write_external_eeprom(LOG_COUNT_ADDR, event_count);
}