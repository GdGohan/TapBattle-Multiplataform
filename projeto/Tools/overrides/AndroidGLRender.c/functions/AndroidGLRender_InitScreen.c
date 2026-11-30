void AndroidGLRender_InitScreen(AndroidGLRender *self, GL10 * gl10, int32_t width, int32_t height) {
    (self->gw->iScreenBaseWidth = width);
    (self->gw->iScreenBaseHeight = height);
    (self->gw->fScreenScale = (320.0f / height));
    (self->gw->iScreenScalWidth = ((int32_t)((width * self->gw->fScreenScale))));
    (self->gw->iScreenScalHeight = 320);
    (self->gw->iScreenScalWidthMax = 568);
    (self->gw->iFrameScalWidth = 0);
    (self->gw->iFrameScalHeight = 0);
    (self->gw->build_model = "PSP");
    (self->gw->build_version[0] = 6);
    (self->gw->build_version[1] = 0);
    (self->gw->fScreenGameScale = (self->gw->iScreenScalWidth / 480.0f));
    (self->gw->iScreenOffsetX = ((self->gw->iScreenScalWidth - 480) / 2));
    (self->gw->iScreenDrawOffsetX = (-((self->gw->iScreenScalWidth / 2) - self->gw->iScreenOffsetX)));
    (self->gw->iScreenDrawOffsetY = (-(self->gw->iScreenScalHeight / 2)));
    if (((self->gl20 == NULL) && AndroidGLRender_isDeviceSupportGLES2())) {
        (self->gl20 = GL20_new());
    }
    (gl10 = AndroidGLRender_activeGL(self, gl10));
    glViewport(0, 0, width, height);
    glEnable(3042);          /* GL_BLEND */
    glBlendFunc(770, 771);   /* SRC_ALPHA, ONE_MINUS_SRC_ALPHA */
    glDisable(3024);         /* GL_DITHER */
    if ((self->gl20 != NULL)) {
        {
        Graphics2D_setFixedFunction(Graphics2D_getInstance(), false);
        Graphics2D_InitGL(Graphics2D_getInstance(), self->gw);
        }
    } else {
        {
        Graphics2D_InitFixed(Graphics2D_getInstance(), self->gw, gl10);
        }
    }
    {
    GL10_glMatrixMode(5889);
    GL10_glLoadIdentity();
    GL10_glOrthof((-(self->gw->iScreenScalWidth / 2.0f)), (self->gw->iScreenScalWidth / 2.0f), (-(self->gw->iScreenScalHeight / 2.0f)), (self->gw->iScreenScalHeight / 2.0f), (-100.0f), 100.0f);
    GL10_glMatrixMode(5888);
    GL10_glLoadIdentity();
    }
    if (self->bContextCreated) {
        {
        (self->bContextCreated = false);
        if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBManajer_CLSID))) {
            {
            ((TCBManajer *)(self->tm));
            }
        } else if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBMan_2_CLSID))) {
            {
            ((TCBMan_2 *)(self->tm));
            }
        }
        }
    }
    (self->bInit = true);
}
