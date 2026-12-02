/* FxView (View propria com onDraw: gradiente animado + grade + vinheta) nao existe no toolkit de UI: um View comum com o mesmo gradiente verde.
 * O retorno e o proprio View (callers so guardam/usam como View). */
FxView * MenuKit_addFx__1(Context * c, FrameLayout * root, bool solid) {
    (void)c; (void)solid;
    View * fx = View_new();
    Drawable * g = GradientDrawable_new();
    GradientDrawable_setColor(g, 0xFF0C8F0C);
    View_setBackground(fx, g);
    ViewGroup_addView(root, fx, LayoutParams_newA(-1, -1));
    return (FxView *)fx;
}
