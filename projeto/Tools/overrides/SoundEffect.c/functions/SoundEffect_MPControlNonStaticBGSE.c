void SoundEffect_MPControlNonStaticBGSE(SoundEffect *self, const char * str, int32_t i) {
    if (VideoIndex_hasBgSe(Utility_activ, str, i)) {
        SoundEffect_MPControlNonStaticBGSESlow(self, str, i);
    } else {
        SoundEffect_waitVideoPause(self);
    }
}
