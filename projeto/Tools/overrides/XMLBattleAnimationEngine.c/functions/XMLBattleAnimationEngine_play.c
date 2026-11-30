void XMLBattleAnimationEngine_play(Context * context, const char * xmlPath, int32_t playerIndex, int32_t cpuIndex, bool debug) {
    (XMLBattleAnimationEngine_animationShow = true);
    J2CMap_clear(XMLBattleAnimationEngine_lastView);
    J2CList_clear(XMLBattleAnimationEngine_reportedSprites);
    (XMLBattleAnimationEngine_exclusiveFrames = false);
    (XMLBattleAnimationEngine_currentXmlPath = xmlPath);
    (XMLBattleAnimationEngine_currentPlayerIndex = playerIndex);
    (XMLBattleAnimationEngine_currentCpuIndex = cpuIndex);
    DisplayMetrics * dm = J2C_TODO("metodo de objeto sem tipo", "getDisplayMetrics");
    (XMLBattleAnimationEngine_screenWidth = J2C_TODO("campo de objeto externo", "DisplayMetrics.widthPixels"));
    (XMLBattleAnimationEngine_screenHeight = J2C_TODO("campo de objeto externo", "DisplayMetrics.heightPixels"));
    (XMLBattleAnimationEngine_dialog = Dialog_newTheme(context, J2C_TODO("campo de objeto sem tipo", "Theme_Black_NoTitleBar_Fullscreen")));
    J2C_TODO("API externa sem esse metodo", "Dialog.requestWindowFeature");
    J2C_TODO("metodo de objeto sem tipo", "setBackgroundDrawable");
    J2C_TODO("metodo de objeto sem tipo", "setSystemUiVisibility");
    (XMLBattleAnimationEngine_rootLayer = FrameLayout_new());
    View_setLayoutParams(XMLBattleAnimationEngine_rootLayer, J2C_TODO("new de classe externa", "LayoutParams"));
    (XMLBattleAnimationEngine_playerLayer = FrameLayout_new());
    (XMLBattleAnimationEngine_cpuLayer = FrameLayout_new());
    (XMLBattleAnimationEngine_videoLayer = FrameLayout_new());
    LayoutParams * full = J2C_TODO("new de classe externa", "LayoutParams");
    View_setLayoutParams(XMLBattleAnimationEngine_videoLayer, full);
    View_setLayoutParams(XMLBattleAnimationEngine_playerLayer, full);
    View_setLayoutParams(XMLBattleAnimationEngine_cpuLayer, full);
    ViewGroup_addView(XMLBattleAnimationEngine_rootLayer, XMLBattleAnimationEngine_videoLayer, NULL);
    ViewGroup_addView(XMLBattleAnimationEngine_rootLayer, XMLBattleAnimationEngine_playerLayer, NULL);
    ViewGroup_addView(XMLBattleAnimationEngine_rootLayer, XMLBattleAnimationEngine_cpuLayer, NULL);
    Dialog_setContentView(XMLBattleAnimationEngine_dialog, XMLBattleAnimationEngine_rootLayer);
    (XMLBattleAnimationEngine_animationDialogShow = true);
    /* J2C_REVIEW: try/catch aproximado */
    DocumentBuilder * builder = J2C_TODO("metodo de objeto sem tipo", "newDocumentBuilder");
    Document * doc = J2C_TODO("metodo de objeto externo", "DocumentBuilder.parse");
    Element * root = J2C_TODO("metodo de objeto externo", "Document.getDocumentElement");
    NodeList * settingsList = J2C_TODO("metodo de objeto externo", "Element.getElementsByTagName");
    if ((J2C_TODO("metodo de objeto externo", "NodeList.getLength") > 0)) {
        {
        Element * settings = ((Element *)(J2C_TODO("metodo de objeto externo", "NodeList.item")));
        (XMLBattleAnimationEngine_pausegm = true);
        (XMLBattleAnimationEngine_blocktouch = true);
        (XMLBattleAnimationEngine_exclusiveFrames = true);
        const char * bgAttr = J2C_TODO("metodo de objeto externo", "Element.getAttribute");
        if ((((bgAttr != NULL) && (Str_len(bgAttr) > 0)) && (!Str_eqIC(bgAttr, "none")))) {
            {
            int32_t bgColor = J2C_TODO("campo de objeto sem tipo", "BLACK");
            /* J2C_REVIEW: try/catch aproximado */
            if (!Str_eqIC(bgAttr, "black")) {
                (bgColor = J2C_TODO("metodo de objeto sem tipo", "parseColor"));
            }
            J2C_TODO("try/catch não traduzido", "Throwable");
            View * bgView = View_new();
            View_setBackgroundColor(bgView, bgColor);
            View_setAlpha(bgView, XMLBattleAnimationEngine_getFloat(settings, "bgAlpha", 1.0f));
            ViewGroup_addView(XMLBattleAnimationEngine_rootLayer, bgView, J2C_TODO("new de classe externa", "LayoutParams"));
            }
        }
        (XMLBattleAnimationEngine_fitMode = J2C_TODO("metodo de objeto externo", "Element.getAttribute"));
        if (((XMLBattleAnimationEngine_fitMode == NULL) || (Str_len(XMLBattleAnimationEngine_fitMode) == 0))) {
            (XMLBattleAnimationEngine_fitMode = "contain");
        }
        (XMLBattleAnimationEngine_baseWidth = XMLBattleAnimationEngine_getInt(settings, "baseWidth", 0));
        (XMLBattleAnimationEngine_baseHeight = XMLBattleAnimationEngine_getInt(settings, "baseHeight", 0));
        if (((XMLBattleAnimationEngine_baseWidth > 0) && (XMLBattleAnimationEngine_baseHeight > 0))) {
            {
            float sx = (((float)(XMLBattleAnimationEngine_screenWidth)) / XMLBattleAnimationEngine_baseWidth);
            float sy = (((float)(XMLBattleAnimationEngine_screenHeight)) / XMLBattleAnimationEngine_baseHeight);
            if (Str_eq(XMLBattleAnimationEngine_fitMode, "stretch")) {
                {
                (XMLBattleAnimationEngine_scaleXFactor = sx);
                (XMLBattleAnimationEngine_scaleYFactor = sy);
                (XMLBattleAnimationEngine_offsetX = 0.0f);
                (XMLBattleAnimationEngine_offsetY = 0.0f);
                }
            } else if (Str_eq(XMLBattleAnimationEngine_fitMode, "cover")) {
                {
                (XMLBattleAnimationEngine_scaleFactor = fmax(sx, sy));
                (XMLBattleAnimationEngine_scaleXFactor = XMLBattleAnimationEngine_scaleFactor);
                (XMLBattleAnimationEngine_scaleYFactor = XMLBattleAnimationEngine_scaleFactor);
                float scaledWidth = (XMLBattleAnimationEngine_baseWidth * XMLBattleAnimationEngine_scaleFactor);
                float scaledHeight = (XMLBattleAnimationEngine_baseHeight * XMLBattleAnimationEngine_scaleFactor);
                (XMLBattleAnimationEngine_offsetX = ((XMLBattleAnimationEngine_screenWidth - scaledWidth) / 2.0f));
                (XMLBattleAnimationEngine_offsetY = ((XMLBattleAnimationEngine_screenHeight - scaledHeight) / 2.0f));
                }
            } else {
                {
                (XMLBattleAnimationEngine_scaleFactor = fmin(sx, sy));
                (XMLBattleAnimationEngine_scaleXFactor = XMLBattleAnimationEngine_scaleFactor);
                (XMLBattleAnimationEngine_scaleYFactor = XMLBattleAnimationEngine_scaleFactor);
                float scaledWidth = (XMLBattleAnimationEngine_baseWidth * XMLBattleAnimationEngine_scaleFactor);
                float scaledHeight = (XMLBattleAnimationEngine_baseHeight * XMLBattleAnimationEngine_scaleFactor);
                (XMLBattleAnimationEngine_offsetX = ((XMLBattleAnimationEngine_screenWidth - scaledWidth) / 2.0f));
                (XMLBattleAnimationEngine_offsetY = ((XMLBattleAnimationEngine_screenHeight - scaledHeight) / 2.0f));
                }
            }
            }
        } else {
            {
            (XMLBattleAnimationEngine_baseWidth = XMLBattleAnimationEngine_screenWidth);
            (XMLBattleAnimationEngine_baseHeight = XMLBattleAnimationEngine_screenHeight);
            (XMLBattleAnimationEngine_scaleXFactor = 1.0f);
            (XMLBattleAnimationEngine_scaleYFactor = 1.0f);
            (XMLBattleAnimationEngine_offsetX = 0.0f);
            (XMLBattleAnimationEngine_offsetY = 0.0f);
            }
        }
        }
    }
    if (XMLBattleAnimationEngine_blocktouch) {
        {
        Dialog_setCancelable(XMLBattleAnimationEngine_dialog, false);
        J2C_TODO("API externa sem esse metodo", "Dialog.setCanceledOnTouchOutside");
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "setLayout");
    Dialog_show(XMLBattleAnimationEngine_dialog);
    NodeList * timelines = J2C_TODO("metodo de objeto externo", "Element.getElementsByTagName");
    int32_t globalOffset = 0;
    int32_t totalDuration = 0;
    if (debug) {
        {
        for (int32_t t = 0; (t < J2C_TODO("metodo de objeto externo", "NodeList.getLength")); (t++)) {
            {
            Element * timeline = ((Element *)(J2C_TODO("metodo de objeto externo", "NodeList.item")));
            int32_t loop = XMLBattleAnimationEngine_getInt(timeline, "loop", 1);
            J2CList * events = XMLBattleAnimationEngine_parseEvents(timeline);
            int32_t duration = XMLBattleAnimationEngine_calculateTotalDuration(events);
            (totalDuration += (duration * loop));
            }
        }
        XMLBattleAnimationEngine_addTimelineAndCloseButton(context, totalDuration);
        }
    }
    for (int32_t t = 0; (t < J2C_TODO("metodo de objeto externo", "NodeList.getLength")); (t++)) {
        {
        Element * timeline = ((Element *)(J2C_TODO("metodo de objeto externo", "NodeList.item")));
        int32_t loop = XMLBattleAnimationEngine_getInt(timeline, "loop", 1);
        J2CList * events = XMLBattleAnimationEngine_parseEvents(timeline);
        (totalDuration = XMLBattleAnimationEngine_calculateTotalDuration(events));
        for (int32_t l = 0; (l < loop); (l++)) {
            {
            int32_t offset = (l * totalDuration);
            for (int32_t i = 0; (i < J2CList_size(events)); (i++)) {
                {
                AnimEvent * e = ((AnimEvent *)(J2CList_get(events, i)));
                (XMLBattleAnimationEngine_eventAbsoluteStart = ((globalOffset + e->start) + offset));
                Runnable * r = J2C_TODO("classe anonima", "Runnable");
                J2CList_add(XMLBattleAnimationEngine_scheduledRunnables, (void *)(r));
                Handler_postDelayedCompat(XMLBattleAnimationEngine_handler, r, ((globalOffset + e->start) + offset), NULL);
                }
            }
            }
        }
        (globalOffset += (totalDuration * loop));
        }
    }
    XMLBattleAnimationEngine_AnimationTime(globalOffset);
    (XMLBattleAnimationEngine_animationStartTime = SystemClock_uptimeMillis());
    (XMLBattleAnimationEngine_animationOffset = 0);
    J2CList_clear(XMLBattleAnimationEngine_scheduledRunnables);
    J2C_TODO("try/catch não traduzido", "Throwable");
}
