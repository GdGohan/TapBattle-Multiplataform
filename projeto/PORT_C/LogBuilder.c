/* j2c v4: LogBuilder */
#include "j2c_all.h"

void LogBuilder___init__0(LogBuilder *self) {
    if (!self) return;
    (self->detail = J2CSB_new());
    (self->datas = J2CSB_new());
    (self->cancel = false);
}

LogBuilder *LogBuilder_new__0(void) {
    LogBuilder *self = (LogBuilder *)J2C_OBJECT_CALLOC(1, sizeof(LogBuilder));
    if (!self) return NULL;
    self->__cls = LogBuilder_CLSID;
    LogBuilder___init__0(self);
    return self;
}

void LogBuilder___init__1(LogBuilder *self, void * var1) {
    if (!self) return;
    J2C_TODO("this(...)");
}

LogBuilder *LogBuilder_new__1(void * var1) {
    LogBuilder *self = (LogBuilder *)J2C_OBJECT_CALLOC(1, sizeof(LogBuilder));
    if (!self) return NULL;
    self->__cls = LogBuilder_CLSID;
    LogBuilder___init__1(self, var1);
    return self;
}

/* completo: 0 TODO */
void LogBuilder_init(LogBuilder *self, const char * var1) {
    (self->cancel = false);
    (self->name = J2C_strkeep(var1));
    J2CSB_setLen(self->detail, 0);
    J2CSB_setLen(self->datas, 0);
}

/* parcial: 2 TODO */
void LogBuilder_putLog(LogBuilder *self, const char * var1, int8_t var2) {
    if ((!self->cancel)) {
        {
        J2CSB_append(J2CSB_append(J2CSB_append(J2CSB_append(self->detail, var1), " len:"), J2C_TODO("campo de objeto externo", "byte.length")), "\n");
        int32_t var4 = J2C_TODO("campo de objeto externo", "byte.length");
        for (int32_t var3 = 0; (var3 < var4); (++var3)) {
            {
            int8_t var5 = 0;
            J2CSB_append(self->datas, Str_format("%02X", (int64_t)((var5 & 255))));
            }
        }
        }
    }
}

/* completo: 0 TODO */
void LogBuilder_shoe(LogBuilder *self) {
    if ((!self->cancel)) {
        {
        Log_e(self->name, J2CSB_str(self->detail));
        Log_e(self->name, J2CSB_str(self->datas));
        }
    }
}

