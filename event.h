#ifndef EVENT_H
#define EVENT_H

extern unsigned char clock_reg[3];
extern unsigned char speed[3];
extern char *event[];
extern int pos;
extern int event_count;

void store_event(void);

#endif