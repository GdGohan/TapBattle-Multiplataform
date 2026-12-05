void AndroidGLTexture_updateAPNGFrame(AndroidGLTexture *self, GL10 * gl) {
    if ((gl == NULL)) {
        return;
    }
    if (((((!self->isApng) || (self->apngFrames == NULL)) || (J2CList_size(self->apngFrames) == 0)) || (!self->textureCreated))) {
        {
        (self->isApng = false);
        return;
        }
    }
    int64_t now = J2C_millis();
    if (((self->apngIndex >= J2CList_size(self->apngFrames)) || (self->apngIndex >= J2CList_size(self->apngDelays)))) {
        {
        (self->apngIndex = 0);
        }
    }
    int32_t delay = J2C_unboxi(J2CList_get(self->apngDelays, self->apngIndex));
    if (((now - self->lastFrameTime) < delay)) {
        {
        return;
        }
    }
    (self->lastFrameTime = now);
    int8_t * frameData = ((int8_t *)(J2CList_get(self->apngFrames, self->apngIndex)));
    Bitmap * frame = BitmapFactory_decodeByteArray(frameData, 0, J2C_ALEN(frameData), NULL);
    if ((frame == NULL)) {
        {
        (self->isApng = false);
        return;
        }
    }
    if ((self->tex == NULL)) {
        (self->tex = J2C_NEWARR(int32_t, 1));
    }
    (self->textureCreated = AndroidGLTexture_uploadFrame(self, gl, frame, self->isSmooth));
    Bitmap_destroy(frame);                                  /* a textura ja tem a copia */
    (self->apngIndex++);
    if ((self->apngIndex >= J2CList_size(self->apngFrames))) {
        {
        (self->apngIndex = 0);
        (self->currentLoop++);
        if (((self->loopCount != 0) && (self->currentLoop >= self->loopCount))) {
            {
            (self->isApng = false);
            return;
            }
        }
        }
    }
}
