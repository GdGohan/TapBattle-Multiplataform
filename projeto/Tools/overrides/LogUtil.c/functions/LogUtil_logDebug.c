void LogUtil_logDebug(const char *msg, const char *str) {
    LogUtil_writeLine(AndroidData_getBaseFile(Utility_activ, J2C_concat(str, ".txt")), msg);
}
