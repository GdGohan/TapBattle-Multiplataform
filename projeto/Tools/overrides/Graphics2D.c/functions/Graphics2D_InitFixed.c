void Graphics2D_InitFixed(Graphics2D *self, GlobalWork * gw, GL10 * gl) {
    Graphics2D_Init(self);
    (self->_fixed = true);
    (self->iGlRed = (self->iGlGreen = (self->iGlBlue = (self->iGlAlpha = 255))));
    (self->iDrawMode = (-1));
    (self->iBindID = (-1));
    (self->iPrimitiveType = (-1));
    (self->iVertexCount = 0);
    (self->iCoordCount = 0);
    (self->iColorCount = 0);
    (self->iIndexCount = 0);
    (self->iIndexPos = 0);
    (self->_pushMatrix = 0);
    (self->_scal[0] = (self->_scal[1] = (self->_scal[2] = 100)));
    (self->_translate[0] = (self->_translate[1] = (self->_translate[2] = 0)));
    if (((gw != NULL) && (gw->iScreenScalWidth > 0))) {
        {
        (self->_fOrthoL = (-(gw->iScreenScalWidth / 2.0f)));
        (self->_fOrthoR = (gw->iScreenScalWidth / 2.0f));
        (self->_fOrthoB = (-(gw->iScreenScalHeight / 2.0f)));
        (self->_fOrthoT = (gw->iScreenScalHeight / 2.0f));
        }
    }
    if ((gl != NULL)) {
        {
        Graphics2D_applyFixedOrtho(self, gl);
        GL10_glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glEnable(GL_BLEND);
        glBlendFunc(self->blendSrc, self->blendDst);
        }
    }
}
