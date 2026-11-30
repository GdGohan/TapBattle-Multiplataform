/* j2c v4: OnlineStoreActivity_anon12 */
#include "j2c_all.h"

void OnlineStoreActivity_anon12___init(OnlineStoreActivity_anon12 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon12 *OnlineStoreActivity_anon12_new(OnlineStoreActivity *j2c_outer, const char * j2c_cap_nomeArquivo, Runnable * j2c_cap_onCancel, Runnable * j2c_cap_onConfirm) {
    OnlineStoreActivity_anon12 *self = (OnlineStoreActivity_anon12 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon12));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon12_CLSID;
    self->j2c_outer = j2c_outer;
    self->nomeArquivo = J2C_strkeep(j2c_cap_nomeArquivo);
    self->onCancel = j2c_cap_onCancel;
    self->onConfirm = j2c_cap_onConfirm;
    OnlineStoreActivity_anon12___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStoreActivity_anon12_run(OnlineStoreActivity_anon12 *self) {
    AlertDialogBuilder * builder = AlertDialogBuilder_new(NULL);
    AlertDialogBuilder_setTitle(builder, "Replace file?");
    AlertDialogBuilder_setMessage(builder, J2C_concat(J2C_concat("The file ", self->nomeArquivo), " It already exists. Do you want to replace it?"));
    AlertDialogBuilder_setCancelable(builder, false);
    AlertDialogBuilder_setPositiveButton(builder, "Yes", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(OnlineStoreActivity_anon12_anon1_new(self)));
    AlertDialogBuilder_setNegativeButton(builder, "No", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(OnlineStoreActivity_anon12_anon2_new(self)));
    AlertDialogBuilder_show(builder);
}

