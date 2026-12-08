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
