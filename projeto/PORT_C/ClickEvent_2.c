/* j2c v4: ClickEvent_2 */
#include "j2c_all.h"

void ClickEvent_2___init(ClickEvent_2 *self) {
    if (!self) return;
}

ClickEvent_2 *ClickEvent_2_new(CharStore *j2c_outer) {
    ClickEvent_2 *self = (ClickEvent_2 *)J2C_OBJECT_CALLOC(1, sizeof(ClickEvent_2));
    if (!self) return NULL;
    self->__cls = ClickEvent_2_CLSID;
    self->j2c_outer = j2c_outer;
    ClickEvent_2___init(self);
    return self;
}

/* completo: 0 TODO */
void ClickEvent_2_onItemClick(ClickEvent_2 *self, AdapterView * ad, View * v, int32_t pos, int64_t id) {
    (self->j2c_outer->selectItemIndex = pos);
    CatalogEntry * ce = self->j2c_outer->ALL_CATALOG[pos];
    AlertDialogBuilder * d = AlertDialogBuilder_new(NULL);
    AlertDialogBuilder_setTitle(d, ce->name);
    const char * txt = (ce->unlocked ? "Unlocked\n" : "Blocked\n");
    (txt = J2C_concat(txt, J2C_concat(J2C_concat(J2C_concat(J2C_concat("\n", ce->description), "\n"), Str_valueOfD((double)(ce->price))), " Ƶ")));
    AlertDialogBuilder_setMessage(d, txt);
    if (((!ce->unlocked) && (TCBManajer_Zeni >= ce->price))) {
        {
        AlertDialogBuilder_setPositiveButton(d, J2C_concat(J2C_concat("Unlock (", Str_valueOfD((double)(ce->price))), " Ƶ)"), (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(ClickEvent_2_anon1_new(self, ce)));
        }
    }
    AlertDialogBuilder_setNegativeButton(d, "Close", NULL, NULL);
    AlertDialogBuilder_show(d);
}

