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
