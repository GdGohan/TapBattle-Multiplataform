/* j2c v4: TrackAdapter */
#include "j2c_all.h"

void TrackAdapter___init(TrackAdapter *self) {
    if (!self) return;
}

TrackAdapter *TrackAdapter_new(Screen *j2c_outer) {
    TrackAdapter *self = (TrackAdapter *)J2C_OBJECT_CALLOC(1, sizeof(TrackAdapter));
    if (!self) return NULL;
    self->__cls = TrackAdapter_CLSID;
    self->j2c_outer = j2c_outer;
    TrackAdapter___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t TrackAdapter_getCount(TrackAdapter *self) {
    return J2CList_size(self->j2c_outer->tracks);
}

/* completo: 0 TODO */
void * TrackAdapter_getItem(TrackAdapter *self, int32_t i) {
    return ((Track *)(J2CList_get(self->j2c_outer->tracks, i)));
}

/* completo: 0 TODO */
int64_t TrackAdapter_getItemId(TrackAdapter *self, int32_t i) {
    return i;
}

/* parcial: 1 TODO */
View * TrackAdapter_getView(TrackAdapter *self, int32_t position, View * convert, ViewGroup * parent) {
    Row * row;
    if ((convert == NULL)) {
        {
        (row = Row_new(self->j2c_outer->ctx));
        (convert = row->view);
        View_setTag(convert, row);
        }
    } else {
        {
        (row = ((Row *)(View_getTag(convert))));
        }
    }
    Track * t = ((Track *)(J2CList_get(self->j2c_outer->tracks, position)));
    bool isArmed = (position == self->j2c_outer->armed);
    TextView_setText(row->title, t->name);
    TextView_setTextColor(row->title, ((!t->available) ? 0x66FFFFFF : (isArmed ? MenuKit_GOLD : 4294967295)));
    const char * sub = NULL;
    if ((!t->available)) {
        (sub = MenuKit_tr("File not found", "Arquivo não encontrado"));
    } else if (isArmed) {
        (sub = (self->j2c_outer->previewing ? MenuKit_tr("♪ Previewing • tap again to select", "♪ Ouvindo • toque de novo para escolher") : MenuKit_tr("Tap again to select", "Toque de novo para escolher")));
    } else if (Str_eq(t->file, self->j2c_outer->current)) {
        (sub = MenuKit_tr("Currently playing", "Tocando agora"));
    }
    TextView_setText(row->sub, ((sub == NULL) ? "" : sub));
    View_setVisibility(row->sub, ((sub == NULL) ? 8 : 0));
    if (isArmed) {
        View_setBackground(row->view, MenuKit_skinned(self->j2c_outer->ctx, "plate_cyan", MenuKit_slant(self->j2c_outer->ctx, 0xFF6BE03A, 0xFF16851A, 0xFFB6FF8A, 1.5f, 8.0f)));
    } else if ((position == self->j2c_outer->cursor)) {
        View_setBackground(row->view, MenuKit_skinned(self->j2c_outer->ctx, "plate_outline", MenuKit_slant(self->j2c_outer->ctx, 0xAA2D8FD0, 0xAA0B3A66, MenuKit_BLUE, 1.5f, 8.0f)));
    } else {
        View_setBackground(row->view, NULL);
    }
    if (isArmed) {
        TextView_setTextColor(row->title, MenuKit_GOLD);
    }
    TextView_setTextColor(row->sub, 0xFFFFFFFF);
    View_setVisibility(ui_custom_host(row->eq), (isArmed && self->j2c_outer->previewing) ? 0 : 8);
    return convert;
}

