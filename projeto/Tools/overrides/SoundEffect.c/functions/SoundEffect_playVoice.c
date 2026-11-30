void SoundEffect_playVoice(SoundEffect *self, int32_t voice) {
    /* J2C_REVIEW: try/catch aproximado */
    int32_t idx = self->audio_playno[voice];
    int8_t * pcm = self->wave[idx];
    if (((pcm == NULL) || (J2C_ALEN(pcm) == 0))) {
        return;
    }
    AudioTrack * t = SoundEffect_trackFor(self, voice, self->waveRate[idx], self->waveCh[idx]);
    if ((t == NULL)) {
        return;
    }
    AudioTrack_setStereoVolume(t, self->audio_volume, self->audio_volume);
    AudioTrack_play(t);
    AudioTrack_writeCompat(t, pcm, 0, J2C_ALEN(pcm));
    AudioTrack_flush(t);
    AudioTrack_stop(t);
    J2C_TODO("try/catch não traduzido", "Throwable");
}
