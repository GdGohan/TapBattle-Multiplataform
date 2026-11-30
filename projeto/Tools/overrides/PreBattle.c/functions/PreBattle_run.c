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
