void LogUtil_log(const char *msg) {
    if ((LogUtil_LOG_FILE == NULL)) LogUtil_LOG_FILE = AndroidData_getBaseFile(Utility_activ, "logcrash.txt");
    LogUtil_writeLine(LogUtil_LOG_FILE, msg);
}
