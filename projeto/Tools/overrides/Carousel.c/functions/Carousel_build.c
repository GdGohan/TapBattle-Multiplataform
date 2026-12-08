void Carousel_build(Carousel *self, FrameLayout * root) {
    (self->backdrop = Backdrop_new(self->ctx, root));
    MenuKit_addFx__0(self->ctx, root);
    View * scrim = View_new();
    View_setBackground(scrim, GradientDrawable_vertical(0x00000000, 0xE6000000));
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
    TextView * close = MenuKit_pill(self->ctx, MenuKit_tr("Default", "Padrão"), Carousel_anon2_new(self));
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
