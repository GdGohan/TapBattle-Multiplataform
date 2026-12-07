/* j2c v4: OnlineStoreActivity_anon9 */
#include "j2c_all.h"

void OnlineStoreActivity_anon9___init(OnlineStoreActivity_anon9 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon9 *OnlineStoreActivity_anon9_new(OnlineStoreActivity *j2c_outer, OnlineChar * j2c_cap_ch) {
    OnlineStoreActivity_anon9 *self = (OnlineStoreActivity_anon9 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon9));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon9_CLSID;
    self->j2c_outer = j2c_outer;
    self->ch = j2c_cap_ch;
    OnlineStoreActivity_anon9___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStoreActivity_anon9_run(OnlineStoreActivity_anon9 *self) {
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t target = (self->ch->replace ? self->ch->id : OnlineStoreActivity_proximoIdLivre(self->j2c_outer));
            if (self->ch->replace) {
                {
                OnlineStoreActivity_baixarUm(self->j2c_outer, self->ch->pac1, OnlineStoreIds_ultimoSegmento(self->ch->pac1));
                OnlineStoreActivity_baixarUm(self->j2c_outer, self->ch->pac2, OnlineStoreIds_ultimoSegmento(self->ch->pac2));
                OnlineStoreActivity_baixarUm(self->j2c_outer, self->ch->pac3, OnlineStoreIds_ultimoSegmento(self->ch->pac3));
                }
            } else {
                {
                OnlineStoreActivity_baixarUm(self->j2c_outer, self->ch->pac1, OnlineStoreIds_nomeLocal(self->ch->pac1, 1, target));
                OnlineStoreActivity_baixarUm(self->j2c_outer, self->ch->pac2, OnlineStoreIds_nomeLocal(self->ch->pac2, 2, target));
                OnlineStoreActivity_baixarUm(self->j2c_outer, self->ch->pac3, OnlineStoreIds_nomeLocal(self->ch->pac3, 3, target));
                }
            }
            OnlineStoreActivity_gerarPacDePreview(self->j2c_outer, self->ch, target);
            Utility_saveOnlineChar(target, J2C_concat(J2C_concat(self->ch->name, "|"), self->ch->description), self->ch->price);
            touhouflowerstap_ensureTotalChars((target + 1));
            Utility_showToast__1(J2C_concat(J2C_concat("Done. Char ", Utility_InttoString(2, target)), (self->ch->replace ? " (replaced)." : " (new).")));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                (OnlineStoreActivity_baixando = false);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            (OnlineStoreActivity_baixando = false);
        }
    }
}

