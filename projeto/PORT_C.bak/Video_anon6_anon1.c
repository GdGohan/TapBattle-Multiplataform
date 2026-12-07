/* j2c v4: Video_anon6_anon1 */
#include "j2c_all.h"

void Video_anon6_anon1___init(Video_anon6_anon1 *self) {
    if (!self) return;
}

Video_anon6_anon1 *Video_anon6_anon1_new(Video_anon6 *j2c_outer) {
    Video_anon6_anon1 *self = (Video_anon6_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon6_anon1));
    if (!self) return NULL;
    self->__cls = Video_anon6_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    Video_anon6_anon1___init(self);
    return self;
}

/* parcial: 23 TODO */
void Video_anon6_anon1_run(Video_anon6_anon1 *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * filePath = File_getAbsolutePath(AndroidData_getFile(self->j2c_outer->context, "Config/Video.dac"));
            const char * Path = File_getAbsolutePath(AndroidData_getFile(self->j2c_outer->context, ""));
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(filePath));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if ((Str_startsWith(line, "BGPV:") && Str_contains(line, "SEPV:"))) {
                    {
                    const char * BGPV = Str_replaceAll(Str_trim(Str_split(Str_split(line, "BGPV:")[1], "SEPV:")[0]), "\\s+", "");
                    const char * SEPV = Str_replaceAll(Str_trim(Str_split(Str_split(line, "SEPV:")[1], "PLAYER:")[0]), "\\s+", "");
                    if ((Str_eq(BGPV, self->j2c_outer->str) && Str_eq(SEPV, Str_valueOfI(self->j2c_outer->i)))) {
                        {
                        (Video_dialogshow = true);
                        if ((Str_contains(line, "VIDEO:") && Str_contains(line, "TIME:"))) {
                            {
                            const char * volatile videoName = "null";
                            if (((!Str_contains(line, "CPU:")) && (!Str_contains(line, "BACKNO:")))) {
                                {
                                (videoName = Str_replaceAll(Str_trim(Str_split(Str_split(line, "VIDEO:")[1], "TIME:")[0]), "\\s+", ""));
                                }
                            }
                            int32_t duration = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "TIME:")[1], "PAUSE:")[0]), "\\s+", "")), (int32_t)(10))));
                            if ((Str_contains(line, "PLAYER:") && Str_contains(line, "CPU:"))) {
                                {
                                {
                                    J2CExFrame j2c_tf2;
                                    static const int32_t j2c_tc2[] = { J2C_EX_Exception };
                                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                                    if (setjmp(j2c_tf2.jb) == 0) {
                                        if ((TCBManajer_PlayerType[0] == ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "PLAYER:")[1], "CPU:")[0]), "\\s+", "")), (int32_t)(10)))))) {
                                            {
                                            if ((TCBManajer_PlayerType[1] == ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "CPU:")[1], "BACKNO")[0]), "\\s+", "")), (int32_t)(10)))))) {
                                                {
                                                if ((TCBManajer_iBackNo == ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "BACKNO:")[1], "VIDEO:")[0]), "\\s+", "")), (int32_t)(10)))))) {
                                                    {
                                                    (videoName = Str_replaceAll(Str_trim(Str_split(Str_split(line, "VIDEO:")[1], "TIME:")[0]), "\\s+", ""));
                                                    }
                                                } else if ((((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "BACKNO:")[1], "VIDEO:")[0]), "\\s+", "")), (int32_t)(10)))) == (-1))) {
                                                    {
                                                    (videoName = Str_replaceAll(Str_trim(Str_split(Str_split(line, "VIDEO:")[1], "TIME:")[0]), "\\s+", ""));
                                                    }
                                                }
                                                }
                                            }
                                            }
                                        } else if (((((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "PLAYER:")[1], "CPU:")[0]), "\\s+", "")), (int32_t)(10)))) == (-1)) && (TCBManajer_iBackNo == ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "BACKNO:")[1], "VIDEO:")[0]), "\\s+", "")), (int32_t)(10))))))) {
                                            {
                                            (videoName = Str_replaceAll(Str_trim(Str_split(Str_split(line, "VIDEO:")[1], "TIME:")[0]), "\\s+", ""));
                                            }
                                        } else if (((((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "PLAYER:")[1], "CPU:")[0]), "\\s+", "")), (int32_t)(10)))) == (-1)) && (((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "BACKNO:")[1], "VIDEO:")[0]), "\\s+", "")), (int32_t)(10)))) == (-1)))) {
                                            {
                                            (videoName = Str_replaceAll(Str_trim(Str_split(Str_split(line, "VIDEO:")[1], "TIME:")[0]), "\\s+", ""));
                                            }
                                        }
                                        J2C_ex_pop(&j2c_tf2);
                                    } else {
                                        void *j2c_te2 = j2c_tf2.exc;
                                        if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                                            void * e = j2c_te2;
                                            (void)e;
                                        }
                                    }
                                }
                                }
                            }
                            if (File_exists(File_new(J2C_concat(Path, videoName)))) {
                                {
                                RelativeLayout * myLayout = RelativeLayout_new();
                                View_setLayoutParams(myLayout, LayoutParams_newA(-1, -1));
                                LayoutParams * layoutParams = LayoutParams_newA(-1, -1);
                                LayoutParams_addRule(layoutParams, RelativeLayout_ALIGN_PARENT_TOP, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_ALIGN_PARENT_BOTTOM, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_ALIGN_PARENT_LEFT, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_ALIGN_PARENT_RIGHT, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_CENTER_HORIZONTAL, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_CENTER_VERTICAL, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_CENTER_IN_PARENT, NULL);
                                if (Str_contains(line, "FRAMES")) {
                                    {
                                    (Video_imageView = ImageView_new());
                                    View_setLayoutParams(Video_imageView, LayoutParams_newA(-1, -1));
                                    ImageView_setScaleType(Video_imageView, 1);
                                    (Video_FRAME_DELAY = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "FRAMES:")[1], "F")[0]), "\\s+", "")), (int32_t)(10)))));
                                    RelativeLayout * myLayout2 = RelativeLayout_new();
                                    LayoutParams * layoutParams2 = LayoutParams_newA(-1, -1);
                                    LayoutParams_addRule(layoutParams2, RelativeLayout_BELOW, J2C_TODO("metodo inexistente", "AndroidGLView.getId"));
                                    View_setLayoutParams(myLayout2, layoutParams2);
                                    ViewGroup_addView(myLayout2, Video_imageView, layoutParams2);
                                    Video_loadImages(videoName, ((Activity *)(self->j2c_outer->context)));
                                    Video_startFrameDisplay(myLayout2);
                                    J2C_ex_pop(&j2c_tf1);
                                    return;
                                    }
                                } else {
                                    {
                                    }
                                }
                                VideoView * videoView = VideoView_new();
                                View_setLayoutParams(videoView, LayoutParams_newA(-1, -1));
                                ViewGroup_addView(myLayout, videoView, layoutParams);
                                VideoView_setVideoPath(videoView, J2C_concat(Path, videoName));
                                VideoView_setOnPreparedListener(videoView, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onPrepared_1, (void *)(Video_anon6_anon1_anon1_new(self, videoView)));
                                if (Str_contains(line, "PAUSE:")) {
                                    {
                                    const char * pause = Str_replaceAll(Str_trim(Str_split(Str_split(line, "PAUSE:")[1], "STOPBGM:")[0]), "\\s+", "");
                                    if (Str_eq(pause, Str_valueOfI(0))) {
                                        {
                                        J2C_TODO("metodo de objeto sem tipo", "addFlags");
                                        J2C_TODO("metodo de objeto externo", "Activity.addContentView");
                                        J2C_TODO("metodo de objeto sem tipo", "setSystemUiVisibility");
                                        Video_VideoTime2(duration, myLayout, videoView);
                                        (Video_dialogisshow = false);
                                        }
                                    }
                                    }
                                }
                                if (Str_contains(line, "PAUSE:")) {
                                    {
                                    const char * pause = Str_replaceAll(Str_trim(Str_split(Str_split(line, "PAUSE:")[1], "STOPBGM:")[0]), "\\s+", "");
                                    if (Str_eq(pause, Str_valueOfI(1))) {
                                        {
                                        Dialog * dialog = Dialog_newTheme(self->j2c_outer->context, 0);
                                        Dialog_setContentView(dialog, myLayout);
                                        Dialog_setCancelable(dialog, false);
                                        Dialog_show(dialog);
                                        (Video_dialogisshow = true);
                                        Video_VideoTime(duration, dialog);
                                        }
                                    }
                                    }
                                }
                                if (Str_contains(line, "PAUSE:")) {
                                    {
                                    const char * pause = Str_replaceAll(Str_trim(Str_split(Str_split(line, "PAUSE:")[1], "STOPBGM:")[0]), "\\s+", "");
                                    if (Str_eq(pause, Str_valueOfI(2))) {
                                        {
                                        if ((30 >= 28)) {
                                            {
                                            J2C_TODO("metodo de objeto sem tipo", "setFlags");
                                            LayoutParams * layoutParams2 = J2C_TODO("metodo de objeto sem tipo", "getAttributes");
                                            (layoutParams2->layoutInDisplayCutoutMode = 1);
                                            J2C_TODO("metodo de objeto sem tipo", "setAttributes");
                                            }
                                        }
                                        J2C_TODO("metodo de objeto sem tipo", "addFlags");
                                        J2C_TODO("metodo de objeto externo", "Activity.addContentView");
                                        J2C_TODO("metodo de objeto sem tipo", "setSystemUiVisibility");
                                        Video_VideoTime2(duration, myLayout, videoView);
                                        (Video_dialogisshow = false);
                                        View_setOnTouchListener(videoView, (OnViewTouchCb)j2c_tramp_OnViewTouchCb_onTouch_2, (void *)(Video_anon6_anon1_anon2_new(self, myLayout, videoView)));
                                        }
                                    }
                                    }
                                }
                                if (Str_contains(line, "PAUSE:")) {
                                    {
                                    const char * pause = Str_replaceAll(Str_trim(Str_split(Str_split(line, "PAUSE:")[1], "STOPBGM:")[0]), "\\s+", "");
                                    if (Str_eq(pause, Str_valueOfI(3))) {
                                        {
                                        Dialog * dialog = Dialog_newTheme(self->j2c_outer->context, 0);
                                        Dialog_setContentView(dialog, myLayout);
                                        Dialog_setCancelable(dialog, false);
                                        Dialog_show(dialog);
                                        Window_setLayout(Dialog_getWindow(dialog), -1, -1);
                                        LayoutParams * dialogp = J2C_TODO("metodo de objeto sem tipo", "getAttributes");
                                        (dialogp->layoutInDisplayCutoutMode = 1);
                                        Window_setAttributes(Dialog_getWindow(dialog), dialogp);
                                        View_setSystemUiVisibility(videoView, ((((((256 | 256) | 512) | 1024) | 2) | 4) | 4096));
                                        (Video_dialogisshow = true);
                                        View_setOnClickListener(myLayout, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(Video_anon6_anon1_anon3_new(self, dialog)));
                                        Video_VideoTime(duration, dialog);
                                        }
                                    }
                                    }
                                }
                                VideoView_setOnCompletionListener(videoView, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onCompletion_1, (void *)(Video_anon6_anon1_anon4_new(self, myLayout)));
                                }
                            }
                            }
                        }
                        }
                    }
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

