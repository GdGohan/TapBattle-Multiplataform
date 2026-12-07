/* j2c v4: Event (de ExtraModes.java) */
#ifndef J2C_EVENT_H
#define J2C_EVENT_H

typedef struct Event {
    int32_t __cls;
    const char * id;
    const char * name;
    const char * desc;
    int32_t * cpu;
    int32_t * back;
    int32_t player;
    int32_t cpuLevel;
    int32_t rewardZeni;
    bool repeat;
    int64_t start;
    int64_t end;
} Event;


void Event___init(Event *self);
Event *Event_new(void);
#endif
