void NewMenu_buildText(GL10 * gl, Elem * e, const char * s, const char * key) {
    Bitmap * volatile bmp = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            Paint * p = Paint_new(Paint_ANTI_ALIAS_FLAG);
            Paint_setTypeface(p, NewMenu_faceOf(e));
            Paint_setTextSize(p, (e->size * NewMenu_Q));
            int32_t pad = ((e->outlineW * NewMenu_Q) + 2);
            FontMetrics * fm = Paint_getFontMetricsObject(p);
            int32_t volatile tw = (((int32_t)(ceil(Paint_measureText(p, s)))) + (pad * 2));
            int32_t volatile th = (((int32_t)(ceil((((Paint_FontMetrics *)fm)->descent - ((Paint_FontMetrics *)fm)->ascent)))) + (pad * 2));
            (tw = J2C_maxI(2, J2C_minI(2048, tw)));
            (th = J2C_maxI(2, J2C_minI(1024, th)));
            (bmp = Bitmap_createBitmap(tw, th, Bitmap_Config_ARGB_8888));
            Canvas * c = Canvas_new(bmp);
            float baseY = (pad - ((Paint_FontMetrics *)fm)->ascent);
            if ((e->outlineW > 0)) {
                {
                Paint_setStyle(p, Paint_Style_STROKE);
                Paint_setStrokeWidth(p, ((e->outlineW * 2.0f) * NewMenu_Q));
                Paint_setStrokeJoin(p, Paint_Join_ROUND);
                Paint_setColor(p, e->outline);
                Canvas_drawText(c, s, pad, baseY, p);
                }
            }
            Paint_setStyle(p, Paint_Style_FILL);
            Paint_setColor(p, e->color);
            Canvas_drawText(c, s, pad, baseY, p);
            AndroidGLTexture * nt = AndroidGLTexture_new__1();
            if ((AndroidGLTexture_loadTexture__1(nt, gl, bmp, true) && (AndroidGLTexture_GetImage(nt) != 0))) {
                {
                if ((e->txt != NULL)) {
                    {
                    J2CList_add(NewMenu_graveyard, (void *)(e->txt));
                    }
                }
                (e->txt = nt);
                (e->txtKey = J2C_strkeep(key));
                (e->txtW = tw);
                (e->txtH = th);
                (e->txtPad = pad);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                J2C_ex_printStackTrace(t);
                (e->txtKey = J2C_strkeep(key));
            } else {
                if ((bmp != NULL)) {
                    Bitmap_recycle(bmp);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            if ((bmp != NULL)) {
                Bitmap_recycle(bmp);
            }
        }
    }
}
