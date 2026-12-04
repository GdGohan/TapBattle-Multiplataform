void NetFile_netBegin(const char * url, const char * path) {
    tcb_dl_drop(&s_dl);
    s_dl = tcb_dl_new(url, path);
    if (s_dl != NULL) Thread_start(Thread_new((Task)tcb_dl_run, s_dl));
}
