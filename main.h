
#ifndef MAIN_H
#define MAIN_H

#include <xc.h>
#include "clear_log.h"
#include "download_log.h"
#include "set_time.h"
#include "change_password.h"
#include "uart.h"
#include "view_log.h"
#include "adc.h"
#include "digital_keypad.h"
#include "clcd.h"
#include "i2c.h"
#include "ds1307.h"
#include "external_eeprom.h"

#include "login.h"
#include "event.h"
#include "menu.h"

/* Dashboard */
void dashboard(unsigned char key);

/* Login */
void login(unsigned char key);

/* EEPROM Password */
void init_password(void);

/* Global Variables */
extern unsigned char clock_reg[3];
extern unsigned char speed[3];
extern char *event[];
extern int pos;
extern int event_count;

/* Screen Control */
extern unsigned char operation;

#endif