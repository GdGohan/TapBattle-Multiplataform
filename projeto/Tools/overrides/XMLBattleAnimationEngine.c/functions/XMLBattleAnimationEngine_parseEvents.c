J2CList * XMLBattleAnimationEngine_parseEvents(Element * timeline) {
    J2CList * list = J2CList_new();
    NodeList * children = J2C_TODO("metodo de objeto externo", "Element.getChildNodes");
    for (int32_t i = 0; (i < J2C_TODO("metodo de objeto externo", "NodeList.getLength")); (i++)) {
        {
        if ((!J2C_isinst((const void *)(J2C_TODO("metodo de objeto externo", "NodeList.item")), (int32_t)(0)))) {
            continue;
        }
        Element * el = ((Element *)(J2C_TODO("metodo de objeto externo", "NodeList.item")));
        AnimEvent * e = AnimEvent_new();
        (e->type = J2C_TODO("metodo de objeto externo", "Element.getTagName"));
        (e->start = XMLBattleAnimationEngine_getInt(el, "start", 0));
        (e->duration = XMLBattleAnimationEngine_getInt(el, "duration", 0));
        (e->keep = true);
        (e->damage = XMLBattleAnimationEngine_getInt(el, "damage", 0));
        (e->seId = XMLBattleAnimationEngine_getInt(el, "se", (-1)));
        (e->layer = XMLBattleAnimationEngine_getInt(el, "layer", 0));
        (e->x = XMLBattleAnimationEngine_getFloat(el, "x", 0.5f));
        (e->y = XMLBattleAnimationEngine_getFloat(el, "y", 0.5f));
        (e->moveToX = XMLBattleAnimationEngine_getFloat(el, "moveToX", e->x));
        (e->moveToY = XMLBattleAnimationEngine_getFloat(el, "moveToY", e->y));
        (e->scale = XMLBattleAnimationEngine_getFloat(el, "scale", 1.0f));
        (e->alpha = XMLBattleAnimationEngine_getFloat(el, "alpha", 1.0f));
        (e->rotation = XMLBattleAnimationEngine_getFloat(el, "rotation", 0.0f));
        (e->interpolator = J2C_TODO("metodo de objeto externo", "Element.getAttribute"));
        if (((e->interpolator == NULL) || (Str_len(e->interpolator) == 0))) {
            (e->interpolator = "linear");
        }
        if ((Str_eq(e->type, "frame") || Str_eq(e->type, "cpuimage"))) {
            (e->image = J2C_TODO("metodo de objeto externo", "Element.getAttribute"));
        }
        if (Str_eq(e->type, "video")) {
            {
            (e->videoFile = J2C_TODO("metodo de objeto externo", "Element.getAttribute"));
            }
        }
        (e->cropX = XMLBattleAnimationEngine_getInt(el, "cropX", (-1)));
        (e->cropY = XMLBattleAnimationEngine_getInt(el, "cropY", (-1)));
        (e->cropWidth = XMLBattleAnimationEngine_getInt(el, "cropWidth", (-1)));
        (e->cropHeight = XMLBattleAnimationEngine_getInt(el, "cropHeight", (-1)));
        if (J2C_TODO("metodo de objeto externo", "Element.hasAttribute")) {
            {
            (e->sprIndex = ((int32_t)(strtol((const char *)(J2C_TODO("metodo de objeto externo", "Element.getAttribute")), NULL, (int)(10)))));
            }
        }
        if (J2C_TODO("metodo de objeto externo", "Element.hasAttribute")) {
            {
            (e->sprAno = ((int32_t)(strtol((const char *)(J2C_TODO("metodo de objeto externo", "Element.getAttribute")), NULL, (int)(10)))));
            }
        }
        if (J2C_TODO("metodo de objeto externo", "Element.hasAttribute")) {
            {
            (e->sprPat = ((int32_t)(strtol((const char *)(J2C_TODO("metodo de objeto externo", "Element.getAttribute")), NULL, (int)(10)))));
            }
        }
        if (J2C_TODO("metodo de objeto externo", "Element.hasAttribute")) {
            {
            (e->sprPac = J2C_TODO("metodo de objeto externo", "Element.getAttribute"));
            }
        }
        J2CList_add(list, (void *)(e));
        }
    }
    return list;
}
