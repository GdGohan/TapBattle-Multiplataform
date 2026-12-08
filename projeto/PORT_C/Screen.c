/* j2c v4: Screen */
#include "j2c_all.h"

static int scr_count(void *u) ;
static View *scr_view(void *u, int pos, View *convert) ;

/* BaseAdapter do Java -> ListAdapter do toolkit. */
static int scr_count(void *u) { return TrackAdapter_getCount((TrackAdapter *)u); }
static View *scr_view(void *u, int pos, View *convert) { (void)convert; return TrackAdapter_getView((TrackAdapter *)u, pos, NULL, NULL); }

void Screen___init(Screen *self, Context * ctx, const char * current, float volume, Listener * listener) {
    if (!self) return;
    (self->ctx = ctx);
    (self->current = J2C_strkeep(((current == NULL) ? "" : current)));
    (self->volume = volume);
    (self->listener = listener);
    (self->loader = ImageLoader_new(ctx));
    (self->musicDir = Utility_getFolder("Music"));
    (self->gallery = MenuKit_listImages(self->musicDir));
}

Screen *Screen_new(Context * ctx, const char * current, float volume, Listener * listener) {
    Screen *self = (Screen *)J2C_OBJECT_CALLOC(1, sizeof(Screen));
    if (!self) return NULL;
    self->__cls = Screen_CLSID;
    self->tracks = J2CList_new();
    self->armed = (-1);
    self->galleryIndex = (-1);
    self->tick = Screen_anon1_new(self);
    Screen___init(self, ctx, current, volume, listener);
    return self;
}

/* completo: 0 TODO */
void Screen_loadTracks(Screen *self) {
    J2CList * seen = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(MenuKit_readEntries(AndroidData_getFile(self->ctx, "Config/AudioSND.dac"), "$SND_")); j2c_iNone++) {
        Entry * e = (Entry *)J2CList_get(MenuKit_readEntries(AndroidData_getFile(self->ctx, "Config/AudioSND.dac"), "$SND_"), j2c_iNone);
        {
        if ((!J2CList_addUniqueK(seen, (void *)(J2C_strkeep(e->key)), J2C_K_STR))) {
            continue;
        }
        J2CList_add(self->tracks, (void *)(Track_new(e->key, e->label, Screen_trackExists(self, e->key))));
        }
    }
    for (int32_t i = 0; (i < J2CList_size(self->tracks)); (i++)) {
        {
        if (Str_eq(((Track *)(J2CList_get(self->tracks, i)))->file, self->current)) {
            {
            (self->cursor = i);
            break;
            }
        }
        }
    }
}

/* completo: 0 TODO */
bool Screen_trackExists(Screen *self, const char * name) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if (AndroidData_assets) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                InputStream * in = AssetManager_openIS(Context_getAssets(self->ctx), J2C_concat(name, ".ogg"));
                InputStream_close(in);
                bool j2c_return_2 = true;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * ignored = j2c_te1;
                    (void)ignored;
                }
            }
        }
        }
    }
    return File_isFile(AndroidData_getFile(self->ctx, J2C_concat(name, ".ogg")));
}

/* parcial: 2 TODO */
void Screen_show(Screen *self) {
    Screen_loadTracks(self);
    if ((J2CList_size(self->tracks) == 0)) {
        {
        Log_w(MusicMenu_TAG, "Config/AudioSND.dac sem músicas");
        ImageLoader_close(self->loader);
        j2c_virt_onCancel_0((void *)(self->listener));
        j2c_virt_onClosed_0((void *)(self->listener));
        return;
        }
    }
    (self->overlay = Overlay_create(self->ctx, Screen_anon2_new(self)));
    if ((self->overlay == NULL)) {
        {
        ImageLoader_close(self->loader);
        j2c_virt_onCancel_0((void *)(self->listener));
        j2c_virt_onClosed_0((void *)(self->listener));
        return;
        }
    }
    Screen_build(self, self->overlay->root);
    Overlay_show(self->overlay);
    MenuKit_playSound(self->ctx, "select_music.ogg");
    ListView_setSelection(self->list, J2C_maxI(0, (self->cursor - 2)));
    if ((!(J2CList_size(self->gallery) == 0))) {
        Screen_shiftGallery(self, 0);
    } else {
        Backdrop_show(self->backdrop, GradientDrawable_vertical(0xFF0C8F0C, 0xFF065206), false);
    }
}

/* parcial: 5 TODO */
void Screen_build(Screen *self, FrameLayout * root) {
    (self->backdrop = Backdrop_new(self->ctx, root));
    MenuKit_addFx__1(self->ctx, root, (J2CList_size(self->gallery) == 0));
    View * dim = View_new();
    View_setBackgroundColor(dim, 0x66000000);
    ViewGroup_addView(root, dim, LayoutParams_newA(-1, -1));
    FrameLayout * ui = FrameLayout_new();
    View_setPadding(ui, MenuKit_dp(self->ctx, 28), MenuKit_dp(self->ctx, 16), MenuKit_dp(self->ctx, 28), MenuKit_dp(self->ctx, 16));
    ViewGroup_addView(root, ui, LayoutParams_newA(-1, -1));
    LinearLayout * panel = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(panel, 1);
    View_setBackground(panel, MenuKit_panelBackground(self->ctx));
    View_setPadding(panel, MenuKit_dp(self->ctx, 26), MenuKit_dp(self->ctx, 14), MenuKit_dp(self->ctx, 20), MenuKit_dp(self->ctx, 12));
    ViewGroup_addView(ui, panel, LayoutParams_newG(MenuKit_dp(self->ctx, 400), -1, Gravity_LEFT));
    const char * * stepNames = PreBattle_steps;
    ViewGroup_addView(panel, MenuKit_banner__1(self->ctx, ((stepNames != NULL) ? J2C_concat(J2C_concat(J2C_concat(MenuKit_tr("Step ", "Etapa "), Str_valueOfI((int32_t)((PreBattle_stepIndex + 1)))), "/"), Str_valueOfI((int32_t)(J2C_ALEN(stepNames)))) : MenuKit_tr("Battle", "Batalha")), MenuKit_tr("Music", "Música")), NULL);
    View * stepsView = MenuKit_stepBar(self->ctx, stepNames, PreBattle_stepIndex);
    if ((stepsView != NULL)) {
        {
        LayoutParams * sl = LayoutParams_newA(-2, -2);
        (sl->mt = MenuKit_dp(self->ctx, 6));
        ViewGroup_addView(panel, stepsView, sl);
        }
    }
    TextView * hint = MenuKit_label(self->ctx, MenuKit_tr("Tap to preview • tap again to select", "Toque para ouvir • toque de novo para escolher"), 13, 0xFFFFD699, false);
    View_setPadding(hint, 0, MenuKit_dp(self->ctx, 8), 0, MenuKit_dp(self->ctx, 8));
    ViewGroup_addView(panel, hint, NULL);
    (self->list = ListView_new());
    ListView_setDivider(self->list, NULL, NULL);
    J2C_TODO("API externa sem esse metodo", "ListView.setDividerHeight");
    J2C_TODO("API externa sem esse metodo", "ListView.setSelector");
    View_setFocusable(self->list, false);
    J2C_TODO("API externa sem esse metodo", "ListView.setOverScrollMode");
    (self->adapter = TrackAdapter_new(self));
    ListView_setAdapter(self->list, &(ListAdapter){ scr_count, NULL, scr_view, self->adapter });
    ListView_setOnItemClickListener(self->list, (OnItemClickCb)j2c_tramp_OnItemClickCb_onItemClick_3, (void *)(Screen_anon3_new(self)));
    ViewGroup_addView(panel, self->list, LayoutParams_newW(-1, 0, 1.0f));
    FrameLayout * bar = FrameLayout_new();
    View_setBackgroundColor(bar, 0x33FFFFFF);
    (self->progress = View_new());
    View_setBackgroundColor(self->progress, MenuKit_BLUE);
    View_setPivotX(self->progress, 0.0f);
    View_setScaleX(self->progress, 0.0f);
    ViewGroup_addView(bar, self->progress, LayoutParams_newA(-1, -1));
    LayoutParams * barLp = LayoutParams_newA(-1, MenuKit_dp(self->ctx, 3));
    (barLp->mt = MenuKit_dp(self->ctx, 8));
    ViewGroup_addView(panel, bar, barLp);
    (self->status = MenuKit_label(self->ctx, "", 13, 0xCCFFFFFF, false));
    View_setPadding(self->status, 0, MenuKit_dp(self->ctx, 6), 0, 0);
    TextView_setSingleLine(self->status, true);
    ViewGroup_addView(panel, self->status, NULL);
    TextView * close = MenuKit_pill(self->ctx, MenuKit_tr("Keep default", "Manter padrão"), Screen_anon4_new(self));
    ViewGroup_addView(ui, close, LayoutParams_newG(-2, -2, (Gravity_TOP | Gravity_RIGHT)));
    if ((J2CList_size(self->gallery) > 1)) {
        {
        LinearLayout * arrows = LinearLayout_new(self->ctx);
        LinearLayout_setOrientation(arrows, 0);
        int32_t b = MenuKit_dp(self->ctx, 64);
        LayoutParams * lp = LayoutParams_newA(b, b);
        (lp->ml = MenuKit_dp(self->ctx, 10));
        ViewGroup_addView(arrows, MenuKit_arrowButton(self->ctx, false, Screen_anon5_new(self)), lp);
        ViewGroup_addView(arrows, MenuKit_arrowButton(self->ctx, true, Screen_anon6_new(self)), lp);
        ViewGroup_addView(ui, arrows, LayoutParams_newG(-2, -2, (Gravity_BOTTOM | Gravity_RIGHT)));
        }
    }
    Screen_setStatus(self, MenuKit_tr("Select a track", "Escolha uma faixa"));
}

/* completo: 0 TODO */
void Screen_setStatus(Screen *self, const char * s) {
    TextView_setText(self->status, s);
}

/* parcial: 1 TODO */
void Screen_moveCursor(Screen *self, int32_t delta) {
    if (self->done) {
        return;
    }
    int32_t n = J2CList_size(self->tracks);
    (self->cursor = ((((self->cursor + delta) % n) + n) % n));
    MenuKit_sfx(self->ctx, "menu_move.ogg");
    ListView_notifyDataSetChanged(self->list);
    ListView_smoothScrollToPosition(self->list, self->cursor);
}

/* parcial: 2 TODO */
void Screen_tap(Screen *self, int32_t position) {
    if (((self->done || (position < 0)) || (position >= J2CList_size(self->tracks)))) {
        return;
    }
    Track * t = ((Track *)(J2CList_get(self->tracks, position)));
    (self->cursor = position);
    if ((!t->available)) {
        {
        (self->armed = (-1));
        Screen_stopPreview(self);
        Screen_setStatus(self, J2C_concat(J2C_concat(MenuKit_tr("File not found: ", "Arquivo não encontrado: "), t->file), ".ogg"));
        ListView_notifyDataSetChanged(self->list);
        return;
        }
    }
    if ((position == self->armed)) {
        {
        Screen_confirm(self, t);
        return;
        }
    }
    (self->armed = position);
    Screen_showGalleryFor(self, t);
    Screen_startPreview(self, t);
    ListView_notifyDataSetChanged(self->list);
}

/* completo: 0 TODO */
void Screen_confirm(Screen *self, Track * t) {
    if (self->done) {
        return;
    }
    (self->done = true);
    Screen_teardown(self);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            j2c_virt_onChosen_1((void *)(self->listener), t->file);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                j2c_virt_onClosed_0((void *)(self->listener));
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            j2c_virt_onClosed_0((void *)(self->listener));
        }
    }
}

/* completo: 0 TODO */
void Screen_cancel(Screen *self) {
    if (self->done) {
        return;
    }
    (self->done = true);
    Screen_teardown(self);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            j2c_virt_onCancel_0((void *)(self->listener));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                j2c_virt_onClosed_0((void *)(self->listener));
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            j2c_virt_onClosed_0((void *)(self->listener));
        }
    }
}

/* completo: 0 TODO */
void Screen_teardown(Screen *self) {
    Screen_stopPreview(self);
    Backdrop_stop(self->backdrop);
    Overlay_dismiss(self->overlay);
    ImageLoader_close(self->loader);
}

/* completo: 0 TODO */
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

/* completo: 0 TODO */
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

/* parcial: 1 TODO */
void Screen_endPreview(Screen *self) {
    Screen_stopPreview(self);
    if (((self->armed >= 0) && (self->armed < J2CList_size(self->tracks)))) {
        {
        Screen_setStatus(self, J2C_concat(MenuKit_tr("Tap again to select: ", "Toque de novo para escolher: "), ((Track *)(J2CList_get(self->tracks, self->armed)))->name));
        }
    }
    ListView_notifyDataSetChanged(self->list);
}

/* completo: 0 TODO */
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

/* parcial: 3 TODO */
bool Screen_setSource(Screen *self, MediaPlayer * p, const char * name) {
    if (AndroidData_assets) {
        {
        /* J2C_REVIEW: try/catch aproximado */
        AssetFileDescriptor * afd = AssetManager_openFd(Context_getAssets(self->ctx), J2C_concat(name, ".ogg"), NULL);
        /* J2C_REVIEW: try/catch aproximado */
        MediaPlayer_setDataSourceAsset(p, afd);
        J2C_TODO("finally só no fluxo normal");
        AssetFileDescriptor_close(afd);
        return true;
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
    }
    File * f = AndroidData_getFile(self->ctx, J2C_concat(name, ".ogg"));
    if ((!File_isFile(f))) {
        return false;
    }
    MediaPlayer_setDataSource(p, File_getAbsolutePath(f));
    return true;
}

/* completo: 0 TODO */
File * Screen_copyAssetToCache(Screen *self, const char * name) {
    File * out = File_new2(Context_getCacheDir(self->ctx), J2C_concat(J2C_concat("preview_", name), ".ogg"));
    if ((File_isFile(out) && (File_length(out) > 0))) {
        return out;
    }
    InputStream * volatile in = NULL;
    OutputStream * volatile os = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (in = AssetManager_openIS(Context_getAssets(self->ctx), J2C_concat(name, ".ogg")));
            (os = FileOutputStream_new(out));
            int8_t * buf = J2C_NEWARR(int8_t, (16 * 1024));
            int32_t volatile n;
            while (((n = InputStream_readArray(in, buf)) > 0)) {
                OutputStream_write(os, buf, 0, n);
            }
            File * j2c_return_2 = out;
            J2C_ex_pop(&j2c_tf1);
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((in != NULL)) {
                InputStream_close(in);
            }
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((os != NULL)) {
                OutputStream_close(os);
            }
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                File * j2c_return_3 = NULL;
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((in != NULL)) {
                    InputStream_close(in);
                }
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((os != NULL)) {
                    OutputStream_close(os);
                }
                return j2c_return_3;
            } else {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((in != NULL)) {
                    InputStream_close(in);
                }
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((os != NULL)) {
                    OutputStream_close(os);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((in != NULL)) {
                InputStream_close(in);
            }
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((os != NULL)) {
                OutputStream_close(os);
            }
        }
    }
}

/* completo: 0 TODO */
void Screen_shiftGallery(Screen *self, int32_t delta) {
    int32_t n = J2CList_size(self->gallery);
    if ((self->done || (n == 0))) {
        return;
    }
    (self->galleryIndex = ((self->galleryIndex < 0) ? 0 : ((((self->galleryIndex + delta) % n) + n) % n)));
    Screen_loadBackdrop(self, ((File *)(J2CList_get(self->gallery, self->galleryIndex))), (delta != 0));
    if ((n > 1)) {
        {
        ImageLoader_prefetch(self->loader, ((File *)(J2CList_get(self->gallery, ((self->galleryIndex + 1) % n)))));
        ImageLoader_prefetch(self->loader, ((File *)(J2CList_get(self->gallery, (((self->galleryIndex - 1) + n) % n)))));
        }
    }
}

/* completo: 0 TODO */
void Screen_showGalleryFor(Screen *self, Track * t) {
    File * f = MenuKit_findImage(self->musicDir, t->file);
    if ((f == NULL)) {
        return;
    }
    int32_t at = J2CList_indexOfK(self->gallery, ((const void *)(f)), J2C_K_PTR);
    if ((at >= 0)) {
        (self->galleryIndex = at);
    }
    Screen_loadBackdrop(self, f, true);
}

/* completo: 0 TODO */
void Screen_loadBackdrop(Screen *self, File * f, bool animate) {
    int32_t mine = (++self->token);
    ImageLoader_load(self->loader, f, Screen_anon11_new(self, animate, mine));
}

