void SoundEffect_playVoice(SoundEffect *self, int32_t voice) {
    /* J2C_REVIEW: try/catch aproximado */
    /* Port: le o PCM e o marca em uso na mesma secao critica de releaseAudio (ver se_release_pcm). */
    ap_plat_audio_lock();
    int32_t idx = self->audio_playno[voice];
    int8_t * pcm = (idx >= 0 && idx < J2C_ALEN(self->wave)) ? self->wave[idx] : NULL;
    int32_t rate = pcm ? self->waveRate[idx] : 0, ch = pcm ? self->waveCh[idx] : 0;
    if (pcm && voice >= 0 && voice < SE_VOICES) se_busy[voice] = pcm;
    ap_plat_audio_unlock();
    if (((pcm == NULL) || (J2C_ALEN(pcm) == 0))) {
        goto done;
    }
    AudioTrack * t = SoundEffect_trackFor(self, voice, rate, ch);
    if ((t == NULL)) {
        goto done;
    }
    AudioTrack_setStereoVolume(t, self->audio_volume, self->audio_volume);
    AudioTrack_play(t);
    AudioTrack_writeCompat(t, pcm, 0, J2C_ALEN(pcm));
    AudioTrack_flush(t);
    AudioTrack_stop(t);
done:
    if (voice >= 0 && voice < SE_VOICES) {
        ap_plat_audio_lock();
        se_busy[voice] = NULL;
        se_collect_pending(pcm);
        ap_plat_audio_unlock();
    }
}
