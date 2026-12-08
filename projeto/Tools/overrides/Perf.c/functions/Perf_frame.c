void Perf_frame(void) {
    if ((((Perf_frames++) % 120) == 0)) {
        (Perf_enabled = Utility_DebugProfile());
    }
    if ((!Perf_enabled)) {
        return;
    }
    if ((((Perf_frames % 60) == 0) && (Perf_logged < 150))) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        LogUtil_logDebug(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("Perf: objsVivos=", Str_valueOfI((int32_t)(TCBManajer_liveObjects(GlobalWork_getTCBM(Utility_GetGlobalWork()))))), " char="), Str_valueOfI((int32_t)(TCBManajer_LoadData[3]))), "/"), Str_valueOfI((int32_t)(TCBManajer_LoadData[4]))), "logDebug");
        (Perf_logged++);
        }
    }
    int64_t now = J2C_nanos();
    if ((Perf_lastRun != 0LL)) {
        {
        int64_t ms = ((now - Perf_lastRun) / 1000000LL);
        if (((ms > 50) && (Perf_logged < 150))) {
            {
            J2CSB * sb = J2CSB_append(J2CSB_appendI(J2CSB_append(J2CSB_new(), "Perf: quadro="), ms), "ms");
            for (int32_t i = 0; (i < J2C_ALEN(Perf_NAMES)); (i++)) {
                {
                J2CSB_appendI(J2CSB_append(J2CSB_appendI(J2CSB_appendC(J2CSB_append(J2CSB_appendC(sb, ' '), Perf_NAMES[i]), '='), (Perf_acc[i] / 1000000LL)), "ms/"), Perf_cnt[i]);
                }
            }
            J2CSB_appendI(J2CSB_appendC(J2CSB_appendI(J2CSB_append(sb, " char="), TCBManajer_LoadData[3]), '/'), TCBManajer_LoadData[4]);
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            J2CSB_appendI(J2CSB_append(sb, " objsVivos="), TCBManajer_liveObjects(GlobalWork_getTCBM(Utility_GetGlobalWork())));
            LogUtil_logDebug(J2CSB_str(sb), "logDebug");
            (Perf_logged++);
            }
        }
        }
    }
    for (int32_t i = 0; (i < J2C_ALEN(Perf_acc)); (i++)) {
        {
        (Perf_acc[i] = 0LL);
        (Perf_cnt[i] = 0);
        }
    }
    (Perf_lastRun = now);
}
