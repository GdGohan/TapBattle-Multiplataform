/* Video.VideoBG(bgm): regra BGPV do Video.dac -> overlay da camada. */
void Video_VideoBG(const char * str, Context * context) {
    (void)context;
    TCB_video_triggerBG(str);
}
