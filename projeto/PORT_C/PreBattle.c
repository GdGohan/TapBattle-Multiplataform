/* j2c v4: PreBattle */
#include "j2c_all.h"

int32_t PreBattle_stage;
bool PreBattle_backPaletteDone;
const char * PreBattle_bgm;
const char * * PreBattle_steps;
int32_t PreBattle_stepIndex;
int32_t PreBattle_K_STAGE;
int32_t PreBattle_K_PALETTE;
int32_t PreBattle_K_MUSIC;
void PreBattle___init(PreBattle *self) {
    if (!self) return;
}

PreBattle *PreBattle_new(void) {
    PreBattle *self = (PreBattle *)J2C_OBJECT_CALLOC(1, sizeof(PreBattle));
    if (!self) return NULL;
    self->__cls = PreBattle_CLSID;
    PreBattle___init(self);
    return self;
}

/* completo: 0 TODO */
bool PreBattle_wantsStageMenu(void) {
    int32_t m = TCBManajer_iPlayMode;
    return (((m == 2) || (m == 8)) || (m == 9));
}

/* completo: 0 TODO */
bool PreBattle_wantsMusicMenu(void) {
    if (PreBattle_wantsStageMenu()) {
        return true;
    }
    if (((TCBManajer_iPlayMode != 0) || Utility_useStory())) {
        return false;
    }
    J2CList * lines = Utility_cachedLines("Config/PreBattle.dac");
    if ((lines == NULL)) {
        return false;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(lines); j2c_iNone++) {
        const char * l = (const char *)J2CList_get(lines, j2c_iNone);
        {
        if (Str_eqIC(Str_trim(l), "ArcadeMusic=true")) {
            return true;
        }
        }
    }
    return false;
}

/* completo: 0 TODO */
void PreBattle_reset(void) {
    (PreBattle_stage = (-1));
    (PreBattle_backPaletteDone = false);
}

/* completo: 0 TODO */
const char * PreBattle_takeBgm(void) {
    const char * b = PreBattle_bgm;
    (PreBattle_bgm = NULL);
    return b;
}

/* completo: 0 TODO */
bool PreBattle_fileHasPrefix(File * f, const char * prefix) {
    J2CList * lines = Utility_cachedLines(J2C_concat("Config/", File_getName(f)));
    if ((lines == NULL)) {
        return false;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(lines); j2c_iNone++) {
        const char * l = (const char *)J2CList_get(lines, j2c_iNone);
        if (Str_startsWith(Str_trim(l), prefix)) {
            return true;
        }
    }
    return false;
}

/* parcial: 4 TODO */
void PreBattle_run(GlobalWork * gw) {
    ComboEngine_reload();
    PreBattle_reset();
    (PreBattle_bgm = NULL);
    (PreBattle_steps = NULL);
    /* J2C_REVIEW: try/catch aproximado */
    Context * ctx = gw->context;
    bool doStage = (PreBattle_wantsStageMenu() && (!(J2CList_size(MenuKit_readEntries(AndroidData_getFile(ctx, "Config/BackNo.dac"), "$BACK_")) == 0)));
    bool doPalette = ((doStage && Utility_loadPalette__0()) && PreBattle_fileHasPrefix(File_new("AltPalette.dac"), "BACK"));
    bool doMusic = (PreBattle_wantsMusicMenu() && (!(J2CList_size(MenuKit_readEntries(AndroidData_getFile(ctx, "Config/AudioSND.dac"), "$SND_")) == 0)));
    J2CList * names = J2CList_new();
    J2CList * kinds = J2CList_new();
    if (doStage) {
        {
        J2CList_add(names, (void *)(MenuKit_tr("Stage", "Cenário")));
        J2CList_add(kinds, J2C_box(PreBattle_K_STAGE));
        }
    }
    if (doPalette) {
        {
        J2CList_add(names, (void *)(MenuKit_tr("Palette", "Paleta")));
        J2CList_add(kinds, J2C_box(PreBattle_K_PALETTE));
        }
    }
    if (doMusic) {
        {
        J2CList_add(names, (void *)(MenuKit_tr("Music", "Música")));
        J2CList_add(kinds, J2C_box(PreBattle_K_MUSIC));
        }
    }
    if ((J2CList_size(kinds) == 0)) {
        return;
    }
    (PreBattle_steps = (const char * *)J2CList_toArray(names));
    for (int32_t i = 0; (i < J2CList_size(kinds)); (i++)) {
        {
        (PreBattle_stepIndex = i);
        int32_t kind = J2C_unboxi(J2CList_get(kinds, i));
        if ((kind == PreBattle_K_STAGE)) {
            {
            MenuStage_MBackno(ctx);
            MenuStage_await();
            (PreBattle_stage = MenuStage_iBackNoS);
            }
        } else if ((kind == PreBattle_K_PALETTE)) {
            {
            if ((PreBattle_stage != (-1))) {
                {
                Palette_load(ctx, "Back", J2C_ARRLIT(int32_t, 2, 1, 2), PreBattle_stage);
                Palette_await();
                (PreBattle_backPaletteDone = true);
                }
            }
            }
        } else {
            {
            PreBattle_pickMusic(ctx);
            }
        }
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    J2C_TODO("finally só no fluxo normal");
    (PreBattle_steps = NULL);
}

/* completo: 0 TODO */
void PreBattle_pickMusic(Context * ctx) {
    SoundEffect * se = SoundEffect_getInstance();
    bool resume = SoundEffect_pauseCurrentBgm(se);
    float vol = ((float)((((double)((((float)((TCBManajer_ConfigData[2] & 255))) / 100.0f))) * 0.7)));
    Gate * gate = Gate_new();
    Gate_begin(gate);
    MenuKit_runOnUi(PreBattle_anon1_new(ctx, gate, vol));
    Gate_await(gate);
    if (((PreBattle_bgm == NULL) && resume)) {
        SoundEffect_resumeCurrentBgm(se);
    }
}

void PreBattle__clinit(void) {
    PreBattle_stage = (-1);
    PreBattle_K_STAGE = 0;
    PreBattle_K_PALETTE = 1;
    PreBattle_K_MUSIC = 2;
}

