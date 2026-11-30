void SoundEffect_MPControlNonStaticBG(SoundEffect *self, const char * str) {
    if (VideoIndex_hasBg(Utility_activ, str)) {
        SoundEffect_MPControlNonStaticBGSlow(self, str);
    } else {
        SoundEffect_waitVideoPause(self);
    }
}
