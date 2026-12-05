/* extends TextView: no port e um TextView de verdade, com contorno feito pelo toolkit. O objeto gerado era menor que um View e o
 * setText seguinte escrevia fora dele (corrompia o heap ao abrir os menus do MenuKit). */
OutlineText *OutlineText_new(Context * c) {
    View * t = TextView_new("");
    TextView_setOutline(t, MenuKit_dp(c, 1.4f), 0xFF0A1A2A);
    return (OutlineText *)t;
}
