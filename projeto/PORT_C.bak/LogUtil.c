/* j2c v4: LogUtil */
#include "j2c_all.h"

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
void LogUtil_log(const char * msg) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((LogUtil_LOG_FILE == NULL)) {
        (LogUtil_LOG_FILE = AndroidData_getFile(Utility_activ, "logcrash.txt"));
    }
    if ((!File_exists(File_getParentFile(LogUtil_LOG_FILE)))) {
        File_mkdirs(File_getParentFile(LogUtil_LOG_FILE));
    }
    BufferedWriter * w = BufferedWriter_new(J2C_TODO("new de classe externa", "OutputStreamWriter"));
    if ((LogUtil_start == false)) {
        (LogUtil_start = true);
    }
    BufferedWriter_write(w, msg);
    BufferedWriter_write(w, "\n");
    BufferedWriter_close(w);
}

/* parcial: 1 TODO */
void LogUtil_log2(const char * msg) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((LogUtil_LOG_FILE == NULL)) {
        (LogUtil_LOG_FILE = AndroidData_getFile(Utility_activ, "logError.txt"));
    }
    if ((!File_exists(File_getParentFile(LogUtil_LOG_FILE)))) {
        File_mkdirs(File_getParentFile(LogUtil_LOG_FILE));
    }
    BufferedWriter * w = BufferedWriter_new(J2C_TODO("new de classe externa", "OutputStreamWriter"));
    if ((LogUtil_start == false)) {
        (LogUtil_start = true);
    }
    BufferedWriter_write(w, msg);
    BufferedWriter_write(w, "\n");
    BufferedWriter_close(w);
}

/* parcial: 1 TODO */
void LogUtil_logDebug(const char * msg, const char * str) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((LogUtil_LOG_FILE == NULL)) {
        (LogUtil_LOG_FILE = AndroidData_getFile(Utility_activ, J2C_concat(str, ".txt")));
    }
    if ((!File_exists(File_getParentFile(LogUtil_LOG_FILE)))) {
        File_mkdirs(File_getParentFile(LogUtil_LOG_FILE));
    }
    BufferedWriter * w = BufferedWriter_new(J2C_TODO("new de classe externa", "OutputStreamWriter"));
    if ((LogUtil_start == false)) {
        (LogUtil_start = true);
    }
    BufferedWriter_write(w, msg);
    BufferedWriter_write(w, "\n");
    BufferedWriter_close(w);
}

void LogUtil__clinit(void) {
    LogUtil_LOG_FILE = NULL;
    LogUtil_start = false;
}

