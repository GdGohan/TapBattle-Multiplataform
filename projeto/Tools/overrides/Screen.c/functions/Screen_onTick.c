void Screen_onTick(Screen *self) {
    MediaPlayer * p = self->player;
    if ((((p == NULL) || (!self->previewing)) || self->done)) {
        return;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    int32_t pos = (MediaPlayer_getCurrentPosition(p) - self->previewStart);
    if ((pos >= self->previewLen)) {
        {
        Screen_endPreview(self);
        return;
        }
    }
    if ((pos < 0)) {
        (pos = 0);
    }
    float fade = fminf(1.0f, fminf((pos / ((float)(MusicMenu_FADE_IN_MS))), ((self->previewLen - pos) / ((float)(MusicMenu_FADE_OUT_MS)))));
    float v = (self->volume * fmaxf(0.0f, fade));
    MediaPlayer_setVolume(p, v, v);
    View_setScaleX(self->progress, (pos / ((float)(self->previewLen))));
    Handler_postDelayed(MenuKit_ui(), (Runnable)j2c_tramp_Runnable_run_0, self->tick, (int64_t)(MusicMenu_TICK_MS));
}
