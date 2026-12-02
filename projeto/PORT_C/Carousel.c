/* j2c v4: Carousel */
#include "j2c_all.h"

void Carousel___init(Carousel *self, Context * ctx) {
    if (!self) return;
    (self->ctx = ctx);
    (self->loader = ImageLoader_new(ctx));
}

Carousel *Carousel_new(Context * ctx) {
    Carousel *self = (Carousel *)J2C_OBJECT_CALLOC(1, sizeof(Carousel));
    if (!self) return NULL;
    self->__cls = Carousel_CLSID;
    self->stages = J2CList_new();
    Carousel___init(self, ctx);
    return self;
}

/* completo: 0 TODO */
void Carousel_loadStages(Carousel *self) {
    File * dir = AndroidData_getFile(self->ctx, "Back");
    (self->defaultFile = MenuKit_findImage(dir, "default"));
    J2CList * entries = MenuKit_readEntries(AndroidData_getFile(self->ctx, "Config/BackNo.dac"), "$BACK_");
    J2CList * pool = MenuKit_listImages(dir);
    J2CList * explicit = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(entries); j2c_iNone++) {
        Entry * e = (Entry *)J2CList_get(entries, j2c_iNone);
        {
        if ((Str_len(e->extra) > 0)) {
            J2CList_addUniqueK(explicit, (void *)(J2C_strkeep(Str_toLower(e->extra))), J2C_K_STR);
        }
        }
    }
    for (int32_t i = (J2CList_size(pool) - 1); (i >= 0); (i--)) {
        {
        if (J2CList_containsK(explicit, ((const void *)(Str_toLower(File_getName(((File *)(J2CList_get(pool, i))))))), J2C_K_STR)) {
            J2CList_removeAt(pool, i);
        }
        }
    }
    int32_t j2c_auto = 0;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(entries); j2c_iNone++) {
        Entry * e = (Entry *)J2CList_get(entries, j2c_iNone);
        {
        int32_t volatile id;
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                (id = ((int32_t)(J2C_parseIntRadix((const char *)(e->key), (int32_t)(10)))));
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                    void * ex = j2c_te1;
                    (void)ex;
                    Log_w(MenuStage_TAG, J2C_concat(J2C_concat("BackNo.dac: id inválido '", e->key), "', linha ignorada"));
                    continue;
                }
            }
        }
        File * img = NULL;
        if ((Str_len(e->extra) > 0)) {
            {
            File * f = File_new2(dir, e->extra);
            if ((!File_isFile(f))) {
                (f = MenuKit_findImage(dir, MenuKit_baseName(e->extra)));
            }
            if (((f != NULL) && File_isFile(f))) {
                (img = f);
            }
            }
        } else if ((j2c_auto < J2CList_size(pool))) {
            {
            (img = ((File *)(J2CList_get(pool, j2c_auto))));
            }
        }
        if ((Str_len(e->extra) == 0)) {
            (j2c_auto++);
        }
        J2CList_add(self->stages, (void *)(Stage_new(id, e->label, img)));
        }
    }
    int32_t start = 0;
    for (int32_t i = 0; (i < J2CList_size(self->stages)); (i++)) {
        {
        if ((((Stage *)(J2CList_get(self->stages, i)))->id == TCBManajer_iBackNo)) {
            {
            (start = i);
            break;
            }
        }
        }
    }
    (self->index = start);
}

/* completo: 0 TODO */
void Carousel_show(Carousel *self) {
    Carousel_loadStages(self);
    if ((J2CList_size(self->stages) == 0)) {
        {
        Log_w(MenuStage_TAG, "Config/BackNo.dac sem cenários: nada para escolher");
        ImageLoader_close(self->loader);
        MenuStage_complete((-1));
        return;
        }
    }
    (self->overlay = Overlay_create(self->ctx, Carousel_anon1_new(self)));
    if ((self->overlay == NULL)) {
        {
        ImageLoader_close(self->loader);
        MenuStage_complete((-1));
        return;
        }
    }
    Carousel_build(self, self->overlay->root);
    Overlay_show(self->overlay);
    MenuKit_playSound(self->ctx, "select_stage.ogg");
    Carousel_showStage(self, false);
}

/* parcial: 3 TODO */
void Carousel_build(Carousel *self, FrameLayout * root) {
    (self->backdrop = Backdrop_new(self->ctx, root));
    MenuKit_addFx__0(self->ctx, root);
    View * scrim = View_new();
    View_setBackground(scrim, GradientDrawable_new());
    ViewGroup_addView(root, scrim, LayoutParams_newG(-1, MenuKit_dp(self->ctx, 240), Gravity_BOTTOM));
    FrameLayout * ui = FrameLayout_new();
    int32_t side = MenuKit_dp(self->ctx, 28);
    int32_t vert = MenuKit_dp(self->ctx, 16);
    View_setPadding(ui, side, vert, side, vert);
    ViewGroup_addView(root, ui, LayoutParams_newA(-1, -1));
    LinearLayout * headBox = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(headBox, 1);
    const char * * stepNames = PreBattle_steps;
    ViewGroup_addView(headBox, MenuKit_banner__1(self->ctx, ((stepNames != NULL) ? J2C_concat(J2C_concat(J2C_concat(MenuKit_tr("Step ", "Etapa "), Str_valueOfI((int32_t)((PreBattle_stepIndex + 1)))), "/"), Str_valueOfI((int32_t)(J2C_ALEN(stepNames)))) : MenuKit_tr("Versus", "Versus")), MenuKit_tr("Stage", "Cenário")), NULL);
    View * bar = MenuKit_stepBar(self->ctx, stepNames, PreBattle_stepIndex);
    if ((bar != NULL)) {
        {
        LayoutParams * bl = LayoutParams_newA(-2, -2);
        (bl->mt = MenuKit_dp(self->ctx, 6));
        ViewGroup_addView(headBox, bar, bl);
        }
    }
    ViewGroup_addView(ui, headBox, LayoutParams_newG(-1, -2, (Gravity_TOP | Gravity_LEFT)));
    TextView * close = MenuKit_pill(self->ctx, MenuKit_tr("Character default", "Padrão do personagem"), Carousel_anon2_new(self));
    ViewGroup_addView(ui, close, LayoutParams_newG(-2, -2, (Gravity_BOTTOM | Gravity_LEFT)));
    View * prev = MenuKit_arrowButton(self->ctx, false, Carousel_anon3_new(self));
    View * next = MenuKit_arrowButton(self->ctx, true, Carousel_anon4_new(self));
    int32_t btn = MenuKit_dp(self->ctx, 64);
    ViewGroup_addView(ui, prev, LayoutParams_newG(btn, btn, (Gravity_LEFT | Gravity_CENTER_VERTICAL)));
    ViewGroup_addView(ui, next, LayoutParams_newG(btn, btn, (Gravity_RIGHT | Gravity_CENTER_VERTICAL)));
    if ((J2CList_size(self->stages) < 2)) {
        {
        View_setVisibility(prev, 8);
        View_setVisibility(next, 8);
        }
    }
    LinearLayout * info = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(info, 1);
    LinearLayout_setGravity(info, Gravity_CENTER_HORIZONTAL);
    ViewGroup_addView(ui, info, LayoutParams_newG(-2, -2, (Gravity_BOTTOM | Gravity_CENTER_HORIZONTAL)));
    (self->title = MenuKit_label(self->ctx, "", 30, 4294967295, true));
    TextView_setGravity(self->title, Gravity_CENTER);
    ViewGroup_addView(info, self->title, NULL);
    (self->counter = MenuKit_label(self->ctx, "", 14, 0xCCFFFFFF, false));
    ViewGroup_addView(info, self->counter, NULL);
    (self->noPreview = MenuKit_label(self->ctx, MenuKit_tr("No preview image", "Sem imagem de prévia"), 12, 0x99FFFFFF, false));
    ViewGroup_addView(info, self->noPreview, NULL);
    (self->dots = LinearLayout_new(self->ctx));
    LinearLayout_setOrientation(self->dots, 0);
    LinearLayout_setGravity(self->dots, Gravity_CENTER);
    if (((J2CList_size(self->stages) > 1) && (J2CList_size(self->stages) <= 12))) {
        {
        for (int32_t i = 0; (i < J2CList_size(self->stages)); (i++)) {
            {
            View * d = View_new();
            LayoutParams * lp = LayoutParams_newA(MenuKit_dp(self->ctx, 8), MenuKit_dp(self->ctx, 8));
            LayoutParams_setMargins(lp, MenuKit_dp(self->ctx, 3), MenuKit_dp(self->ctx, 6), MenuKit_dp(self->ctx, 3), MenuKit_dp(self->ctx, 6));
            ViewGroup_addView(self->dots, d, lp);
            }
        }
        }
    }
    ViewGroup_addView(info, self->dots, NULL);
    TextView * ok = MenuKit_primary(self->ctx, MenuKit_tr("Use this stage", "Usar este cenário"), Carousel_anon5_new(self));
    TextView_setMinWidth(ok, MenuKit_dp(self->ctx, 240));
    ViewGroup_addView(info, ok, NULL);
    TextView * hint = MenuKit_label(self->ctx, MenuKit_tr("Swipe or use the arrows to browse  •  A / OK to select  •  B / Back to cancel", "Deslize ou use as setas para navegar  •  A / OK seleciona  •  B / Voltar cancela"), 12, 0x99FFFFFF, false);
    View_setPadding(hint, 0, MenuKit_dp(self->ctx, 8), 0, 0);
    ViewGroup_addView(info, hint, NULL);
    GestureDetector * swipe = J2C_TODO("new de classe externa", "GestureDetector");
    View_setOnTouchListener(root, (OnViewTouchCb)j2c_tramp_OnViewTouchCb_onTouch_2, (void *)(Carousel_anon7_new(self, swipe)));
}

/* completo: 0 TODO */
void Carousel_go(Carousel *self, int32_t delta) {
    int32_t n = J2CList_size(self->stages);
    if ((self->done || (n < 2))) {
        return;
    }
    (self->index = ((((self->index + delta) % n) + n) % n));
    MenuKit_sfx(self->ctx, "menu_move.ogg");
    Carousel_showStage(self, true);
}

/* completo: 0 TODO */
void Carousel_choose(Carousel *self) {
    MenuKit_sfx(self->ctx, "menu_ok.ogg");
    Carousel_finish(self, ((Stage *)(J2CList_get(self->stages, self->index)))->id);
}

/* completo: 0 TODO */
void Carousel_cancel(Carousel *self) {
    Carousel_finish(self, (-1));
}

/* completo: 0 TODO */
void Carousel_finish(Carousel *self, int32_t result) {
    if (self->done) {
        return;
    }
    (self->done = true);
    Backdrop_stop(self->backdrop);
    Overlay_dismiss(self->overlay);
    ImageLoader_close(self->loader);
    MenuStage_complete(result);
}

/* completo: 0 TODO */
File * Carousel_imageOf(Carousel *self, int32_t i) {
    Stage * s = ((Stage *)(J2CList_get(self->stages, i)));
    return ((s->image != NULL) ? s->image : self->defaultFile);
}

/* completo: 0 TODO */
void Carousel_showStage(Carousel *self, bool animate) {
    Stage * s = ((Stage *)(J2CList_get(self->stages, self->index)));
    TextView_setText(self->title, s->name);
    TextView_setText(self->counter, J2C_concat(J2C_concat(Str_valueOfI((int32_t)((self->index + 1))), " / "), Str_valueOfI((int32_t)(J2CList_size(self->stages)))));
    View_setVisibility(self->noPreview, ((s->image == NULL) ? 0 : 8));
    for (int32_t i = 0; (i < ViewGroup_getChildCount(self->dots)); (i++)) {
        {
        View_setBackground(ViewGroup_getChildAt(self->dots, i), MenuKit_shape(((i == self->index) ? MenuKit_ACCENT : 0x66FFFFFF), MenuKit_dp(self->ctx, 4)));
        }
    }
    int32_t mine = (++self->token);
    File * img = Carousel_imageOf(self, self->index);
    if ((img == NULL)) {
        {
        Backdrop_show(self->backdrop, Carousel_fallbackDrawable(self), animate);
        }
    } else {
        {
        ImageLoader_load(self->loader, img, Carousel_anon8_new(self, animate, mine));
        }
    }
    int32_t n = J2CList_size(self->stages);
    if ((n > 1)) {
        {
        ImageLoader_prefetch(self->loader, Carousel_imageOf(self, ((self->index + 1) % n)));
        ImageLoader_prefetch(self->loader, Carousel_imageOf(self, (((self->index - 1) + n) % n)));
        }
    }
}

/* parcial: 6 TODO */
Drawable * Carousel_fallbackDrawable(Carousel *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    int32_t id = J2C_TODO("metodo de objeto sem tipo", "getIdentifier");
    if ((id != 0)) {
        return J2C_TODO("metodo de objeto sem tipo", "getDrawable");
    }
    return GradientDrawable_new();
}

