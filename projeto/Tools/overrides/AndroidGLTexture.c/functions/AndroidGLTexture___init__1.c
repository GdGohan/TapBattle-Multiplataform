void AndroidGLTexture___init__1(AndroidGLTexture *self) {
    if (!self) return;
    (self->tex = J2C_NEWARR(int32_t, 1));
    (self->tex[0] = 0);
    J2CList_add(AndroidGLTexture__registry, (void *)self);
}
