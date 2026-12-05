/* Stereo.layer(prio): profundidade e "mundo" dos proximos desenhos (gles_stereo.c). O lote pendente do Graphics2D sai antes. */
void Stereo_layer(int32_t prio) {
    if (!gles_stereo_active()) return;
    float d = gles_stereo_depth_for_prio(prio);
    bool world = tcb_anchor_world(prio);
    if (d == gles_stereo_depth() && world == gles_stereo_world()) return;
    GlobalWork *gw = Utility_GetGlobalWork();
    if (gw) Graphics2D_flash(Graphics2D_getInstance(), gw->gl);
    gles_stereo_set_depth(d);
    gles_stereo_set_world(world);
}
