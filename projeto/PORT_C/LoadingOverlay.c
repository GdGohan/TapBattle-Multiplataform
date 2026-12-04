/* j2c v4: LoadingOverlay */
#include "j2c_all.h"

Handler * LoadingOverlay_UI;
LoadingOverlay * LoadingOverlay_inst;
bool LoadingOverlay_wanted;
Data * LoadingOverlay_pending;
void LoadingOverlay___init(LoadingOverlay *self, Context * c) {
    if (!self) return;
    0;
    View_setClickable(ui_custom_host(self), false);
    View_setFocusable(ui_custom_host(self), false);
    View_setVisibility(ui_custom_host(self), J2C_TODO("campo desconhecido", "GONE"));
}

LoadingOverlay *LoadingOverlay_new(Context * c) {
    LoadingOverlay *self = (LoadingOverlay *)J2C_OBJECT_CALLOC(1, sizeof(LoadingOverlay));
    if (!self) return NULL;
    self->__cls = LoadingOverlay_CLSID;
    ui_custom_register(self, (UiCustomDraw)LoadingOverlay_onDraw);   /* extends View: View customizado */
    self->paint = Paint_new(Paint_FILTER_BITMAP_FLAG);
    self->dst = J2C_TODO("new de classe externa", "Rect");
    LoadingOverlay___init(self, c);
    return self;
}

/* completo: 0 TODO */
bool LoadingOverlay_prepare(Context * ctx, const char * name) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * b = Utility_readLoadingFile(ctx, name);
            if (((b == NULL) || (J2C_ALEN(b) < 8))) {
                bool j2c_return_2 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            Data * r = LoadingOverlay_decode(b);
            if ((r == NULL)) {
                bool j2c_return_3 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
            }
            (LoadingOverlay_pending = r);
            bool j2c_return_4 = true;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                LogUtil_log(J2C_concat("LoadingOverlay.prepare: ", J2C_ex_toString(t)));
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
void LoadingOverlay_show(void) {
    (LoadingOverlay_wanted = true);
    Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(LoadingOverlay_anon1_new())));
}

/* completo: 0 TODO */
void LoadingOverlay_hide(void) {
    if (((!LoadingOverlay_wanted) && (LoadingOverlay_inst == NULL))) {
        return;
    }
    (LoadingOverlay_wanted = false);
    Handler_post(LoadingOverlay_UI, (Runnable)LoadingOverlay_anon2_run, LoadingOverlay_anon2_new());
}

/* completo: 0 TODO */
void LoadingOverlay_release(void) {
    (LoadingOverlay_wanted = false);
    (LoadingOverlay_pending = NULL);
    Handler_post(LoadingOverlay_UI, (Runnable)LoadingOverlay_anon3_run, LoadingOverlay_anon3_new());
}

/* parcial: 7 TODO */
Data * LoadingOverlay_decode(int8_t * b) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if (ImageDecoder_isGIF(b, 0, J2C_ALEN(b))) {
        {
        Movie * m = J2C_TODO("metodo de objeto sem tipo", "decodeByteArray");
        if ((((m == NULL) || (J2C_TODO("metodo de objeto externo", "Movie.width") <= 0)) || (J2C_TODO("metodo de objeto externo", "Movie.height") <= 0))) {
            return NULL;
        }
        Data * r = Data_new();
        (r->movie = m);
        (r->dur = J2C_TODO("metodo de objeto externo", "Movie.duration"));
        (r->w = J2C_TODO("metodo de objeto externo", "Movie.width"));
        (r->h = J2C_TODO("metodo de objeto externo", "Movie.height"));
        return r;
        }
    }
    if (ImageDecoder_isAPNG(b, 0, J2C_ALEN(b))) {
        {
        ImageDecoder * dec = ImageDecoder_new(b, 0, J2C_ALEN(b));
        int32_t n = ImageDecoder_getFrameCount(dec);
        if ((n <= 0)) {
            return NULL;
        }
        Data * r = Data_new();
        (r->frames = J2C_NEWARR(Bitmap *, n));
        (r->delays = J2C_NEWARR(int32_t, n));
        for (int32_t i = 0; (i < n); (i++)) {
            {
            Bitmap * f = ImageDecoder_getFrame(dec, i);
            if ((f == NULL)) {
                return NULL;
            }
            int32_t dl = ImageDecoder_getDelay(dec, i);
            if ((dl <= 0)) {
                (dl = 100);
            }
            (r->frames[i] = f);
            (r->delays[i] = dl);
            (r->total += dl);
            }
        }
        (r->w = Bitmap_getWidth(r->frames[0]));
        (r->h = Bitmap_getHeight(r->frames[0]));
        return r;
        }
    }
    return NULL;
}

/* parcial: 3 TODO */
void LoadingOverlay_set(LoadingOverlay *self, Data * nd) {
    (self->d = nd);
    (self->t0 = SystemClock_uptimeMillis());
    J2C_TODO("metodo desconhecido", "setLayerType");
}

/* parcial: 3 TODO */
void LoadingOverlay_onDraw(LoadingOverlay *self, Canvas * c) {
    Data * x = self->d;
    if ((x == NULL)) {
        return;
    }
    int32_t W = View_getWidth(ui_custom_host(self), NULL);
    int32_t H = View_getHeight(ui_custom_host(self), NULL);
    if ((H <= 0)) {
        return;
    }
    float s = (H / 320.0f);
    int32_t dw = lround((x->w * s));
    int32_t dh = lround((x->h * s));
    Rect_set(self->dst, ((W - dw) / 2), ((H - dh) / 2), ((W + dw) / 2), ((H + dh) / 2));
    int64_t t = (SystemClock_uptimeMillis() - self->t0);
    if ((x->movie != NULL)) {
        {
        j2c_virt_setTime_1((void *)(x->movie), ((x->dur > 0) ? ((int32_t)((t % x->dur))) : 0));
        Canvas_save(c);
        Canvas_translate(c, self->dst->left, self->dst->top);
        Canvas_scale(c, (dw / ((float)(x->w))), (dh / ((float)(x->h))));
        J2C_TODO("metodo de objeto externo", "Movie.draw");
        Canvas_restore(c);
        J2C_TODO("metodo desconhecido", "postInvalidateOnAnimation");
        }
    } else {
        {
        int32_t i = 0;
        if (((J2C_ALEN(x->frames) > 1) && (x->total > 0))) {
            {
            int64_t tt = (t % x->total);
            while (((i < (J2C_ALEN(x->frames) - 1)) && (tt >= x->delays[i]))) {
                {
                (tt -= x->delays[i]);
                (i++);
                }
            }
            J2C_TODO("metodo desconhecido", "postInvalidateOnAnimation");
            }
        }
        Canvas_drawBitmapRect(c, x->frames[i], NULL, self->dst, self->paint);
        }
    }
}

void LoadingOverlay__clinit(void) {
    LoadingOverlay_UI = Handler_new(Looper_getMainLooper());
}

