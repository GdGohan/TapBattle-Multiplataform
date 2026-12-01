void SoundEffect_releaseAudio(SoundEffect *self) {
    /* Port: libera os PCM (o Java so soltava as referencias para o GC). Ver se_release_pcm no inicio do arquivo. */
    ap_plat_audio_lock();
    for (int32_t i = 0; (i < J2C_ALEN(self->wave)); (i++)) {
        {
        int8_t * old = self->wave[i];
        (self->wave[i] = NULL);
        se_release_pcm(old);
        if ((self->waveFile[i] != NULL)) {
            {
            File_delete(self->waveFile[i]);
            (self->waveFile[i] = NULL);
            }
        }
        }
    }
    (self->audio_count = 0);
    ap_plat_audio_unlock();
}
