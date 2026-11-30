void XMLBattleAnimationEngine_execute(Context * ctx, AnimEvent * e, int32_t player, int32_t cpu) {
    /* J2C_REVIEW: try/catch aproximado */
    if (Str_eq(e->type, "frame")) {
        {
        if (((e->sprIndex >= 0) || (e->sprAno >= 0))) {
            {
            Bitmap * bmp = XMLBattleAnimationEngine_loadSprite(e, (3 + XMLBattleAnimationEngine_currentAttackerSlot));
            if ((bmp != NULL)) {
                XMLBattleAnimationEngine_showImage__1(ctx, XMLBattleAnimationEngine_playerLayer, bmp, e);
            }
            }
        } else {
            {
            XMLBattleAnimationEngine_showImage__0(ctx, XMLBattleAnimationEngine_playerLayer, J2C_concat(J2C_concat(J2C_concat("char", Utility_InttoString(2, player)), "/"), e->image), e);
            }
        }
        }
    } else if (Str_eq(e->type, "cpuimage")) {
        {
        if ((XMLBattleAnimationEngine_SPRITE_DEBUG && J2CList_add(XMLBattleAnimationEngine_reportedSprites, (void *)(J2C_concat("run:", Str_valueOfI((int32_t)(e->layer))))))) {
            Utility_showToast__0(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("XML cpuimage rodando (layer ", Str_valueOfI((int32_t)(e->layer))), ", cpu="), Str_valueOfI((int32_t)(cpu))), ", spr="), Str_valueOfI((int32_t)(e->sprIndex))), ")"), true);
        }
        /* J2C_REVIEW: try/catch aproximado */
        if (((e->sprIndex >= 0) || (e->sprAno >= 0))) {
            {
            Bitmap * bmp = XMLBattleAnimationEngine_loadSprite(e, (3 + (1 - XMLBattleAnimationEngine_currentAttackerSlot)));
            if ((bmp != NULL)) {
                XMLBattleAnimationEngine_showImage__1(ctx, XMLBattleAnimationEngine_cpuLayer, bmp, e);
            }
            }
        } else {
            {
            XMLBattleAnimationEngine_showImage__0(ctx, XMLBattleAnimationEngine_cpuLayer, J2C_concat(J2C_concat(J2C_concat("char", Utility_InttoString(2, cpu)), "/"), e->image), e);
            }
        }
        J2C_TODO("try/catch não traduzido", "Throwable");
        if ((e->damage > 0)) {
            XMLBattleAnimationEngine_applyDamage(e->damage);
        }
        }
    } else if (Str_eq(e->type, "video")) {
        {
        XMLBattleAnimationEngine_showVideo(ctx, e);
        }
    }
    if ((e->seId >= 0)) {
        {
        int32_t i = e->seId;
        Thread_new(J2C_TODO("classe anonima", "Runnable"), NULL);
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
