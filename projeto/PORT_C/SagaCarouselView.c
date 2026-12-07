/* j2c v4: SagaCarouselView */
#include "j2c_all.h"

void SagaCarouselView___init(SagaCarouselView *self, Context * c) {
    if (!self) return;
    0;
    J2C_TODO("metodo desconhecido", "setChildrenDrawingOrderEnabled");
    J2C_TODO("metodo desconhecido", "setClipChildren");
    J2C_TODO("metodo desconhecido", "setClipToPadding");
    J2C_TODO("metodo desconhecido", "setClipToOutline");
}

SagaCarouselView *SagaCarouselView_new(Context * c) {
    SagaCarouselView *self = (SagaCarouselView *)J2C_OBJECT_CALLOC(1, sizeof(SagaCarouselView));
    if (!self) return NULL;
    self->__cls = SagaCarouselView_CLSID;
    self->offset = 0;
    SagaCarouselView___init(self, c);
    return self;
}

/* completo: 0 TODO */
int32_t SagaCarouselView_getChildDrawingOrder(SagaCarouselView *self, int32_t childCount, int32_t i) {
    if ((childCount == 0)) {
        return i;
    }
    void * * order = J2C_NEWARR(void *, childCount);
    for (int32_t j = 0; (j < childCount); (j++)) {
        {
        (order[j] = j);
        }
    }
    J2C_sortPtrs((void **)(order), (int32_t)J2C_ALEN(order), (J2CCmpFn)SagaCarouselView_anon1_compare, (void *)SagaCarouselView_anon1_new(self, childCount), J2C_K_INT);
    return order[i];
}

/* completo: 0 TODO */
void SagaCarouselView_setOnSagaClickListener(SagaCarouselView *self, OnSagaClickListener * l) {
    (self->sagaListener = l);
}

/* completo: 0 TODO */
void SagaCarouselView_setOnEpisodeClickListener(SagaCarouselView *self, OnEpisodeClickListener * l) {
    (self->episodeListener = l);
}

/* parcial: 2 TODO */
void SagaCarouselView_setSagas(SagaCarouselView *self, J2CList * sagas) {
    (self->sagas = sagas);
    J2C_TODO("metodo desconhecido", "removeAllViews");
    (self->offset = 0);
    for (int32_t i = 0; (i < J2CList_size(sagas)); (i++)) {
        {
        Saga * saga = ((Saga *)(J2CList_get(sagas, i)));
        FrameLayout * container = FrameLayout_new();
        LayoutParams * lp = LayoutParams_newA(SagaCarouselView_dp(self, 220), SagaCarouselView_dp(self, 220));
        (lp->gravity = Gravity_CENTER);
        View_setLayoutParams(container, lp);
        ImageView * iv = ImageView_new();
        ImageView_setImageBitmap(iv, SagaCarouselView_load(self, saga->image));
        ImageView_setScaleType(iv, 1);
        View_setLayoutParams(iv, LayoutParams_newA(-1, -1));
        TextView * tv = TextView_new(Utility_activ);
        TextView_setText(tv, saga->name);
        TextView_setTextColor(tv, 4294967295);
        TextView_setTextSize(tv, 18);
        TextView_setGravity(tv, Gravity_CENTER);
        TextView_setShadowLayer(tv, 8.0f, 0.0f, 0.0f, 4278190080);
        View_setLayoutParams(tv, LayoutParams_newA(-1, -1));
        ViewGroup_addView(container, iv, NULL);
        ViewGroup_addView(container, tv, NULL);
        View_setOnClickListener(container, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(SagaCarouselView_anon2_new(self, sagas)));
        J2C_TODO("metodo desconhecido", "addView");
        }
    }
}

/* parcial: 2 TODO */
void SagaCarouselView_setEpisodes(SagaCarouselView *self, J2CList * episodes) {
    (self->episodes = episodes);
    J2C_TODO("metodo desconhecido", "removeAllViews");
    (self->offset = 0);
    for (int32_t i = 0; (i < J2CList_size(episodes)); (i++)) {
        {
        Episode * ep = ((Episode *)(J2CList_get(episodes, i)));
        FrameLayout * container = FrameLayout_new();
        LayoutParams * lp = LayoutParams_newA(SagaCarouselView_dp(self, 220), SagaCarouselView_dp(self, 220));
        (lp->gravity = Gravity_CENTER);
        View_setLayoutParams(container, lp);
        ImageView * iv = ImageView_new();
        ImageView_setImageBitmap(iv, SagaCarouselView_load(self, ep->image));
        ImageView_setScaleType(iv, 1);
        View_setLayoutParams(iv, LayoutParams_newA(-1, -1));
        TextView * tv = TextView_new(Utility_activ);
        TextView_setText(tv, ep->name);
        TextView_setTextColor(tv, 4294967295);
        TextView_setTextSize(tv, 18);
        TextView_setGravity(tv, Gravity_CENTER);
        TextView_setShadowLayer(tv, 8.0f, 0.0f, 0.0f, 4278190080);
        View_setLayoutParams(tv, LayoutParams_newA(-1, -1));
        ViewGroup_addView(container, iv, NULL);
        ViewGroup_addView(container, tv, NULL);
        View_setOnClickListener(container, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(SagaCarouselView_anon3_new(self, episodes)));
        J2C_TODO("metodo desconhecido", "addView");
        }
    }
}

/* parcial: 9 TODO */
void SagaCarouselView_dispatchDraw(SagaCarouselView *self, Canvas * canvas) {
    float centerX = (J2C_TODO("metodo desconhecido", "getWidth") / 2.0f);
    float centerY = (J2C_TODO("metodo desconhecido", "getHeight") / 2.0f);
    float radius = fminf(SagaCarouselView_dp(self, 250), (J2C_TODO("metodo desconhecido", "getWidth") * 0.34f));
    int32_t count = J2C_TODO("metodo desconhecido", "getChildCount");
    if ((count == 0)) {
        return;
    }
    for (int32_t i = 0; (i < count); (i++)) {
        {
        View * v = J2C_TODO("metodo desconhecido", "getChildAt");
        float angle = ((360.0f / count) * (i - self->offset));
        double rad = ((angle) * 0.017453292519943295);
        float x = ((float)((sinf(rad) * radius)));
        float y = ((float)(((cosf(rad) * radius) * 0.3f)));
        float diff = (i - self->offset);
        (diff = fmod((diff + count), count));
        if ((diff > (count / 2.0f))) {
            (diff -= count);
        }
        float distanceFromCenter = fabsf(diff);
        float scale = (1.2f - (distanceFromCenter * 0.3f));
        if ((scale < 0.6f)) {
            (scale = 0.6f);
        }
        float alpha = (1.0f - (distanceFromCenter * 0.3f));
        if ((alpha < 0.3f)) {
            (alpha = 0.3f);
        }
        View_setRotationY(v, ((i - self->offset) * 30.0f));
        J2C_TODO("API externa sem esse metodo", "View.setCameraDistance");
        View_setX(v, ((centerX + x) - (View_getMeasuredWidth(v) / 2.0f)));
        View_setY(v, ((centerY - y) - (J2C_TODO("API externa sem esse metodo", "View.getMeasuredHeight") / 2.0f)));
        View_setPivotX(v, (View_getMeasuredWidth(v) / 2.0f));
        View_setPivotY(v, (J2C_TODO("API externa sem esse metodo", "View.getMeasuredHeight") / 2.0f));
        View_setScaleX(v, scale);
        View_setScaleY(v, scale);
        View_setAlpha(v, alpha);
        }
    }
    J2C_TODO("super sem base traduzida");
}

/* parcial: 3 TODO */
bool SagaCarouselView_onTouchEvent(SagaCarouselView *self, MotionEvent * event) {
    switch (MotionEvent_getAction(event)) {
    case 0:
        (self->lastX = MotionEvent_getX(event, NULL));
        return true;
    case 2:
        ;
        float dx = (MotionEvent_getX(event, NULL) - self->lastX);
        (self->offset -= (dx / 300.0f));
        (self->lastX = MotionEvent_getX(event, NULL));
        J2C_TODO("metodo desconhecido", "invalidate");
        int32_t count = J2C_TODO("metodo desconhecido", "getChildCount");
        if ((count > 0)) {
            {
            (self->offset = fmod((fmod(self->offset, count) + count), count));
            }
        }
        return true;
    case 1:
    case 3:
        SagaCarouselView_snapToNearest(self);
        return true;
    }
    return J2C_TODO("super sem base traduzida");
}

/* parcial: 2 TODO */
void SagaCarouselView_snapToNearest(SagaCarouselView *self) {
    int32_t count = J2C_TODO("metodo desconhecido", "getChildCount");
    if ((count == 0)) {
        return;
    }
    float nearest = lround(self->offset);
    (self->offset = nearest);
    J2C_TODO("metodo desconhecido", "invalidate");
}

/* completo: 0 TODO */
Bitmap * SagaCarouselView_load(SagaCarouselView *self, const char * p) {
    if (((p == NULL) || Str_isEmpty(p))) {
        return NULL;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    InputStream * is = Utility_getFileIn__0(J2C_concat("Config/", p));
    return BitmapFactory_decodeStream(is, NULL);
}

/* parcial: 1 TODO */
int32_t SagaCarouselView_dp(SagaCarouselView *self, int32_t v) {
    return ((int32_t)((v * ap_displayMetrics()->density)));
}

