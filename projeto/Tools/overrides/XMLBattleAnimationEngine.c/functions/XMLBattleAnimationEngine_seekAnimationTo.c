void XMLBattleAnimationEngine_seekAnimationTo(int32_t progress) {
    (XMLBattleAnimationEngine_animationOffset = progress);
    (XMLBattleAnimationEngine_animationStartTime = SystemClock_uptimeMillis());
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(XMLBattleAnimationEngine_scheduledRunnables); j2c_iNone++) {
        Runnable * r = (Runnable *)J2CList_get(XMLBattleAnimationEngine_scheduledRunnables, j2c_iNone);
        {
        Handler_removeCallbacks(XMLBattleAnimationEngine_animationHandler, r, NULL);
        }
    }
    J2CList_clear(XMLBattleAnimationEngine_scheduledRunnables);
    /* J2C_REVIEW: try/catch aproximado */
    DocumentBuilder * builder = J2C_TODO("metodo de objeto sem tipo", "newDocumentBuilder");
    Document * doc = J2C_TODO("metodo de objeto externo", "DocumentBuilder.parse");
    Element * root = J2C_TODO("metodo de objeto externo", "Document.getDocumentElement");
    NodeList * timelines = J2C_TODO("metodo de objeto externo", "Element.getElementsByTagName");
    int32_t globalOffset = 0;
    ViewGroup_removeAllViews(XMLBattleAnimationEngine_playerLayer);
    ViewGroup_removeAllViews(XMLBattleAnimationEngine_cpuLayer);
    for (int32_t t = 0; (t < J2C_TODO("metodo de objeto externo", "NodeList.getLength")); (t++)) {
        {
        Element * timeline = ((Element *)(J2C_TODO("metodo de objeto externo", "NodeList.item")));
        int32_t loop = XMLBattleAnimationEngine_getInt(timeline, "loop", 1);
        J2CList * events = XMLBattleAnimationEngine_parseEvents(timeline);
        int32_t totalDuration = XMLBattleAnimationEngine_calculateTotalDuration(events);
        int32_t relativeTime = (progress - globalOffset);
        Utility_showToast__1(J2C_concat("relativeTime: ", Str_valueOfI((int32_t)(relativeTime))));
        for (int32_t l = 0; (l < loop); (l++)) {
            {
            int32_t offsetLoop = (l * totalDuration);
            for (int32_t i = 0; (i < J2CList_size(events)); (i++)) {
                {
                AnimEvent * e = ((AnimEvent *)(J2CList_get(events, i)));
                if (((relativeTime >= e->start) && (relativeTime <= (e->start + e->duration)))) {
                    {
                    if (Str_eq(e->type, "video")) {
                        {
                        int32_t videoPos = (relativeTime - e->start);
                        if ((videoPos < 0)) {
                            (videoPos = 0);
                        } else if ((videoPos > e->duration)) {
                            (videoPos = e->duration);
                        }
                        if ((XMLBattleAnimationEngine_currentVideoView != NULL)) {
                            {
                            J2C_TODO("metodo de objeto externo", "VideoView.stopPlayback");
                            ViewGroup_removeView(XMLBattleAnimationEngine_videoLayer, XMLBattleAnimationEngine_currentVideoView);
                            (XMLBattleAnimationEngine_currentVideoView = NULL);
                            }
                        }
                        XMLBattleAnimationEngine_showVideo(Utility_activ, e);
                        J2C_TODO("metodo de objeto externo", "VideoView.seekTo");
                        }
                    } else {
                        {
                        Runnable * r = J2C_TODO("classe anonima", "Runnable");
                        J2CList_add(XMLBattleAnimationEngine_scheduledRunnables, (void *)(r));
                        Handler_postDelayedCompat(XMLBattleAnimationEngine_animationHandler, r, (e->start - relativeTime), NULL);
                        }
                    }
                    }
                }
                }
            }
            }
        }
        (globalOffset += (totalDuration * loop));
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
