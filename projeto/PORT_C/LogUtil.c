/* j2c v4: LogUtil */
#include "j2c_all.h"

static void LogUtil_writeLine(File *f, const char *msg) ;

static void LogUtil_writeLine(File *f, const char *msg) {
    if (f != NULL && File_getParentFile(f) != NULL) File_mkdirs(File_getParentFile(f));
    FileOutputStream *w = FileOutputStream_newAppend(f, true);
    if (w != NULL) {
        const char *line = msg == NULL ? "<null>" : msg;
        OutputStream_write(((OutputStream *)(w)), (const uint8_t *)line, 0, (int32_t)strlen(line));
        OutputStream_write(((OutputStream *)(w)), (const uint8_t *)"\n", 0, 1);
        OutputStream_close(((OutputStream *)(w)));
    }
}

File * LogUtil_LOG_FILE;
bool LogUtil_start;
void LogUtil___init(LogUtil *self) {
    if (!self) return;
}

LogUtil *LogUtil_new(void) {
    LogUtil *self = (LogUtil *)J2C_OBJECT_CALLOC(1, sizeof(LogUtil));
    if (!self) return NULL;
    self->__cls = LogUtil_CLSID;
    LogUtil___init(self);
    return self;
}

/* parcial: 1 TODO */
void LogUtil_log(const char *msg) {
    if ((LogUtil_LOG_FILE == NULL)) LogUtil_LOG_FILE = AndroidData_getBaseFile(Utility_activ, "logcrash.txt");
    LogUtil_writeLine(LogUtil_LOG_FILE, msg);
}

/* parcial: 1 TODO */
void LogUtil_log2(const char *msg) {
    LogUtil_writeLine(AndroidData_getBaseFile(Utility_activ, "logError.txt"), msg);
}

/* parcial: 1 TODO */
void LogUtil_logDebug(const char *msg, const char *str) {
    LogUtil_writeLine(AndroidData_getBaseFile(Utility_activ, J2C_concat(str, ".txt")), msg);
}

void LogUtil__clinit(void) {
    LogUtil_LOG_FILE = NULL;
    LogUtil_start = false;
}

