void SoundEffect_ensureVoices(SoundEffect *self) {
    if ((self->at == NULL)) {
        {
        (self->at = J2C_NEWARR(AudioTrack *, 3));
        for (int32_t i = 0; (i < 3); (i++)) {
            {
            if ((self->audio_thread[i] == NULL)) {
                {
                (self->audio_thread[i] = audioThread_new(self));
                }
            }
            audioThread_setData(self->audio_thread[i], i);
            (self->play_thread[i] = Thread_new((Task)audioThread_run, self->audio_thread[i]));   /* antes: o objeto era passado como funcao -> SIGSEGV ao tocar o 1o audio */
            Thread_start(self->play_thread[i]);
            }
        }
        }
    }
}
