void AndroidGLTexture_invalidateAll(void) {
    for (int32_t i = (J2CList_size(AndroidGLTexture__registry) - 1); (i >= 0); (i--)) {
        {
        AndroidGLTexture * t = (AndroidGLTexture *)J2CList_get(AndroidGLTexture__registry, i);
        if ((t == NULL)) {
            {
            J2CList_removeAt(AndroidGLTexture__registry, i);
            }
        } else {
            {
            if ((t->video != NULL)) {
                {
                VideoTexture_release(t->video, false);
                (t->video = NULL);
                (t->isVideo = false);
                }
            }
            if ((t->tex != NULL)) {
                {
                (t->tex[0] = 0);
                }
            }
            }
        }
        }
    }
}
