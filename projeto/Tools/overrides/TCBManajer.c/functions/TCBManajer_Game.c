/* Mede o tempo por estado (md) para o profiler. */
void TCBManajer_Game(TCBManajer *self, GlobalWork * var1, int32_t var2) {
    uint64_t t0_ = ap_prof_now_us();
    TCBManajer_GameInner(self, var1, var2);
    ap_prof_md(var2, ap_prof_now_us() - t0_);
}
