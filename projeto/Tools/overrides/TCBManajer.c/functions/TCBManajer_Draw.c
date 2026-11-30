void TCBManajer_Draw(TCBManajer *self, GlobalWork * var1) {
    PROF_BEGIN(PROF_DRAWFN);
    if (((!TCBManajer_bDrawSkip) && (!var1->bResume))) {
        {
        (self->gl = var1->gl);
        ShadowBlob_newFrame();
        if ((self->osb != NULL)) {
            {
            PROF_BEGIN(PROF_OSB); offscreen_bind(self->osb, self->gl, var1); PROF_END(PROF_OSB);
            PROF_BEGIN(PROF_G2D); Graphics2D_clear(Graphics2D_getInstance(), var1->gl); PROF_END(PROF_G2D);
            /* J2C_REVIEW: try/catch aproximado */
            PROF_BEGIN(PROF_DRAWEXEC); TCBManajer_DrawExec(self, var1); PROF_END(PROF_DRAWEXEC);
            PROF_BEGIN(PROF_G2D); Graphics2D_flash(Graphics2D_getInstance(), var1->gl); PROF_END(PROF_G2D);
            J2C_TODO("try/catch não traduzido", "Throwable");
            PROF_BEGIN(PROF_OSB); offscreen_bindClear(self->osb, self->gl, var1); PROF_END(PROF_OSB);
            PROF_BEGIN(PROF_G2D); Graphics2D_clear(Graphics2D_getInstance(), var1->gl); PROF_END(PROF_G2D);
            PROF_BEGIN(PROF_OSB); offscreen_draw(self->osb, self->gl, (var1->iScreenDrawOffsetX - var1->iScreenOffsetX), var1->iScreenDrawOffsetY, var1->iScreenScalWidth, var1->iScreenScalHeight); PROF_END(PROF_OSB);
            PROF_BEGIN(PROF_G2D); Graphics2D_flash(Graphics2D_getInstance(), var1->gl); PROF_END(PROF_G2D);
            }
        } else {
            {
            PROF_BEGIN(PROF_G2D); Graphics2D_clear(Graphics2D_getInstance(), var1->gl); PROF_END(PROF_G2D);
            /* J2C_REVIEW: try/catch aproximado */
            PROF_BEGIN(PROF_DRAWEXEC); TCBManajer_DrawExec(self, var1); PROF_END(PROF_DRAWEXEC);
            PROF_BEGIN(PROF_G2D); Graphics2D_flash(Graphics2D_getInstance(), var1->gl); PROF_END(PROF_G2D);
            J2C_TODO("try/catch não traduzido", "Throwable");
            }
        }
        }
    } else {
        {
        PROF_BEGIN(PROF_G2D); Graphics2D_clear(Graphics2D_getInstance(), var1->gl); PROF_END(PROF_G2D);
        }
    }
    PROF_END(PROF_DRAWFN);
}
