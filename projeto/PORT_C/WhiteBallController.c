/* j2c v4: WhiteBallController */
#include "j2c_all.h"

static int32_t wb_game_x(GlobalWork *gw, int32_t px) ;
static int32_t wb_game_y(GlobalWork *gw, int32_t py) ;

/* Mesma conversao de AndroidGLView.onTouchEvent: pixel de tela -> coordenada do jogo. */
static int32_t wb_game_x(GlobalWork *gw, int32_t px) { return gw ? (int32_t)(px * gw->fScreenScale) - gw->iScreenOffsetX : px; }
static int32_t wb_game_y(GlobalWork *gw, int32_t py) { return gw ? (int32_t)(py * gw->fScreenScale) - gw->iScreenOffsetY : py; }

int32_t WhiteBallController_SPEED;
int32_t WhiteBallController_CLICK_ID;
void WhiteBallController___init(WhiteBallController *self) {
    if (!self) return;
}

WhiteBallController *WhiteBallController_new(void) {
    WhiteBallController *self = (WhiteBallController *)J2C_OBJECT_CALLOC(1, sizeof(WhiteBallController));
    if (!self) return NULL;
    self->__cls = WhiteBallController_CLSID;
    self->x = 0;
    self->y = 0;
    WhiteBallController___init(self);
    return self;
}

/* completo: 0 TODO */
void WhiteBallController_createTexture(WhiteBallController *self) {
    if ((self->ballTexture == NULL)) {
        (self->ballTexture = AndroidGLTexture_new__1());
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (self->data = Utility_getFileBytes("Config/ball.png"));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
}

/* completo: 0 TODO */
void WhiteBallController_step(WhiteBallController *self, GlobalWork * gw, GamepadInput * gp, KeyData * keyData) {
    if (((self->ballTexture == NULL) || (self->data == NULL))) {
        return;
    }
    int32_t sw = gw->iScreenBaseWidth;
    int32_t sh = gw->iScreenBaseHeight;
    if ((!self->placed)) {
        {
        (self->x = ((sw > 0) ? (sw / 2) : 240));
        (self->y = ((sh > 0) ? (sh / 2) : 160));
        (self->placed = true);
        }
    }
    /* PSP (sem toque): o cursor do controle fica sempre visivel nos menus. */
    if (!ap_plat_has_touch()) (self->use = true);
    /* PSP (sem toque): o cursor do controle fica sempre visivel nos menus. */
    if (!ap_plat_has_touch()) (self->use = true);
    /* PSP (sem toque): o cursor do controle fica sempre visivel nos menus. */
    if (!ap_plat_has_touch()) (self->use = true);
    /* PSP (sem toque): o cursor do controle fica sempre visivel nos menus. */
    if (!ap_plat_has_touch()) (self->use = true);
    /* PSP (sem toque): o cursor do controle fica sempre visivel nos menus. */
    if (!ap_plat_has_touch()) (self->use = true);
    int32_t bits = GamepadInput_padBits(gp);
    int32_t mx = 0;
    int32_t my = 0;
    if (((bits & 1) != 0)) {
        (my -= WhiteBallController_SPEED);
    }
    if (((bits & 2) != 0)) {
        (my += WhiteBallController_SPEED);
    }
    if (((bits & 4) != 0)) {
        (mx -= WhiteBallController_SPEED);
    }
    if (((bits & 8) != 0)) {
        (mx += WhiteBallController_SPEED);
    }
    (mx += ((int32_t)((GamepadInput_leftX(gp) * WhiteBallController_SPEED))));
    (my += ((int32_t)((GamepadInput_leftY(gp) * WhiteBallController_SPEED))));
    if (((mx != 0) || (my != 0))) {
        {
        (self->x += mx);
        (self->y += my);
        if ((sw > 0)) {
            (self->x = J2C_maxI(0, J2C_minI((sw - 1), self->x)));
        }
        if ((sh > 0)) {
            (self->y = J2C_maxI(0, J2C_minI((sh - 1), self->y)));
        }
        (self->use = true);
        }
    }
    bool down = GamepadInput_held(gp, KeyEvent_KEYCODE_BUTTON_A);
    if (down) {
        {
        (self->use = true);
        KeyData_Set(keyData, wb_game_x(gw, self->x), wb_game_y(gw, self->y), (self->clicking ? 0 : 1), WhiteBallController_CLICK_ID);
        (self->clicking = true);
        }
    } else {
        {
        WhiteBallController_release(self, keyData);
        }
    }
}

/* completo: 0 TODO */
void WhiteBallController_release(WhiteBallController *self, KeyData * keyData) {
    if (self->clicking) {
        {
        KeyData_Clear(keyData, WhiteBallController_CLICK_ID);
        (self->clicking = false);
        }
    }
}

/* completo: 0 TODO */
int32_t WhiteBallController_getWidth(WhiteBallController *self) {
    return AndroidGLTexture_GetWidth(self->ballTexture);
}

/* completo: 0 TODO */
int32_t WhiteBallController_getHeight(WhiteBallController *self) {
    return AndroidGLTexture_GetHeight(self->ballTexture);
}

/* completo: 0 TODO */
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

void WhiteBallController__clinit(void) {
    WhiteBallController_SPEED = 8;
    WhiteBallController_CLICK_ID = 0;
}

