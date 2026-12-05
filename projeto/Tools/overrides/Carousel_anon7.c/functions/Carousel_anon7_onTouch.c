/* GestureDetector.onFling: deslizar para os lados troca de cenario. */
bool Carousel_anon7_onTouch(Carousel_anon7 *self, View * v, MotionEvent * ev) {
    static float x0, y0;
    (void)v;
    int a = MotionEvent_getAction(ev);
    if (a == MotionEvent_ACTION_DOWN) { x0 = MotionEvent_getX(ev, 0); y0 = MotionEvent_getY(ev, 0); }
    else if (a == MotionEvent_ACTION_UP) {
        float dx = MotionEvent_getX(ev, 0) - x0, dy = MotionEvent_getY(ev, 0) - y0;
        if (fabsf(dx) > MenuKit_dp(self->j2c_outer->ctx, 60) && fabsf(dx) > fabsf(dy) * 1.5f) { Carousel_go(self->j2c_outer, dx < 0 ? 1 : -1); }
    }
    return true;
}
