/* j2c v4: ItemdataAdapter */
#include "j2c_all.h"

void ItemdataAdapter___init(ItemdataAdapter *self, Context * ctx, CatalogEntry * * entries) {
    if (!self) return;
    (self->inflater = ((LayoutInflater *)(Context_getSystemService(ctx, J2C_TODO("campo externo estatico", "Context.LAYOUT_INFLATER_SERVICE")))));
    (self->data = entries);
}

ItemdataAdapter *ItemdataAdapter_new(CharStore *j2c_outer, Context * ctx, CatalogEntry * * entries) {
    ItemdataAdapter *self = (ItemdataAdapter *)J2C_OBJECT_CALLOC(1, sizeof(ItemdataAdapter));
    if (!self) return NULL;
    self->__cls = ItemdataAdapter_CLSID;
    self->j2c_outer = j2c_outer;
    ItemdataAdapter___init(self, ctx, entries);
    return self;
}

/* completo: 0 TODO */
int32_t ItemdataAdapter_getCount(ItemdataAdapter *self) {
    return ((self->data != NULL) ? J2C_ALEN(self->data) : 0);
}

/* completo: 0 TODO */
void * ItemdataAdapter_getItem(ItemdataAdapter *self, int32_t i) {
    return self->data[i];
}

/* completo: 0 TODO */
int64_t ItemdataAdapter_getItemId(ItemdataAdapter *self, int32_t i) {
    return i;
}

/* parcial: 29 TODO */
View * ItemdataAdapter_getView(ItemdataAdapter *self, int32_t i, View * view, ViewGroup * vg) {
    ViewHolder * vh;
    CatalogEntry * ce = self->data[i];
    if ((view == NULL)) {
        {
        LinearLayout * root = LinearLayout_new(self->j2c_outer);
        LinearLayout_setOrientation(root, 0);
        View_setLayoutParams(root, J2C_TODO("new de classe externa", "LayoutParams"));
        View_setPadding(root, CharStore_dp(self->j2c_outer, 4), CharStore_dp(self->j2c_outer, 3), CharStore_dp(self->j2c_outer, 4), CharStore_dp(self->j2c_outer, 3));
        LinearLayout * row = LinearLayout_new(self->j2c_outer);
        LinearLayout_setOrientation(row, 0);
        View_setLayoutParams(row, J2C_TODO("new de classe externa", "LayoutParams"));
        View_setPadding(row, CharStore_dp(self->j2c_outer, 4), CharStore_dp(self->j2c_outer, 4), CharStore_dp(self->j2c_outer, 4), CharStore_dp(self->j2c_outer, 4));
        LinearLayout_setGravity(row, Gravity_CENTER_VERTICAL);
        const char * * parts = J2C_ARRLIT(const char *, 3, "left", "center", "right");
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(parts); j2c_iNone++) {
            const char * p = parts[j2c_iNone];
            {
            const char * fn = J2C_concat(J2C_concat("Store/window9_", p), ".png");
            CharStore_saveFile(self->j2c_outer, AndroidData_getFile(self->j2c_outer, fn), fn);
            }
        }
        Bitmap * bmpLeft = BitmapFactory_decodeFile(File_getAbsolutePath(AndroidData_getFile(self->j2c_outer, "Store/window9_left.png")), NULL);
        Bitmap * bmpCenter = BitmapFactory_decodeFile(File_getAbsolutePath(AndroidData_getFile(self->j2c_outer, "Store/window9_center.png")), NULL);
        Bitmap * bmpRight = BitmapFactory_decodeFile(File_getAbsolutePath(AndroidData_getFile(self->j2c_outer, "Store/window9_right.png")), NULL);
        View_setBackground(row, ThreePartDrawable_new(bmpLeft, bmpCenter, bmpRight));
        ImageView * icon = ImageView_new();
        View_setId(icon, 1);
        LayoutParams * ip = J2C_TODO("new de classe externa", "LayoutParams");
        (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = CharStore_dp(self->j2c_outer, 4));
        View_setLayoutParams(icon, ip);
        ViewGroup_addView(row, icon, NULL);
        TextView * name = TextView_new(self->j2c_outer);
        View_setId(name, 2);
        TextView_setTextColor(name, 4294967295);
        TextView_setTextSize(name, 14.0f);
        LayoutParams * np = J2C_TODO("new de classe externa", "LayoutParams");
        (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = CharStore_dp(self->j2c_outer, 4));
        View_setLayoutParams(name, np);
        ViewGroup_addView(row, name, NULL);
        TextView * status = TextView_new(self->j2c_outer);
        View_setId(status, 3);
        TextView_setTextColor(status, 4294967295);
        TextView_setTextSize(status, 14.0f);
        LayoutParams * sp = J2C_TODO("new de classe externa", "LayoutParams");
        (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = CharStore_dp(self->j2c_outer, 4));
        View_setLayoutParams(status, sp);
        ViewGroup_addView(row, status, NULL);
        ViewGroup_addView(root, row, NULL);
        (view = root);
        (vh = ViewHolder_new());
        (vh->icon = icon);
        (vh->name = name);
        (vh->status = status);
        View_setTag(view, vh);
        }
    } else {
        {
        (vh = ((ViewHolder *)(J2C_TODO("API externa sem esse metodo", "View.getTag"))));
        }
    }
    LinearLayout * row = ((LinearLayout *)(((LinearLayout *)(view))));
    Drawable * bg = J2C_TODO("API externa sem esse metodo", "LinearLayout.getBackground");
    if ((self->j2c_outer->tintedDrawable[0] == NULL)) {
        {
        (self->j2c_outer->tintedDrawable[0] = J2C_TODO("API externa sem esse metodo", "Drawable.mutate"));
        }
    }
    if ((self->j2c_outer->tintedDrawable[8] == NULL)) {
        {
        Bitmap * bmpLeft2 = BitmapFactory_decodeFile(File_getAbsolutePath(AndroidData_getFile(self->j2c_outer, "Store/window9_left.png")), NULL);
        Bitmap * bmpCenter2 = BitmapFactory_decodeFile(File_getAbsolutePath(AndroidData_getFile(self->j2c_outer, "Store/window9_center.png")), NULL);
        Bitmap * bmpRight2 = BitmapFactory_decodeFile(File_getAbsolutePath(AndroidData_getFile(self->j2c_outer, "Store/window9_right.png")), NULL);
        (self->j2c_outer->tintedDrawable[8] = ThreePartDrawable_new(bmpLeft2, bmpCenter2, bmpRight2));
        J2C_TODO("API externa sem esse metodo", "Drawable.setColorFilter");
        }
    }
    if ((!ce->unlocked)) {
        {
        int32_t color = CharStore_getPriceColor(self->j2c_outer, ce->price);
        int32_t slot = CharStore_getPriceColorSlot(self->j2c_outer, ce->price);
        if ((self->j2c_outer->tintedDrawable[slot] == NULL)) {
            (self->j2c_outer->tintedDrawable[slot] = CharStore_tintDrawable(self->j2c_outer, self->j2c_outer->tintedDrawable[0], color, row));
        }
        if ((color != (-1))) {
            {
            View_setBackground(row, self->j2c_outer->tintedDrawable[slot]);
            }
        } else {
            {
            View_setBackground(row, self->j2c_outer->tintedDrawable[0]);
            }
        }
        }
    } else {
        {
        View_setBackground(row, self->j2c_outer->tintedDrawable[8]);
        }
    }
    TextView_setText(vh->name, ce->name);
    TextView_setText(vh->status, (ce->unlocked ? "Unlocked" : J2C_concat(Str_valueOfD((double)(ce->price)), " Ƶ")));
    TextView_setTextColor(vh->status, (ce->unlocked ? 4278255360 : 4294967295));
    if ((ce->icon != NULL)) {
        ImageView_setImageBitmap(vh->icon, ce->icon);
    } else {
        J2C_TODO("API externa sem esse metodo", "ImageView.setImageDrawable");
    }
    return view;
}

