void AndroidGLRender_onDrawFrame(AndroidGLRender *self, GL10 * gl10) {
    (gl10 = AndroidGLRender_activeGL(self, gl10));
    while (((AndroidGLRender_bDebugPause || AndroidGLRender_bStory) || XMLBattleAnimationEngine_pausegm)) {
        {
        if (NewsData_draw) {
            return;
        }
        /* J2C_REVIEW: try/catch aproximado */
        Thread_sleep(100);
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
    }
    if ((((!self->bInit) || (self->gw == NULL)) || (self->tm == NULL))) {
        {
        return;
        }
    }
    if ((self->gw != NULL)) {
        {
        PROF_BEGIN(PROF_ANIM);
        if ((Utility_GIFtex != NULL)) {
            {
            J2CIter * it = J2CList_iter(Utility_GIFtex);
            while (J2CIter_hasNext(it)) {
                {
                AndroidGLTexture * tex = J2CIter_next(it);
                if (AndroidGLTexture_isGIF(tex)) {
                    {
                    AndroidGLTexture_updateGIFFrame(tex, gl10);
                    }
                } else if (AndroidGLTexture_isAPNG(tex)) {
                    {
                    AndroidGLTexture_updateAPNGFrame(tex, gl10);
                    }
                } else if (AndroidGLTexture_isVideo(tex)) {
                    {
                    AndroidGLTexture_updateVideoFrame(tex, gl10);
                    }
                } else {
                    {
                    J2CIter_remove(it);
                    }
                }
                }
            }
            J2CIter_free(it);
            }
        }
        PROF_END(PROF_ANIM);
        PROF_BEGIN(PROF_MODEL);
        if ((GameData_temp != NULL)) {
            {
            J2CIter * m = J2CList_iter(GameData_temp->models);
            while (J2CIter_hasNext(m)) {
                {
                AndroidGLModelWithTransform * model = J2CIter_next(m);
                AndroidGLModelWithTransform_draw(model, gl10);
                }
            }
            J2CIter_free(m);
            }
        }
        if ((GameData_temp2 != NULL)) {
            {
            J2CIter * n = J2CList_iter(GameData_temp2->models2);
            while (J2CIter_hasNext(n)) {
                {
                AndroidGLModelWithTransform * model2 = J2CIter_next(n);
                AndroidGLModelWithTransform_draw(model2, gl10);
                }
            }
            J2CIter_free(n);
            }
        }
        }
    }
    PROF_END(PROF_MODEL);
    if (((self->gl20 != NULL) && ((GameData_temp != NULL) || (GameData_temp2 != NULL)))) {
        {
        Graphics2D_invalidateGLState(Graphics2D_getInstance());
        }
    }
    if (TCBManajer_bChrLoading) {
        return;
    }
    /* J2C_REVIEW: try/catch aproximado */
    if ((!KeyguardManager_inKeyguardRestrictedInputMode())) {
        {
        GlobalWork_setTCBM(self->gw, self->tm);
        (self->gw->gl = gl10);
        if ((!self->gw->bThreadActive)) {
            {
            if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBManajer_CLSID))) {
                {
                ((TCBManajer *)(self->tm));
                }
            } else if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBMan_2_CLSID))) {
                {
                ((TCBMan_2 *)(self->tm));
                }
            }
            (self->gw->gl = NULL);
            ((Activity *)(self->gw->context));
            return;
            }
        }
        if ((self->gw->bAppPause || (self->gw->iPauseWait > 0))) {
            {
            if ((self->gw->iPauseWait == 3)) {
                {
                (self->gw->bAppPause = false);
                (self->gw->gl = NULL);
                }
            }
            (self->gw->iPauseWait--);
            return;
            }
        }
        if ((!self->gw->bRenderStop)) {
            PROF_BEGIN(PROF_RUN);
            TCBManajer_Run((TCBManajer *)self->tm, self->gw);
            PROF_END(PROF_RUN);
        }
        (self->gw->gl = NULL);
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
