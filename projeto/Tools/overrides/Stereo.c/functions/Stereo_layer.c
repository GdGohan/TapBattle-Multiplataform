/* Stereo.layer(prio): profundidade dos proximos desenhos (gles_stereo.c). O lote pendente do Graphics2D sai antes, na profundidade dele. */
void Stereo_layer(int32_t prio) {
    if (!gles_stereo_active()) return;
    float d = gles_stereo_depth_for_prio(prio);
    if (d == gles_stereo_depth()) return;
    GlobalWork *gw = Utility_GetGlobalWork();
    if (gw) Graphics2D_flash(Graphics2D_getInstance(), gw->gl);
    gles_stereo_set_depth(d);
}
