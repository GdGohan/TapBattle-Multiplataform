void Effects_createTextures(GlobalWork * gw) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(Effects_animations); j2c_iNone++) {
        EffectAnimation * anim = (EffectAnimation *)J2CList_get(Effects_animations, j2c_iNone);
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(anim->frames); j2c_iNone++) {
            EffectFrame * f = (EffectFrame *)J2CList_get(anim->frames, j2c_iNone);
            {
            if (J2CMap_has(Effects_textureCache, ((const void *)(f->imageName)))) {
                {
                AndroidGLTexture * t = ((AndroidGLTexture *)(J2CMap_get(Effects_textureCache, ((const void *)(f->imageName)))));
                (f->texture = t);
                (f->textureId = AndroidGLTexture_GetImage(t));
                (f->width = AndroidGLTexture_GetWidth(t));
                (f->height = AndroidGLTexture_GetHeight(t));
                continue;
                }
            }
            {
                J2CExFrame j2c_tf1;
                static const int32_t j2c_tc1[] = { J2C_EX_Exception };
                J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                if (setjmp(j2c_tf1.jb) == 0) {
                    int8_t * data = Utility_readDataRaw(gw->context, f->imageName);
                    if (data == NULL) {
                        Log_w("Effects", J2C_concat("frame de efeito ausente: ", f->imageName));
                        J2C_ex_pop(&j2c_tf1);
                        continue;
                    }
                    AndroidGLTexture * tex = AndroidGLTexture_new__1();
                    AndroidGLTexture_loadTexture__4(tex, gw->gl, data, 0, J2C_ALEN(data), false);
                    (f->texture = tex);
                    (f->textureId = AndroidGLTexture_GetImage(tex));
                    (f->width = AndroidGLTexture_GetWidth(tex));
                    (f->height = AndroidGLTexture_GetHeight(tex));
                    J2CMap_putK(Effects_textureCache, ((const void *)((void *)(J2C_strkeep(f->imageName)))), (void *)((void *)(tex)), J2C_K_STR);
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
        }
        }
    }
}
