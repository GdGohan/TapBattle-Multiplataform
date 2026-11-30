/* Video.Video(se): regra SEPV do Video.dac -> overlay da camada (o VideoView do Android nao existe). */
void Video_Video(int32_t i, Context * context) {
    (void)context;
    TCB_video_triggerSE(i);
}
