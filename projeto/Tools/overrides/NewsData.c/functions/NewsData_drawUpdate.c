void NewsData_drawUpdate(NewsData *self, GL10 * gl, GlobalWork * gw) {
    if (self == NULL) return;   /* PSP offline: NewsData_createNews nao cria o objeto */
    if ((((!self->imgReady) || (self->updateTexture == NULL)) || (self->img == NULL))) {
        {
        return;
        }
    }
    if ((!self->created)) {
        {
        AndroidGLTexture_loadTexture__4(self->updateTexture, gl, self->img, 0, J2C_ALEN(self->img), false);
        (self->created = true);
        }
    }
    int32_t w = AndroidGLTexture_GetWidth(self->updateTexture);
    int32_t h = AndroidGLTexture_GetHeight(self->updateTexture);
    int32_t x = (gw->iScreenDrawOffsetX - (w - 480));
    int32_t y = (gw->iScreenDrawOffsetY - (h - gw->iScreenScalHeight));
    float * __coord = J2C_NEWARR(float, 12);
    int32_t * __vertex = J2C_NEWARR(int32_t, 12);
    (__coord[0] = 0);
    (__coord[1] = 0);
    (__coord[2] = 0);
    (__coord[3] = 1);
    (__coord[4] = 1);
    (__coord[5] = 1);
    (__coord[8] = 1);
    (__coord[9] = 0);
    (__vertex[0] = x);
    (__vertex[1] = (-y));
    (__vertex[2] = x);
    (__vertex[3] = (-(y + h)));
    (__vertex[4] = (x + w));
    (__vertex[5] = (-(y + h)));
    (__vertex[8] = (x + w));
    (__vertex[9] = (-y));
<<<<<<< HEAD
    Graphics2D_drawMode(Graphics2D_getInstance(), gl, 2);
    Graphics2D_setColor(Graphics2D_getInstance(), gl, 255, 255, 255, 255);
    Graphics2D_drawTexture__2(Graphics2D_getInstance(), gl, AndroidGLTexture_GetImage(self->updateTexture), __vertex, __coord);
=======
    Graphics2D_clearMatrix(Graphics2D_getInstance(), gl);
    Graphics2D_drawMode(Graphics2D_getInstance(), gl, 0);
    Graphics2D_setColorGl(Graphics2D_getInstance(), gl, 255, 255, 255, 255);
    Graphics2D_drawTexture__2(Graphics2D_getInstance(), gl, AndroidGLTexture_GetImage(self->updateTexture), __vertex, __coord);
    J2C_arrfree(__vertex); J2C_arrfree(__coord);   /* Java deixava para o GC */
>>>>>>> deec5fe (commit)
    Graphics2D_clearMatrix(Graphics2D_getInstance(), gl);
    Graphics2D_drawMode(Graphics2D_getInstance(), gl, 0);
}
