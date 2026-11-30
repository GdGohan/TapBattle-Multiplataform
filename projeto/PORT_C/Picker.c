/* j2c v4: Picker */
#include "j2c_all.h"

void Picker___init(Picker *self, Context * ctx, const char * title, J2CList * labels, Listener * listener) {
    if (!self) return;
    (self->ctx = ctx);
    (self->title = J2C_strkeep(title));
    (self->labels = labels);
    (self->listener = listener);
}

Picker *Picker_new(Context * ctx, const char * title, J2CList * labels, Listener * listener) {
    Picker *self = (Picker *)J2C_OBJECT_CALLOC(1, sizeof(Picker));
    if (!self) return NULL;
    self->__cls = Picker_CLSID;
    self->chips = J2CList_new();
    self->armed = (-1);
    Picker___init(self, ctx, title, labels, listener);
    return self;
}

/* parcial: 2 TODO */
bool Picker_show(Picker *self) {
    if ((J2CList_size(self->labels) == 0)) {
        return false;
    }
    (self->overlay = J2C_TODO("metodo de objeto sem tipo", "create"));
    if ((self->overlay == NULL)) {
        return false;
    }
    Picker_build(self, self->overlay->root);
    Overlay_show(self->overlay);
    return true;
}

/* parcial: 51 TODO */
void Picker_build(Picker *self, FrameLayout * root) {
    View_setBackgroundColor(root, 0);
    LinearLayout * strip = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(strip, 1);
    View_setBackground(strip, MenuKit_panelBackground(self->ctx));
    View_setPadding(strip, MenuKit_dp(self->ctx, 30), MenuKit_dp(self->ctx, 12), MenuKit_dp(self->ctx, 30), MenuKit_dp(self->ctx, 12));
    LayoutParams * sp = J2C_TODO("new de classe externa", "LayoutParams");
    (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = MenuKit_dp(self->ctx, 10));
    (J2C_TODO("campo de objeto externo", "LayoutParams.rightMargin") = MenuKit_dp(self->ctx, 10));
    (J2C_TODO("campo de objeto externo", "LayoutParams.bottomMargin") = MenuKit_dp(self->ctx, 8));
    ViewGroup_addView(root, strip, sp);
    LinearLayout * head = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(head, 0);
    LinearLayout_setGravity(head, Gravity_CENTER_VERTICAL);
    const char * * stepNames = PreBattle_steps;
    TextView * t = MenuKit_label(self->ctx, Str_toUpper(self->title), 18, MenuKit_GOLD, true);
    LayoutParams * tp = J2C_TODO("new de classe externa", "LayoutParams");
    ViewGroup_addView(head, t, tp);
    TextView * hint = MenuKit_label(self->ctx, MenuKit_tr("Tap to select, then Confirm", "Toque para selecionar e depois Confirmar"), 12, 0xFFCFEFFF, false);
    ViewGroup_addView(head, hint, NULL);
    ViewGroup_addView(strip, head, J2C_TODO("new de classe externa", "LayoutParams"));
    (self->scroller = View_new());
    J2C_TODO("metodo de objeto externo", "HorizontalScrollView.setHorizontalScrollBarEnabled");
    J2C_TODO("metodo de objeto externo", "HorizontalScrollView.setOverScrollMode");
    LinearLayout * row = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(row, 0);
    LinearLayout_setGravity(row, Gravity_CENTER_VERTICAL);
    for (int32_t i = 0; (i < J2CList_size(self->labels)); (i++)) {
        {
        int32_t index = i;
        TextView * chip = MenuKit_label(self->ctx, ((const char *)(J2CList_get(self->labels, i))), 15, 4294967295, true);
        TextView_setGravity(chip, Gravity_CENTER);
        TextView_setMinWidth(chip, MenuKit_dp(self->ctx, 120));
        J2C_TODO("API externa sem esse metodo", "TextView.setMinHeight");
        View_setPadding(chip, MenuKit_dp(self->ctx, 26), MenuKit_dp(self->ctx, 6), MenuKit_dp(self->ctx, 28), MenuKit_dp(self->ctx, 8));
        View_setClickable(chip, true);
        View_setOnClickListener(chip, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(Picker_anon2_new(self, index)));
        J2CList_add(self->chips, (void *)(chip));
        LayoutParams * lp = J2C_TODO("new de classe externa", "LayoutParams");
        (J2C_TODO("campo de objeto externo", "LayoutParams.rightMargin") = MenuKit_dp(self->ctx, 6));
        ViewGroup_addView(row, chip, lp);
        }
    }
    ViewGroup_addView(self->scroller, row, J2C_TODO("new de classe externa", "LayoutParams"));
    LayoutParams * scp = J2C_TODO("new de classe externa", "LayoutParams");
    (J2C_TODO("campo de objeto externo", "LayoutParams.topMargin") = MenuKit_dp(self->ctx, 8));
    ViewGroup_addView(strip, self->scroller, scp);
    LinearLayout * buttons = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(buttons, 0);
    LinearLayout_setGravity(buttons, (Gravity_CENTER_VERTICAL | Gravity_RIGHT));
    TextView * close = MenuKit_pill(self->ctx, MenuKit_tr("Close", "Fechar"), Picker_anon3_new(self));
    (self->confirm = MenuKit_primary(self->ctx, MenuKit_tr("Confirm", "Confirmar"), Picker_anon4_new(self)));
    LayoutParams * bp = J2C_TODO("new de classe externa", "LayoutParams");
    (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = MenuKit_dp(self->ctx, 8));
    ViewGroup_addView(buttons, close, NULL);
    ViewGroup_addView(buttons, self->confirm, bp);
    LayoutParams * bl = J2C_TODO("new de classe externa", "LayoutParams");
    (J2C_TODO("campo de objeto externo", "LayoutParams.topMargin") = MenuKit_dp(self->ctx, 8));
    ViewGroup_addView(strip, buttons, bl);
    Picker_refresh(self);
}

/* completo: 0 TODO */
void Picker_refresh(Picker *self) {
    for (int32_t i = 0; (i < J2CList_size(self->chips)); (i++)) {
        {
        TextView * c = ((TextView *)(J2CList_get(self->chips, i)));
        bool on = (i == self->armed);
        TextView_setTextColor(c, (on ? MenuKit_GOLD : 4294967295));
        View_setBackground(c, (on ? MenuKit_skinned(self->ctx, "plate_cyan", MenuKit_plate(self->ctx, 0xFF6BE03A, 0xFF16851A, 0xFFB6FF8A, 10.0f)) : MenuKit_skinned(self->ctx, "plate_outline", MenuKit_plate(self->ctx, 0xFF2D8FD0, 0xFF0B3A66, MenuKit_BLUE, 10.0f))));
        }
    }
    if ((self->confirm != NULL)) {
        View_setAlpha(self->confirm, ((self->armed >= 0) ? 1.0f : 0.45f));
    }
}

/* completo: 0 TODO */
void Picker_arm(Picker *self, int32_t index) {
    if (((self->done || (index < 0)) || (index >= J2CList_size(self->chips)))) {
        return;
    }
    (self->armed = index);
    MenuKit_sfx(self->ctx, "menu_move.ogg");
    Picker_refresh(self);
    TextView * chip = ((TextView *)(J2CList_get(self->chips, index)));
    MenuKit_pop(chip);
    View_post(self->scroller, (Task)j2c_tramp_Task_run_0, (void *)(Picker_anon5_new(self, chip)));
}

/* completo: 0 TODO */
void Picker_step(Picker *self, int32_t delta) {
    int32_t n = J2CList_size(self->labels);
    Picker_arm(self, ((self->armed < 0) ? ((delta > 0) ? 0 : (n - 1)) : ((((self->armed + delta) % n) + n) % n)));
}

/* completo: 0 TODO */
void Picker_pick(Picker *self, int32_t index) {
    if (((self->done || (index < 0)) || (index >= J2CList_size(self->labels)))) {
        return;
    }
    (self->done = true);
    MenuKit_sfx(self->ctx, "menu_ok.ogg");
    Overlay_dismiss(self->overlay);
    j2c_virt_onPick_1((void *)(self->listener), index);
}

/* completo: 0 TODO */
void Picker_cancel(Picker *self) {
    if (self->done) {
        return;
    }
    (self->done = true);
    Overlay_dismiss(self->overlay);
    j2c_virt_onCancel_0((void *)(self->listener));
}

