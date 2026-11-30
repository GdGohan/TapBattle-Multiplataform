GamepadInput *GamepadInput_new(void) {
    GamepadInput *self = (GamepadInput *)J2C_OBJECT_CALLOC(1, sizeof(GamepadInput));
    if (!self) return NULL;
    self->__cls = GamepadInput_CLSID;
    self->pressed = J2C_NEWARR(bool, (GamepadInput_MAX_KEYCODE + 1));
    GamepadInput___init(self);
    return self;
}
