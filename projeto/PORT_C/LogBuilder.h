/* j2c v4: LogBuilder (de TCBMan_2.java) */
#ifndef J2C_LOGBUILDER_H
#define J2C_LOGBUILDER_H

typedef struct LogBuilder {
    int32_t __cls;
    bool cancel;
    J2CSB * datas;
    J2CSB * detail;
    const char * name;
} LogBuilder;


void LogBuilder___init__0(LogBuilder *self);
LogBuilder *LogBuilder_new__0(void);
void LogBuilder___init__1(LogBuilder *self, void * var1);
LogBuilder *LogBuilder_new__1(void * var1);
void LogBuilder_init(LogBuilder *self, const char * var1);
void LogBuilder_putLog(LogBuilder *self, const char * var1, int8_t var2);
void LogBuilder_shoe(LogBuilder *self);
#endif
