void LogUtil_log2(const char *msg) {
    LogUtil_writeLine(AndroidData_getBaseFile(Utility_activ, "logError.txt"), msg);
}
