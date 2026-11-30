void SoundEffect_MPControlNonStatic(SoundEffect *self, int32_t i) {
    if (VideoIndex_hasSe(Utility_activ, i)) {
        SoundEffect_MPControlNonStaticSlow(self, i);
    } else {
        SoundEffect_waitVideoPause(self);
    }
}
