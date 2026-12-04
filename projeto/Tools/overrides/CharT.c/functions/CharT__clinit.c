void CharT__clinit(void) {
    CharT_synchrospeed = 0;
    CharT_iPlayerNoT = 0;
    CharT_iPlayerSubT = NULL;
    CharT_KV = Pattern_compile("([A-Za-z][A-Za-z\\-_]*):\\s*(\\S+)");
    CharT_trules = J2CList_new();
    CharT_subFolders = J2CList_new();
    CharT_trulesStamp = INT64_MIN;
    CharT_pend = J2C_NEWARR(TRule *, 2);
    CharT_pendSeen = J2C_NEWARR(bool, 2);
}
