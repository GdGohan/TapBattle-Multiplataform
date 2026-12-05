/* Barrinhas da previa. O quadro avanca quando a tela e redesenhada (barra de progresso). */
void EqView_onDraw(EqView *self, Canvas * cv) {
    static const float phase[5] = { 0.0f, 1.3f, 2.1f, 0.7f, 1.8f }, rate[5] = { 7.0f, 9.0f, 6.0f, 8.5f, 7.5f };
    float w = View_getWidth(ui_custom_host(self), NULL), h = View_getHeight(ui_custom_host(self), NULL), bw = w / 9.0f;
    float t = (float)(SystemClock_uptimeMillis() % 100000) / 1000.0f;
    for (int i = 0; i < 5; i++) {
        float v = 0.3f + 0.7f * fabsf(sinf(t * rate[i] + phase[i]));
        Canvas_drawRect(cv, i * bw * 2, h * (1.0f - v), i * bw * 2 + bw, h, self->paint);
    }
}
