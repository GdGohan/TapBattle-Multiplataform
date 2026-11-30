/* j2c v4: Row */
#include "j2c_all.h"

void Row___init(Row *self, Context * c) {
    if (!self) return;
    (self->view = LinearLayout_new(c));
    LinearLayout_setOrientation(self->view, 0);
    View_setPadding(self->view, MenuKit_dp(c, 18), MenuKit_dp(c, 9), MenuKit_dp(c, 18), MenuKit_dp(c, 9));
    J2C_TODO("API externa sem esse metodo", "LinearLayout.setMinimumHeight");
    LinearLayout_setGravity(self->view, Gravity_CENTER_VERTICAL);
    LinearLayout * texts = LinearLayout_new(c);
    LinearLayout_setOrientation(texts, 1);
    (self->title = MenuKit_label(c, "", 16, 4294967295, true));
    TextView_setShadowLayer(self->title, 0, 0, 0, 0);
    (self->sub = MenuKit_label(c, "", 12, 0xFFFFD699, false));
    TextView_setShadowLayer(self->sub, 0, 0, 0, 0);
    ViewGroup_addView(texts, self->title, NULL);
    ViewGroup_addView(texts, self->sub, NULL);
    ViewGroup_addView(self->view, texts, J2C_TODO("new de classe externa", "LayoutParams"));
    (self->eq = EqView_new(c));
    J2C_TODO("metodo inexistente", "EqView.setVisibility");
    ViewGroup_addView(self->view, self->eq, J2C_TODO("new de classe externa", "LayoutParams"));
}

Row *Row_new(Context * c) {
    Row *self = (Row *)J2C_OBJECT_CALLOC(1, sizeof(Row));
    if (!self) return NULL;
    self->__cls = Row_CLSID;
    Row___init(self, c);
    return self;
}

