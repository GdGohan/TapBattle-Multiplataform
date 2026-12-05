/* Stereo.screen(): proximos desenhos no plano da tela. */
void Stereo_screen(void) {
    if (!gles_stereo_active() || (gles_stereo_depth() == 0.f && !gles_stereo_world())) return;
    GlobalWork *gw = Utility_GetGlobalWork();
    if (gw) Graphics2D_flash(Graphics2D_getInstance(), gw->gl);
    gles_stereo_set_depth(0.f);
    gles_stereo_set_world(false);
}
