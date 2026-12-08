void Screen_stopPreview(Screen *self) {
    Handler_removeCallbacks(MenuKit_ui(), (Runnable)j2c_tramp_Runnable_run_0, self->tick);
    (self->previewing = false);
    if ((self->progress != NULL)) {
        View_setScaleX(self->progress, 0.0f);
    }
    MediaPlayer * p = self->player;
    (self->player = NULL);
    if ((p != NULL)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        MediaPlayer_setOnPreparedListener(p, NULL, NULL);
        MediaPlayer_setOnSeekCompleteListener(p, NULL, NULL);
        MediaPlayer_setOnCompletionListener(p, NULL, NULL);
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                MediaPlayer_stop(p);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * ignored = j2c_te1;
                    (void)ignored;
                }
            }
        }
        {
            J2CExFrame j2c_tf2;
            static const int32_t j2c_tc2[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
            if (setjmp(j2c_tf2.jb) == 0) {
                MediaPlayer_release(p);
                J2C_ex_pop(&j2c_tf2);
            } else {
                void *j2c_te2 = j2c_tf2.exc;
                if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                    void * ignored = j2c_te2;
                    (void)ignored;
                }
            }
        }
        }
    }
}
