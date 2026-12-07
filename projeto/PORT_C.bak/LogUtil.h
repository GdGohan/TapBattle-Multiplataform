/* j2c v4: LogUtil (de LogUtil.java) */
#ifndef J2C_LOGUTIL_H
#define J2C_LOGUTIL_H

typedef struct LogUtil {
    int32_t __cls;
} LogUtil;

extern File * LogUtil_LOG_FILE;
extern bool LogUtil_start;

void LogUtil___init(LogUtil *self);
LogUtil *LogUtil_new(void);
void LogUtil_log(const char * msg);
void LogUtil_log2(const char * msg);
void LogUtil_logDebug(const char * msg, const char * str);
void LogUtil__clinit(void);
#endif
