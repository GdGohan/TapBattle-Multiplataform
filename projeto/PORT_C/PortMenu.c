/* j2c v4: PortMenu */
#include "j2c_all.h"

TextView * PortMenu_playing;
double PortMenu_DAILY_BONUS;
int32_t PortMenu_FIRST_CARD;
void PortMenu___init(PortMenu *self) {
    if (!self) return;
}

PortMenu *PortMenu_new(void) {
    PortMenu *self = (PortMenu *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu));
    if (!self) return NULL;
    self->__cls = PortMenu_CLSID;
    PortMenu___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_musicRoom(void) {
    Context * ctx = Utility_activ;
    (PortMenu_playing = NULL);
    J2CList * b = J2CList_new();
    J2CList_add(b, (void *)(PortMenu_backButton(ctx)));
    for (int32_t i = 0; (i < 100); (i++)) {
        {
        const char * name = J2C_concat("bgm_", Utility_InttoString(2, i));
        if ((!Utility_checkFile(ctx, J2C_concat(name, ".ogg")))) {
            continue;
        }
        J2CList_add(b, (void *)(PortMenu_song(ctx, name, J2CList_size(b))));
        }
    }
    PortMenu_showMenu(ctx, ExtraModes_tr("Sala de Música", "Music Room"), b);
}

/* completo: 0 TODO */
TextView * PortMenu_song(Context * ctx, const char * name, int32_t number) {
    TextView * * self = J2C_NEWARR(TextView *, 1);
    (self[0] = ExtraModes_button(ctx, J2C_concat(ExtraModes_tr("Música ", "Track "), Str_valueOfI((int32_t)(number))), PortMenu_anon1_new(ctx, name, self)));
    return self[0];
}

/* completo: 0 TODO */
void PortMenu_playSong(Context * ctx, const char * name, TextView * item) {
    if ((PortMenu_playing != NULL)) {
        TextView_setTextColor(PortMenu_playing, 4294967295);
    }
    if ((PortMenu_playing == item)) {
        {
        SoundEffect_stopBgm(SoundEffect_getInstance());
        (PortMenu_playing = NULL);
        return;
        }
    }
    float vol = ((((float)((TCBManajer_ConfigData[2] & 255))) / 100.0f) * 0.7f);
    SoundEffect_playBgm2(SoundEffect_getInstance(), ctx, name, vol, true);
    TextView_setTextColor(item, 0xFFFFD34D);
    (PortMenu_playing = item);
}

/* completo: 0 TODO */
void PortMenu_store(void) {
    Context * ctx = Utility_activ;
    Utility_loadZeni();
    J2CList * b = J2CList_new();
    J2CList_add(b, (void *)(PortMenu_backButton(ctx)));
    if ((!PortMenu_bonusTaken())) {
        {
        J2CList_add(b, (void *)(ExtraModes_button(ctx, J2C_concat(ExtraModes_tr("Bônus diário: +", "Daily bonus: +"), PortMenu_zeni(PortMenu_DAILY_BONUS)), PortMenu_anon2_new())));
        }
    }
    if (NetFile_netAvailable()) {
        {
        J2CList_add(b, (void *)(ExtraModes_button(ctx, ExtraModes_tr("Loja online", "Online store"), PortMenu_anon3_new())));
        }
    }
    J2CList * text = ExtraModes_readLines("Store/CharDescription.txt");
    J2CList * value = ExtraModes_readLines("Store/CharValues.txt");
    for (int32_t i = 0; (i < touhouflowerstap_totalchars); (i++)) {
        {
        if (ExtraModes_charExists(i)) {
            J2CList_add(b, (void *)(PortMenu_item(ctx, false, i, PortMenu_line(text, i), PortMenu_price(value, i))));
        }
        }
    }
    (text = ExtraModes_readLines("Store/CardDescription.txt"));
    (value = ExtraModes_readLines("Store/CardValues.txt"));
    for (int32_t i = 0; (i < J2CList_size(text)); (i++)) {
        {
        int32_t id = (PortMenu_FIRST_CARD + i);
        if (Utility_checkFile(ctx, J2C_concat(J2C_concat("card", Utility_InttoString(3, id)), ".pac"))) {
            J2CList_add(b, (void *)(PortMenu_item(ctx, true, id, PortMenu_line(text, i), PortMenu_price(value, i))));
        }
        }
    }
    PortMenu_showMenu(ctx, J2C_concat(J2C_concat(ExtraModes_tr("Loja", "Store"), "  -  "), PortMenu_zeni(TCBManajer_Zeni)), b);
}

/* completo: 0 TODO */
TextView * PortMenu_item(Context * ctx, bool card, int32_t id, const char * text, double cost) {
    int32_t bar = Str_indexOfC(text, '|');
    const char * title = ((bar >= 0) ? Str_sub2(text, 0, bar) : text);
    if ((Str_len(title) == 0)) {
        (title = J2C_concat((card ? ExtraModes_tr("Carta ", "Card ") : ExtraModes_tr("Personagem ", "Character ")), Str_valueOfI((int32_t)(id))));
    }
    const char * name = title;
    const char * desc = ((bar >= 0) ? Str_sub(text, (bar + 1)) : "");
    bool owned = PortMenu_owned(card, id);
    TextView * t = ExtraModes_button(ctx, J2C_concat(J2C_concat(name, "  -  "), (owned ? ExtraModes_tr("desbloqueado", "unlocked") : PortMenu_zeni(cost))), PortMenu_anon4_new(card, cost, ctx, desc, id, name, owned));
    if (owned) {
        View_setAlpha(t, 0.45f);
    }
    return t;
}

/* completo: 0 TODO */
void PortMenu_confirm(Context * ctx, bool card, int32_t id, const char * name, const char * desc, double cost) {
    J2CList * b = J2CList_new();
    if ((Str_len(desc) > 0)) {
        J2CList_add(b, (void *)(ExtraModes_label(ctx, desc, 15, 4294967295, false)));
    }
    if ((TCBManajer_Zeni >= cost)) {
        {
        J2CList_add(b, (void *)(ExtraModes_button(ctx, J2C_concat(ExtraModes_tr("Desbloquear por ", "Unlock for "), PortMenu_zeni(cost)), PortMenu_anon5_new(card, cost, id))));
        }
    } else {
        {
        J2CList_add(b, (void *)(ExtraModes_label(ctx, J2C_concat(ExtraModes_tr("Zeni insuficiente: custa ", "Not enough zeni: costs "), PortMenu_zeni(cost)), 15, 4294967295, false)));
        }
    }
    J2CList_add(b, (void *)(ExtraModes_button(ctx, ExtraModes_tr("Voltar", "Back"), PortMenu_anon6_new())));
    PortMenu_showMenu(ctx, name, b);
    (ExtraModes_backAction = PortMenu_anon7_new());
}

/* completo: 0 TODO */
bool PortMenu_owned(bool card, int32_t id) {
    TCBManajer * t = GlobalWork_getTCBM(Utility_GetGlobalWork());
    return (card ? TCBManajer_isCardUnlocked(t, id) : TCBManajer_isCharUnlocked(t, id));
}

/* completo: 0 TODO */
void PortMenu_buy(bool card, int32_t id, double cost) {
    if ((PortMenu_owned(card, id) || (TCBManajer_Zeni < cost))) {
        return;
    }
    PortMenu_addZeni((-cost));
    TCBManajer * t = GlobalWork_getTCBM(Utility_GetGlobalWork());
    if (card) {
        TCBManajer_UnlockCardFromZeni(t, id);
    } else {
        TCBManajer_UnlockCharFromZeni(t, id);
    }
}

/* completo: 0 TODO */
void PortMenu_addZeni(double v) {
    (TCBManajer_Zeni = (lround(((TCBManajer_Zeni + v) * 100.0)) / 100.0));
    Utility_saveZeni(TCBManajer_Zeni);
}

/* completo: 0 TODO */
const char * PortMenu_today(void) {
    return J2C_concat("", Str_valueOfI((int32_t)(((int32_t)((J2C_millis() / 8.64E7))))));
}

/* completo: 0 TODO */
bool PortMenu_bonusTaken(void) {
    J2CList * l = ExtraModes_readLines("Config/StoreBonus.sav");
    return ((J2CList_size(l) > 0) && Str_eq(Str_trim(((const char *)(J2CList_get(l, 0)))), PortMenu_today()));
}

/* completo: 0 TODO */
void PortMenu_takeBonus(void) {
    if (PortMenu_bonusTaken()) {
        return;
    }
    ExtraModes_writeText("Config/StoreBonus.sav", PortMenu_today());
    PortMenu_addZeni(PortMenu_DAILY_BONUS);
}

/* completo: 0 TODO */
const char * PortMenu_line(J2CList * l, int32_t i) {
    return ((i < J2CList_size(l)) ? Str_trim(((const char *)(J2CList_get(l, i)))) : "");
}

/* completo: 0 TODO */
double PortMenu_price(J2CList * l, int32_t i) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            double j2c_return_2 = ((double)(J2C_parseDouble((const char *)(PortMenu_line(l, i)))));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
const char * PortMenu_zeni(double v) {
    int32_t cents = ((int32_t)(lround((v * 100.0))));
    const char * s = J2C_concat("", Str_valueOfI((int32_t)((cents / 100))));
    if (((cents % 100) != 0)) {
        (s = J2C_concat(s, J2C_concat(J2C_concat(".", Str_valueOfI((int32_t)(((cents / 10) % 10)))), (((cents % 10) != 0) ? J2C_concat("", Str_valueOfI((int32_t)((cents % 10)))) : ""))));
    }
    return J2C_concat(s, " Zeni");
}

/* completo: 0 TODO */
TextView * PortMenu_backButton(Context * ctx) {
    return ExtraModes_button(ctx, ExtraModes_tr("Voltar", "Back"), PortMenu_anon8_new());
}

/* completo: 0 TODO */
void PortMenu_showMenu(Context * ctx, const char * title, J2CList * b) {
    ExtraModes_closeDialog();
    (ExtraModes_backAction = PortMenu_anon9_new());
    ExtraModes_setContent(ctx, ExtraModes_menuLayout(ctx, title, b));
}

/* completo: 0 TODO */
void PortMenu_leaveMenu(void) {
    (PortMenu_playing = NULL);
    (ExtraModes_backAction = NULL);
    ExtraModes_closeDialog();
    SoundEffect_stopBgm(SoundEffect_getInstance());
    (TCBManajer_iPlayBGMNo = (-1));
    AndroidGLView_SmapEnd(Utility_GetGlobalWork()->glview);
}

void PortMenu__clinit(void) {
    PortMenu_DAILY_BONUS = 0.2;
    PortMenu_FIRST_CARD = 46;
}

