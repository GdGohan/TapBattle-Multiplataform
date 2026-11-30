/* Video.VideoBGSE(bgm, se): regra BGPV+SEPV do Video.dac -> overlay da camada. */
void Video_VideoBGSE(const char * str, int32_t i, Context * context) {
    (void)context;
    TCB_video_triggerBGSE(str, i);
}
