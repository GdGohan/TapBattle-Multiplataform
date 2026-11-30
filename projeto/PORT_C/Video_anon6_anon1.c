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

/* parcial: 86 TODO */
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
                    const char * BGPV = J2C_TODO("String.replaceAll");
                    const char * SEPV = J2C_TODO("String.replaceAll");
                    if ((Str_eq(BGPV, self->j2c_outer->str) && Str_eq(SEPV, J2C_TODO("metodo de objeto sem tipo", "valueOf")))) {
                        {
                        (J2C_TODO("campo desconhecido", "dialogshow") = true);
                        if ((Str_contains(line, "VIDEO:") && Str_contains(line, "TIME:"))) {
                            {
                            const char * volatile videoName = "null";
                            if (((!Str_contains(line, "CPU:")) && (!Str_contains(line, "BACKNO:")))) {
                                {
                                (videoName = J2C_TODO("String.replaceAll"));
                                }
                            }
                            int32_t duration = ((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10))));
                            if ((Str_contains(line, "PLAYER:") && Str_contains(line, "CPU:"))) {
                                {
                                {
                                    J2CExFrame j2c_tf2;
                                    static const int32_t j2c_tc2[] = { J2C_EX_Exception };
                                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                                    if (setjmp(j2c_tf2.jb) == 0) {
                                        if ((TCBManajer_PlayerType[0] == ((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10)))))) {
                                            {
                                            if ((TCBManajer_PlayerType[1] == ((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10)))))) {
                                                {
                                                if ((TCBManajer_iBackNo == ((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10)))))) {
                                                    {
                                                    (videoName = J2C_TODO("String.replaceAll"));
                                                    }
                                                } else if ((((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10)))) == (-1))) {
                                                    {
                                                    (videoName = J2C_TODO("String.replaceAll"));
                                                    }
                                                }
                                                }
                                            }
                                            }
                                        } else if (((((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10)))) == (-1)) && (TCBManajer_iBackNo == ((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10))))))) {
                                            {
                                            (videoName = J2C_TODO("String.replaceAll"));
                                            }
                                        } else if (((((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10)))) == (-1)) && (((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10)))) == (-1)))) {
                                            {
                                            (videoName = J2C_TODO("String.replaceAll"));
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
                                View_setLayoutParams(myLayout, J2C_TODO("new de classe externa", "LayoutParams"));
                                LayoutParams * layoutParams = J2C_TODO("new de classe externa", "LayoutParams");
                                LayoutParams_addRule(layoutParams, RelativeLayout_ALIGN_PARENT_TOP, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_ALIGN_PARENT_BOTTOM, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_ALIGN_PARENT_LEFT, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_ALIGN_PARENT_RIGHT, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_CENTER_HORIZONTAL, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_CENTER_VERTICAL, NULL);
                                LayoutParams_addRule(layoutParams, RelativeLayout_CENTER_IN_PARENT, NULL);
                                if (Str_contains(line, "FRAMES")) {
                                    {
                                    (J2C_TODO("campo desconhecido", "imageView") = ImageView_new());
                                    J2C_TODO("metodo de objeto sem tipo", "setLayoutParams");
                                    J2C_TODO("metodo de objeto sem tipo", "setScaleType");
                                    (J2C_TODO("campo desconhecido", "FRAME_DELAY") = ((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10)))));
                                    RelativeLayout * myLayout2 = RelativeLayout_new();
                                    LayoutParams * layoutParams2 = J2C_TODO("new de classe externa", "LayoutParams");
                                    LayoutParams_addRule(layoutParams2, RelativeLayout_BELOW, J2C_TODO("metodo inexistente", "AndroidGLView.getId"));
                                    View_setLayoutParams(myLayout2, layoutParams2);
                                    ViewGroup_addView(myLayout2, J2C_TODO("campo desconhecido", "imageView"), layoutParams2);
                                    Video_loadImages(videoName, ((Activity *)(self->j2c_outer->context)));
                                    Video_startFrameDisplay(myLayout2);
                                    J2C_ex_pop(&j2c_tf1);
                                    return;
                                    }
                                } else {
                                    {
                                    }
                                }
                                VideoView * videoView = J2C_TODO("new de classe externa", "VideoView");
                                J2C_TODO("metodo de objeto externo", "VideoView.setLayoutParams");
                                ViewGroup_addView(myLayout, videoView, layoutParams);
                                J2C_TODO("metodo de objeto externo", "VideoView.setVideoPath");
                                J2C_TODO("metodo de objeto externo", "VideoView.setOnPreparedListener");
                                if (Str_contains(line, "PAUSE:")) {
                                    {
                                    const char * pause = J2C_TODO("String.replaceAll");
                                    if (Str_eq(pause, J2C_TODO("metodo de objeto sem tipo", "valueOf"))) {
                                        {
                                        ((Activity *)(self->j2c_outer->context));
                                        ((Activity *)(self->j2c_outer->context));
                                        ((Activity *)(self->j2c_outer->context));
                                        Video_VideoTime2(duration, myLayout, videoView);
                                        (J2C_TODO("campo desconhecido", "dialogisshow") = false);
                                        }
                                    }
                                    }
                                }
                                if (Str_contains(line, "PAUSE:")) {
                                    {
                                    const char * pause = J2C_TODO("String.replaceAll");
                                    if (Str_eq(pause, J2C_TODO("metodo de objeto sem tipo", "valueOf"))) {
                                        {
                                        Dialog * dialog = Dialog_newTheme(self->j2c_outer->context, J2C_TODO("campo de objeto sem tipo", "Theme_Black_NoTitleBar_Fullscreen"));
                                        Dialog_setContentView(dialog, myLayout);
                                        Dialog_setCancelable(dialog, false);
                                        Dialog_show(dialog);
                                        (J2C_TODO("campo desconhecido", "dialogisshow") = true);
                                        Video_VideoTime(duration, dialog);
                                        }
                                    }
                                    }
                                }
                                if (Str_contains(line, "PAUSE:")) {
                                    {
                                    const char * pause = J2C_TODO("String.replaceAll");
                                    if (Str_eq(pause, J2C_TODO("metodo de objeto sem tipo", "valueOf"))) {
                                        {
                                        if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") >= 28)) {
                                            {
                                            ((Activity *)(self->j2c_outer->context));
                                            LayoutParams * layoutParams2 = ((Activity *)(self->j2c_outer->context));
                                            (J2C_TODO("campo de objeto externo", "LayoutParams.layoutInDisplayCutoutMode") = J2C_TODO("campo de objeto sem tipo", "LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES"));
                                            ((Activity *)(self->j2c_outer->context));
                                            }
                                        }
                                        ((Activity *)(self->j2c_outer->context));
                                        ((Activity *)(self->j2c_outer->context));
                                        ((Activity *)(self->j2c_outer->context));
                                        Video_VideoTime2(duration, myLayout, videoView);
                                        (J2C_TODO("campo desconhecido", "dialogisshow") = false);
                                        J2C_TODO("metodo de objeto externo", "VideoView.setOnTouchListener");
                                        }
                                    }
                                    }
                                }
                                if (Str_contains(line, "PAUSE:")) {
                                    {
                                    const char * pause = J2C_TODO("String.replaceAll");
                                    if (Str_eq(pause, J2C_TODO("metodo de objeto sem tipo", "valueOf"))) {
                                        {
                                        Dialog * dialog = Dialog_newTheme(self->j2c_outer->context, J2C_TODO("campo de objeto sem tipo", "Theme_Black_NoTitleBar_Fullscreen"));
                                        Dialog_setContentView(dialog, myLayout);
                                        Dialog_setCancelable(dialog, false);
                                        Dialog_show(dialog);
                                        J2C_TODO("metodo de objeto sem tipo", "setLayout");
                                        LayoutParams * dialogp = ((Activity *)(self->j2c_outer->context));
                                        (J2C_TODO("campo de objeto externo", "LayoutParams.layoutInDisplayCutoutMode") = J2C_TODO("campo de objeto sem tipo", "LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES"));
                                        J2C_TODO("metodo de objeto sem tipo", "setAttributes");
                                        J2C_TODO("metodo de objeto externo", "VideoView.setSystemUiVisibility");
                                        (J2C_TODO("campo desconhecido", "dialogisshow") = true);
                                        View_setOnClickListener(myLayout, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(Video_anon6_anon1_anon3_new(self, dialog)));
                                        Video_VideoTime(duration, dialog);
                                        }
                                    }
                                    }
                                }
                                J2C_TODO("metodo de objeto externo", "VideoView.setOnCompletionListener");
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

