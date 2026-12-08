void Screen_startPreview(Screen *self, Track * t) {
    Screen_stopPreview(self);
    Screen_setStatus(self, J2C_concat(J2C_concat(MenuKit_tr("Loading ", "Carregando "), t->name), "…"));
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            MediaPlayer * p = MediaPlayer_new();
            (self->player = p);
            if ((!Screen_setSource(self, p, t->file))) {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("sem fonte de áudio para ", t->file)))))) { J2C_ex_pop(&j2c_tf1); return; }   /* ninguem captura: sai como o Java (sem o crash) */
            }
            MediaPlayer_setOnPreparedListener(p, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onPrepared_1, (void *)(Screen_anon7_new(self)));
            MediaPlayer_setOnSeekCompleteListener(p, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onSeekComplete_1, (void *)(Screen_anon8_new(self, t)));
            MediaPlayer_setOnCompletionListener(p, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onCompletion_1, (void *)(Screen_anon9_new(self)));
            MediaPlayer_setOnErrorListener(p, (MediaPlayer_ErrorListener)j2c_tramp_MediaPlayer_ErrorListener_onError_3, (void *)(Screen_anon10_new(self, t)));
            MediaPlayer_prepareAsync(p);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Log_w(MusicMenu_TAG, J2C_concat("Prévia falhou: ", J2C_ex_toString(e)));
                Screen_stopPreview(self);
                Screen_setStatus(self, J2C_concat(MenuKit_tr("Could not play ", "Não foi possível tocar "), t->name));
            }
        }
    }
}
