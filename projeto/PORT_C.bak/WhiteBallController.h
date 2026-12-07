/* j2c v4: WhiteBallController (de WhiteBallController.java) */
#ifndef J2C_WHITEBALLCONTROLLER_H
#define J2C_WHITEBALLCONTROLLER_H

typedef struct WhiteBallController {
    int32_t __cls;
    int32_t x;
    int32_t y;
    GamepadInput * gamepad;
    KeyData * keyData;
    int32_t id;
    AndroidGLTexture * ballTexture;
    float * coord;
    int8_t * data;
    bool created;
    bool use;
    bool placed;
    bool clicking;
} WhiteBallController;

extern int32_t WhiteBallController_SPEED;
extern int32_t WhiteBallController_CLICK_ID;

void WhiteBallController___init(WhiteBallController *self);
WhiteBallController *WhiteBallController_new(void);
void WhiteBallController_createTexture(WhiteBallController *self);
void WhiteBallController_step(WhiteBallController *self, GlobalWork * gw, GamepadInput * gp, KeyData * keyData);
void WhiteBallController_release(WhiteBallController *self, KeyData * keyData);
int32_t WhiteBallController_getWidth(WhiteBallController *self);
int32_t WhiteBallController_getHeight(WhiteBallController *self);
void WhiteBallController_drawWhiteBall(WhiteBallController *self, GL10 * gl, GlobalWork * gw);
void WhiteBallController__clinit(void);
#endif
