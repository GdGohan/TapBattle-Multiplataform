/* Camera do aparelho no lugar do cenario da luta: tcb_camera.c. O 1o desenho do cenario em cada round mede iBackXSize, e o round so comeca depois disso. */
bool Stereo_coversBack(int32_t prio, int32_t acttype, int32_t flags) { return TCBManajer_iBackXSize != 0 && tcb_camera_covers(prio, acttype, flags); }
