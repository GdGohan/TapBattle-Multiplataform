/* ScrollView_new(true) = HorizontalScrollView */
void Picker_build(Picker *self, FrameLayout * root) {
    View_setBackgroundColor(root, 0);
    LinearLayout * strip = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(strip, 1);
    View_setBackground(strip, MenuKit_panelBackground(self->ctx));
    View_setPadding(strip, MenuKit_dp(self->ctx, 30), MenuKit_dp(self->ctx, 12), MenuKit_dp(self->ctx, 30), MenuKit_dp(self->ctx, 12));
    LayoutParams * sp = LayoutParams_newG(-1, -2, Gravity_BOTTOM);
    (sp->ml = MenuKit_dp(self->ctx, 10));
    (sp->mr = MenuKit_dp(self->ctx, 10));
    (sp->mb = MenuKit_dp(self->ctx, 8));
    ViewGroup_addView(root, strip, sp);
    LinearLayout * head = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(head, 0);
    LinearLayout_setGravity(head, Gravity_CENTER_VERTICAL);
    const char * * stepNames = PreBattle_steps;
    TextView * t = MenuKit_label(self->ctx, Str_toUpper(self->title), 18, MenuKit_GOLD, true);
    LayoutParams * tp = LayoutParams_newW(0, -2, 1.0f);
    ViewGroup_addView(head, t, tp);
    TextView * hint = MenuKit_label(self->ctx, MenuKit_tr("Tap to select, then Confirm", "Toque para selecionar e depois Confirmar"), 12, 0xFFCFEFFF, false);
    ViewGroup_addView(head, hint, NULL);
    ViewGroup_addView(strip, head, LayoutParams_newA(-1, -2));
    (self->scroller = (void *)ScrollView_new(true));
    LinearLayout * row = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(row, 0);
    LinearLayout_setGravity(row, Gravity_CENTER_VERTICAL);
    for (int32_t i = 0; (i < J2CList_size(self->labels)); (i++)) {
        {
        int32_t index = i;
        TextView * chip = MenuKit_label(self->ctx, ((const char *)(J2CList_get(self->labels, i))), 15, 4294967295, true);
        TextView_setGravity(chip, Gravity_CENTER);
        TextView_setMinWidth(chip, MenuKit_dp(self->ctx, 120));
        TextView_setMinHeight(chip, MenuKit_dp(self->ctx, 50));
        View_setPadding(chip, MenuKit_dp(self->ctx, 26), MenuKit_dp(self->ctx, 6), MenuKit_dp(self->ctx, 28), MenuKit_dp(self->ctx, 8));
        View_setClickable(chip, true);
        View_setOnClickListener(chip, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(Picker_anon2_new(self, index)));
        J2CList_add(self->chips, (void *)(chip));
        LayoutParams * lp = LayoutParams_newA(-2, -2);
        (lp->mr = MenuKit_dp(self->ctx, 6));
        ViewGroup_addView(row, chip, lp);
        }
    }
    ViewGroup_addView(self->scroller, row, LayoutParams_newA(-2, -2));
    LayoutParams * scp = LayoutParams_newA(-1, -2);
    (scp->mt = MenuKit_dp(self->ctx, 8));
    ViewGroup_addView(strip, self->scroller, scp);
    LinearLayout * buttons = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(buttons, 0);
    LinearLayout_setGravity(buttons, (Gravity_CENTER_VERTICAL | Gravity_RIGHT));
    TextView * close = MenuKit_pill(self->ctx, MenuKit_tr("Close", "Fechar"), Picker_anon3_new(self));
    (self->confirm = MenuKit_primary(self->ctx, MenuKit_tr("Confirm", "Confirmar"), Picker_anon4_new(self)));
    LayoutParams * bp = LayoutParams_newA(-2, -2);
    (bp->ml = MenuKit_dp(self->ctx, 8));
    ViewGroup_addView(buttons, close, NULL);
    ViewGroup_addView(buttons, self->confirm, bp);
    LayoutParams * bl = LayoutParams_newA(-1, -2);
    (bl->mt = MenuKit_dp(self->ctx, 8));
    ViewGroup_addView(strip, buttons, bl);
    Picker_refresh(self);
}
