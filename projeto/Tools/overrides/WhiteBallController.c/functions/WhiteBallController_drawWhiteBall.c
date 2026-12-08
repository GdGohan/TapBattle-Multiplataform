void WhiteBallController_drawWhiteBall(WhiteBallController *self, GL10 * gl, GlobalWork * gw) {
    if (((self->ballTexture == NULL) || (self->data == NULL))) {
        return;
    }
    if ((!self->created)) {
        {
        AndroidGLTexture_loadTexture__4(self->ballTexture, gl, self->data, 0, J2C_ALEN(self->data), false);
        (self->created = true);
        }
    }
    if ((self->coord == NULL)) {
        {
        (self->coord = J2C_NEWARR(float, 12));
        (self->coord[0] = 0);
        (self->coord[1] = 0);
        (self->coord[2] = 0);
        (self->coord[3] = 1);
        (self->coord[4] = 1);
        (self->coord[5] = 1);
        (self->coord[8] = 1);
        (self->coord[9] = 0);
        }
    }
    int32_t w = WhiteBallController_getWidth(self);
    int32_t h = WhiteBallController_getHeight(self);
    /* x/y estao em pixels de tela com origem no canto (os mesmos do toque), mas o Graphics2D desenha
     * numa projecao centrada em unidades escaladas (iScreenScalWidth x iScreenScalHeight). Sem a
     * conversao a bolinha saia no canto inferior direito, quase toda fora da tela. */
    float sc = (gw && gw->fScreenScale > 0) ? gw->fScreenScale : 1.0f;
    int32_t bw = (gw && gw->iScreenBaseWidth > 0) ? gw->iScreenBaseWidth : 480;
    int32_t bh = (gw && gw->iScreenBaseHeight > 0) ? gw->iScreenBaseHeight : 272;
    int32_t posx = (int32_t)((self->x - bw / 2) * sc);
    int32_t posy = (int32_t)((self->y - bh / 2) * sc);
    int32_t * vertex = J2C_NEWARR(int32_t, 12);
    (vertex[0] = posx);
    (vertex[1] = (-posy));
    (vertex[2] = posx);
    (vertex[3] = (-(posy + h)));
    (vertex[4] = (posx + w));
    (vertex[5] = (-(posy + h)));
    (vertex[8] = (posx + w));
    (vertex[9] = (-posy));
    Graphics2D * g = Graphics2D_getInstance();
    /* Coordenadas absolutas: descarta qualquer matriz deixada pelo ultimo sprite (o Java so limpava depois). */
    Graphics2D_clearMatrix(g, gl);
    /* Coordenadas absolutas: descarta qualquer matriz deixada pelo ultimo sprite (o Java so limpava depois). */
    Graphics2D_clearMatrix(g, gl);
    /* Coordenadas absolutas: descarta qualquer matriz deixada pelo ultimo sprite (o Java so limpava depois). */
    Graphics2D_clearMatrix(g, gl);
    /* Coordenadas absolutas: descarta qualquer matriz deixada pelo ultimo sprite (o Java so limpava depois). */
    Graphics2D_clearMatrix(g, gl);
    /* Coordenadas absolutas: descarta qualquer matriz deixada pelo ultimo sprite (o Java so limpava depois). */
    Graphics2D_clearMatrix(g, gl);
    Graphics2D_drawMode(g, gl, 0);
    Graphics2D_setColorGl(g, gl, 255, 255, 255, 255);
    Graphics2D_drawTexture__2(g, gl, AndroidGLTexture_GetImage(self->ballTexture), vertex, self->coord);
    J2C_arrfree(vertex);   /* Java deixava para o GC; o Graphics2D ja copiou os vertices (vazava 56 bytes por chamada) */
    J2C_arrfree(vertex);   /* Java deixava para o GC; o Graphics2D ja copiou os vertices (vazava 56 bytes por chamada) */
    J2C_arrfree(vertex);   /* Java deixava para o GC; o Graphics2D ja copiou os vertices (vazava 56 bytes por chamada) */
    J2C_arrfree(vertex);   /* Java deixava para o GC; o Graphics2D ja copiou os vertices (vazava 56 bytes por chamada) */
    J2C_arrfree(vertex);   /* Java deixava para o GC; o Graphics2D ja copiou os vertices (vazava 56 bytes por chamada) */
    Graphics2D_clearMatrix(g, gl);
    Graphics2D_drawMode(g, gl, 0);
}
