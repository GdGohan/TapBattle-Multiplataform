/* Camera do aparelho no lugar do cenario da luta: tcb_camera.c. */
bool Stereo_coversBack(int32_t prio, int32_t acttype, int32_t flags) { return tcb_camera_covers(prio, acttype, flags); }
