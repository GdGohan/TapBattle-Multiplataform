void Chevron_onDraw(Chevron *self, Canvas * cv) {
    float w = View_getWidth(ui_custom_host(self), NULL);
    float h = View_getHeight(ui_custom_host(self), NULL);
    Bitmap * sprite = MenuSkin_bitmap((Context *)Utility_activ, "arrow_left");
    if ((sprite != NULL)) {
        {
        float sz = fminf(w, h);
        float sc = (sz / J2C_maxI(Bitmap_getWidth(sprite), Bitmap_getHeight(sprite)));
        Canvas_save(cv);
        Canvas_translate(cv, (w / 2.0f), (h / 2.0f));
        Canvas_scale(cv, (self->right ? (-sc) : sc), sc);
        Canvas_drawBitmap(cv, sprite, ((-Bitmap_getWidth(sprite)) / 2.0f), ((-Bitmap_getHeight(sprite)) / 2.0f), NULL);
        Canvas_restore(cv);
        return;
        }
    }
    float cx = (w / 2.0f);
    float cy = (h / 2.0f);
    float s = (fminf(w, h) * 0.26f);
    float dir = (self->right ? 1.0f : (-1.0f));
    for (int32_t k = (-1); (k <= 1); (k += 2)) {
        {
        float ox = (cx + ((k * s) * 0.55f));
        Path * p = Path_new();
        Path_moveTo(p, (ox - ((dir * s) * 0.5f)), (cy - (s * 1.2f)));
        Path_lineTo(p, (ox + ((dir * s) * 0.5f)), cy);
        Path_lineTo(p, (ox - ((dir * s) * 0.5f)), (cy + (s * 1.2f)));
        Canvas_drawPath(cv, p, self->glow);
        Canvas_drawPath(cv, p, self->core);
        }
    }
}
