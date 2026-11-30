void TCBManajer_applyGamepadButtons(TCBManajer *self, GamepadInput * gp) {
    (TCBManajer_gpStartEdge = false);
    /* J2C_REVIEW: try/catch aproximado */
    if (((((Utility_useM || TCBManajer_bPause) || (self->padID == NULL)) || (self->padID[0] < 0)) || (self->padID[1] < 0))) {
        {
        TCBManajer_gpResetPrev(self);
        return;
        }
    }
    ButtonObject * * bos = Controller_gamePad->buttonObj;
    if (((bos[self->padID[0]]->Type != 1) || (bos[self->padID[1]]->Type != 4))) {
        {
        TCBManajer_gpResetPrev(self);
        return;
        }
    }
    bool any = false;
    int32_t dir = GamepadInput_dirBits(gp);
    TCBManajer_gpApply(self, bos[self->padID[0]], 0, dir);
    (any |= (dir != 0));
    for (int32_t i = 1; (i < J2C_ALEN(TCBManajer_GP_KEYS)); (i++)) {
        {
        if (((self->padID[i] < 0) || (bos[self->padID[i]]->Type != 4))) {
            continue;
        }
        bool held = GamepadInput_held(gp, TCBManajer_GP_KEYS[i]);
        TCBManajer_gpApply(self, bos[self->padID[i]], i, (held ? bos[self->padID[i]]->KeyCode[0] : 0));
        (any |= held);
        }
    }
    bool start = GamepadInput_held(gp, KeyEvent_KEYCODE_BUTTON_START);
    (TCBManajer_gpStartEdge = (start && (!self->gpStartPrev)));
    (self->gpStartPrev = start);
    (any |= start);
    if (any) {
        {
        (TCBManajer_useGP = true);
        (TCBManajer_gamepadInputActive = true);
        }
    } else {
        {
        (TCBManajer_gamepadInputActive = false);
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
