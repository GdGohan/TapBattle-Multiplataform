/* j2c v4: Video */
#include "j2c_all.h"
/* video do Video.dac: player da camada (src/tcb_video.c) */
void TCB_video_triggerSE(int se);
void TCB_video_triggerBG(const char *bgm);
void TCB_video_triggerBGSE(const char *bgm, int se);

Context * Video_context;
bool Video_dialogshow;
bool Video_videoshow;
bool Video_pausegm;
bool Video_dialogisshow;
int32_t Video_REQUEST_PERMISSION;
J2CList * Video_imageBitmaps;
ImageView * Video_imageView;
int32_t Video_currentIndex;
int64_t Video_FRAME_DELAY;
void Video___init(Video *self) {
    if (!self) return;
}

Video *Video_new(void) {
    Video *self = (Video *)J2C_OBJECT_CALLOC(1, sizeof(Video));
    if (!self) return NULL;
    self->__cls = Video_CLSID;
    Video___init(self);
    return self;
}

/* parcial: 1 TODO */
void Video_onCreate(Video *self, Bundle * savedInstanceState) {
    J2C_TODO("super sem base traduzida");
}

/* Video.Video(se): regra SEPV do Video.dac -> overlay da camada (o VideoView do Android nao existe). */
/* Video.Video(se): regra SEPV do Video.dac -> overlay da camada (o VideoView do Android nao existe). */
/* Video.Video(se): regra SEPV do Video.dac -> overlay da camada (o VideoView do Android nao existe). */
void Video_Video(int32_t i, Context * context) {
    (void)context;
    TCB_video_triggerSE(i);
}

/* Video.VideoBG(bgm): regra BGPV do Video.dac -> overlay da camada. */
/* Video.VideoBG(bgm): regra BGPV do Video.dac -> overlay da camada. */
/* Video.VideoBG(bgm): regra BGPV do Video.dac -> overlay da camada. */
void Video_VideoBG(const char * str, Context * context) {
    (void)context;
    TCB_video_triggerBG(str);
}

/* completo: 0 TODO */
void Video_VideoTime(int32_t duration, Dialog * dialog) {
    ExecutorService * executor = Executors_newSingleThreadExecutor();
    Handler * handler = Handler_new(Looper_getMainLooper());
    ExecutorService_execute(executor, (Task)j2c_tramp_Task_run_0, (void *)(Video_anon3_new(dialog, duration, handler)));
}

/* completo: 0 TODO */
void Video_VideoTime2(int32_t duration, RelativeLayout * myLayout, VideoView * videoView) {
    ExecutorService * executor = Executors_newSingleThreadExecutor();
    Handler * handler = Handler_new(Looper_getMainLooper());
    ExecutorService_execute(executor, (Task)j2c_tramp_Task_run_0, (void *)(Video_anon4_new(duration, handler, myLayout, videoView)));
}

/* completo: 0 TODO */
void Video_VideoTimeFS(int32_t duration) {
    ExecutorService * executor = Executors_newSingleThreadExecutor();
    Handler * handler = Handler_new(Looper_getMainLooper());
    ExecutorService_execute(executor, (Task)j2c_tramp_Task_run_0, (void *)(Video_anon5_new(duration, handler)));
}

/* Video.VideoBGSE(bgm, se): regra BGPV+SEPV do Video.dac -> overlay da camada. */
/* Video.VideoBGSE(bgm, se): regra BGPV+SEPV do Video.dac -> overlay da camada. */
/* Video.VideoBGSE(bgm, se): regra BGPV+SEPV do Video.dac -> overlay da camada. */
void Video_VideoBGSE(const char * str, int32_t i, Context * context) {
    (void)context;
    TCB_video_triggerBGSE(str, i);
}

/* completo: 0 TODO */
void Video_loadImages(const char * n, Context * context) {
    if (Str_contains(n, ".mp4")) {
        {
        (n = Str_replace(n, ".mp4", ""));
        }
    }
    const char * folderPath = File_getAbsolutePath(AndroidData_getFile(context, n));
    File * folder = File_new(folderPath);
    if ((File_exists(folder) && File_isDirectory(folder))) {
        {
        File * * imageFiles = File_listFiles(folder);
        if ((imageFiles != NULL)) {
            {
            J2C_sortPtrs((void **)(imageFiles), (int32_t)J2C_ALEN(imageFiles), NULL, (void *)NULL, J2C_K_STR);
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(imageFiles); j2c_iNone++) {
                File * imageFile = imageFiles[j2c_iNone];
                {
                if ((File_isFile(imageFile) && (Str_endsWith(File_getName(imageFile), ".jpg") || Str_endsWith(File_getName(imageFile), ".png")))) {
                    {
                    Bitmap * bitmap = BitmapFactory_decodeFile(File_getAbsolutePath(imageFile), NULL);
                    if ((bitmap != NULL)) {
                        {
                        J2CList_add(Video_imageBitmaps, (void *)(bitmap));
                        }
                    }
                    }
                }
                }
            }
            if ((J2CList_size(Video_imageBitmaps) == 0)) {
                {
                Toast_show(Toast_makeText(context, "Nenhuma imagem encontrada!", 0));
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void Video_startFrameDisplay(RelativeLayout * myLayout2) {
    Handler * handler = Handler_new(NULL);
    Handler_postDelayed(handler, (Runnable)Video_anon7_run, Video_anon7_new(handler, myLayout2), (int64_t)(Video_FRAME_DELAY));
}

void Video__clinit(void) {
    Video_dialogshow = false;
    Video_videoshow = false;
    Video_pausegm = false;
    Video_dialogisshow = false;
    Video_REQUEST_PERMISSION = 1;
    Video_imageBitmaps = J2CList_new();
    Video_currentIndex = 0;
    Video_FRAME_DELAY = 100;
}

