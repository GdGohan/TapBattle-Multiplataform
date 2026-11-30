/* j2c v4: StoryMode */
#include "j2c_all.h"

J2CMap * StoryMode_storyMap;
int32_t StoryMode_currentChar;
int32_t StoryMode_currentIndex;
int32_t StoryMode_currentDialog;
int32_t StoryMode_currentDialogLimit;
Saga * StoryMode_selSaga;
Episode * StoryMode_selEp;
bool StoryMode_epiloguePending;
bool StoryMode_cancelled;
bool StoryMode_inEpisodeMenu;
int32_t StoryMode_menuDifficulty;
int32_t StoryMode_w;
int32_t StoryMode_h;
bool StoryMode_nonBlockingTrigger;
ImageView * StoryMode_imageView;
VideoView * StoryMode_videoView;
ImageView * StoryMode_dialogImage;
TextView * StoryMode_dialogText;
FrameLayout * StoryMode_dialogContainer;
bool StoryMode_isVisible;
MediaPlayer * StoryMode_audio;
bool StoryMode_pauseGame;
Dialog * StoryMode_storyDialog;
ImageView * StoryMode_charFrameImage;
ImageView * StoryMode_charFrameImage2;
int32_t StoryMode_charId;
int32_t StoryMode_iStagePoint;
int32_t StoryMode_iStageMax;
int32_t StoryMode_boss;
SagaCarouselView * StoryMode_carouselView;
int32_t StoryMode_storyStart;
int32_t StoryMode_storyEnd;
bool StoryMode_newMenu;
Saga * StoryMode_currentSaga;
Episode * StoryMode_currentEp;
int32_t StoryMode_battleLimit;
int32_t StoryMode_savedIndex;
int32_t StoryMode_savedDialog;
int32_t StoryMode_savedLimit;
bool StoryMode_savedEpilogue;
Handler * StoryMode_triggerHandler;
Runnable * StoryMode_triggerRunnable;
Handler * StoryMode_animHandler;
J2CMap * StoryMode_animators;
void StoryMode___init(StoryMode *self) {
    if (!self) return;
}

StoryMode *StoryMode_new(void) {
    StoryMode *self = (StoryMode *)J2C_OBJECT_CALLOC(1, sizeof(StoryMode));
    if (!self) return NULL;
    self->__cls = StoryMode_CLSID;
    StoryMode___init(self);
    return self;
}

/* parcial: 1 TODO */
void StoryMode_loadScript(int32_t i, int32_t difficulty) {
    Saga * keepSaga = StoryMode_currentSaga;
    Episode * keepEp = StoryMode_currentEp;
    StoryMode_reset();
    (StoryMode_currentSaga = keepSaga);
    (StoryMode_currentEp = keepEp);
    (StoryMode_charId = i);
    if ((StoryMode_audio != NULL)) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                MediaPlayer_release(StoryMode_audio);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                }
            }
        }
        }
    }
    (StoryMode_audio = MediaPlayer_new());
    J2CMap_clear(StoryMode_storyMap);
    {
        J2CExFrame j2c_tf2;
        static const int32_t j2c_tc2[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
        if (setjmp(j2c_tf2.jb) == 0) {
            InputStream * is = Utility_getFileIn__0("Config/StoryMode.ini");
            BufferedReader * br = BufferedReader_new(J2C_TODO("new de classe externa", "InputStreamReader"));
            const char * volatile line = NULL;
            StoryCharacter * volatile currentCharacter = NULL;
            StoryFrame * volatile currentFrame = NULL;
            bool volatile check = false;
            bool volatile inCharSection = false;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                (line = Str_trim(line));
                if (((Str_len(line) == 0) || Str_startsWith(line, ";"))) {
                    continue;
                }
                const char * * difficultyStr = J2C_ARRLIT(const char *, 4, "Easy", "Normal", "Hard", "Generic");
                if ((Str_startsWith(line, J2C_concat("[", difficultyStr[3])) || ((!check) && Str_startsWith(line, J2C_concat("[", difficultyStr[difficulty]))))) {
                    {
                    (check = true);
                    continue;
                    }
                }
                for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(difficultyStr); j2c_iNone++) {
                    const char * str = difficultyStr[j2c_iNone];
                    if ((Str_startsWith(line, J2C_concat("[", str)) && check)) {
                        (check = false);
                    }
                }
                if ((!check)) {
                    continue;
                }
                if (Str_startsWith(line, "[char")) {
                    {
                    const char * num = Str_sub2(line, 5, (Str_len(line) - 1));
                    int32_t charNum = ((int32_t)(J2C_parseIntRadix((const char *)(num), (int32_t)(10))));
                    (currentCharacter = StoryCharacter_new());
                    J2CMap_put(StoryMode_storyMap, ((const void *)(charNum)), (void *)(currentCharacter));
                    (currentFrame = NULL);
                    (inCharSection = true);
                    }
                } else if ((currentCharacter != NULL)) {
                    {
                    if (J2C_TODO("String.matches")) {
                        {
                        (currentFrame = StoryFrame_new());
                        J2CList_add(currentCharacter->frames, (void *)(currentFrame));
                        (inCharSection = false);
                        }
                    } else if (Str_startsWith(line, "[")) {
                        {
                        (inCharSection = false);
                        }
                    } else if ((Str_indexOfC(line, '=') != (-1))) {
                        {
                        int32_t separator = Str_indexOfC(line, '=');
                        if ((separator == (-1))) {
                            continue;
                        }
                        const char * key = Str_trim(Str_sub2(line, 0, separator));
                        const char * val = Str_trim(Str_sub(line, (separator + 1)));
                        if ((Str_isEmpty(key) || Str_isEmpty(val))) {
                            continue;
                        }
                        if ((currentFrame != NULL)) {
                            {
                            if (Str_eq(key, "frame")) {
                                (currentFrame->frame = J2C_strkeep(val));
                            } else if (Str_eq(key, "charframe")) {
                                (currentFrame->charframe = J2C_strkeep(val));
                            } else if (Str_eq(key, "dialog")) {
                                (currentFrame->dialog = J2C_strkeep(val));
                            } else if (Str_eq(key, "dialogImage")) {
                                (currentFrame->dialogImage = J2C_strkeep(val));
                            } else if (Str_eq(key, "music")) {
                                (currentFrame->music = J2C_strkeep(val));
                            } else if (Str_eq(key, "musicloop")) {
                                (currentFrame->musicloop = J2C_strkeep(val));
                            } else if (Str_eq(key, "charaudio")) {
                                (currentFrame->pa = J2C_strkeep(val));
                            } else if (Str_eq(key, "charaudioloop")) {
                                (currentFrame->paloop = J2C_strkeep(val));
                            } else if (Str_eq(key, "back")) {
                                (currentFrame->back = J2C_strkeep(val));
                            } else if (Str_eq(key, "player")) {
                                (currentFrame->player = J2C_strkeep(val));
                            } else if (Str_eq(key, "cpu")) {
                                (currentFrame->cpu = J2C_strkeep(val));
                            } else if (Str_eq(key, "trigger")) {
                                J2CList_add(currentFrame->triggers, (void *)(J2C_strkeep(val)));
                            } else if (Str_eq(key, "triggerpause")) {
                                (currentFrame->triggerp = Str_eq(val, "true"));
                            } else if (Str_eq(key, "duration")) {
                                (currentFrame->duration = StoryMode_parseIntSafe(val, 5));
                            } else if (Str_eq(key, "dialogs")) {
                                (currentFrame->dialogs = StoryMode_parseIntSafe(val, (-1)));
                            } else if (Str_eq(key, "rounds")) {
                                (currentFrame->rounds = StoryMode_parseIntSafe(val, (-1)));
                            } else if (Str_eq(key, "boss")) {
                                (currentFrame->boss = StoryMode_parseIntSafe(val, (-1)));
                            }
                            }
                        } else if (inCharSection) {
                            {
                            if (Str_eq(key, "dialogs")) {
                                (currentCharacter->dialogs = StoryMode_parseIntSafe(val, (-1)));
                            } else if (Str_eq(key, "fights")) {
                                (currentCharacter->fights = StoryMode_parseIntSafe(val, (-1)));
                            } else if (Str_eq(key, "rounds")) {
                                (currentCharacter->rounds = StoryMode_parseIntSafe(val, (-1)));
                            } else if (Str_eq(key, "boss")) {
                                (currentCharacter->boss = StoryMode_parseIntSafe(val, (-1)));
                            }
                            }
                        }
                        }
                    }
                    }
                }
                }
            }
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf2);
        } else {
            void *j2c_te2 = j2c_tf2.exc;
            if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                void * e = j2c_te2;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
    StoryMode_applySelection();
}

/* parcial: 9 TODO */
void StoryMode_applyTouchMode(Dialog * d, bool passThrough) {
    Window * w = J2C_TODO("API externa sem esse metodo", "Dialog.getWindow");
    if ((w == NULL)) {
        return;
    }
    int32_t f = ((intptr_t)(J2C_TODO("campo de objeto sem tipo", "FLAG_NOT_TOUCHABLE")) | (intptr_t)(J2C_TODO("campo de objeto sem tipo", "FLAG_NOT_FOCUSABLE")));
    if (passThrough) {
        J2C_TODO("metodo de objeto externo", "Window.addFlags");
    } else {
        J2C_TODO("metodo de objeto externo", "Window.clearFlags");
    }
}

/* completo: 0 TODO */
void StoryMode_showMenuSagas(int32_t charId, int32_t difficulty) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (StoryMode_currentChar = charId);
    (StoryMode_pauseGame = true);
    (StoryMode_cancelled = false);
    (StoryMode_inEpisodeMenu = false);
    (StoryMode_menuDifficulty = difficulty);
    ExecutorService * executor = Executors_newSingleThreadExecutor();
    Handler * handler = Handler_new(Looper_getMainLooper());
    ExecutorService_execute(executor, (Task)j2c_tramp_Task_run_0, (void *)(StoryMode_anon1_new(charId, difficulty, handler)));
}

/* completo: 0 TODO */
void StoryMode_showEpisodeMenu(Saga * saga, int32_t difficulty) {
    if ((saga == NULL)) {
        return;
    }
    (StoryMode_inEpisodeMenu = true);
    if ((saga->episodes != NULL)) {
        SagaCarouselView_setEpisodes(StoryMode_carouselView, saga->episodes);
    }
    (StoryMode_currentSaga = saga);
    (StoryMode_selSaga = saga);
    StoryMode_setMedia(StoryMode_imageView, J2C_concat("Config/", saga->bg), true);
    if (((saga->frame != NULL) && (!Str_isEmpty(saga->frame)))) {
        {
        StoryMode_setMedia(StoryMode_charFrameImage, J2C_concat("Config/", Str_trim(Str_split(saga->frame, "\\|")[0])), true);
        View_setVisibility(StoryMode_charFrameImage, 0);
        View_setVisibility(StoryMode_charFrameImage2, 0);
        }
    }
    TextView_setText(StoryMode_dialogText, ((saga->text != NULL) ? saga->text : ""));
    if (((saga->mouthpack != NULL) && (!Str_isEmpty(saga->mouthpack)))) {
        {
        TalkingTextPlayer_play(((saga->text != NULL) ? saga->text : ""), J2C_concat("Config/", saga->mouthpack));
        }
    }
    SagaCarouselView_setOnEpisodeClickListener(StoryMode_carouselView, StoryMode_anon2_new(difficulty));
}

/* completo: 0 TODO */
void StoryMode_onMenuBack(void) {
    if (StoryMode_inEpisodeMenu) {
        {
        (StoryMode_inEpisodeMenu = false);
        StoryMode_showMenuSagas(StoryMode_currentChar, StoryMode_menuDifficulty);
        }
    } else {
        {
        (StoryMode_cancelled = true);
        StoryMode_hideMenuSagas();
        }
    }
}

/* parcial: 1 TODO */
void StoryMode_installMenuBackHandler(Dialog * d) {
    Dialog_setCancelable(d, false);
    J2C_TODO("API externa sem esse metodo", "Dialog.setOnKeyListener");
}

/* parcial: 1 TODO */
void StoryMode_hideMenuSagas(void) {
    StoryMode_stopAllAnimations();
    StoryMode_stopAudio();
    (StoryMode_pauseGame = false);
    (StoryMode_isVisible = false);
    if (((StoryMode_storyDialog != NULL) && J2C_TODO("API externa sem esse metodo", "Dialog.isShowing"))) {
        j2c_virt_dismiss_0((void *)(StoryMode_storyDialog));
    }
}

/* completo: 0 TODO */
void StoryMode_reset(void) {
    (StoryMode_iStagePoint = (-1));
    (StoryMode_iStageMax = (-1));
    (StoryMode_boss = (-1));
    (StoryMode_currentSaga = NULL);
    (StoryMode_currentEp = NULL);
}

/* completo: 0 TODO */
void StoryMode_setStagePoint(void) {
    if ((StoryMode_iStagePoint > 0)) {
        (TCBManajer_iStagePoint = StoryMode_iStagePoint);
    } else {
        {
        (TCBManajer_iStagePoint = (-1));
        (TCBManajer_WinPoint[0] = 2);
        }
    }
}

/* completo: 0 TODO */
int32_t StoryMode_parseIntSafe(const char * v, int32_t def) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t j2c_return_2 = ((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10))));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return def;
            }
        }
    }
}

/* completo: 0 TODO */
StoryFrame * StoryMode_frameAt(int32_t idx) {
    StoryCharacter * ch = ((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(StoryMode_charId)))));
    if ((((ch == NULL) || (idx < 0)) || (idx >= J2CList_size(ch->frames)))) {
        return NULL;
    }
    return ((StoryFrame *)(J2CList_get(ch->frames, idx)));
}

/* completo: 0 TODO */
int32_t StoryMode_rangeFrom(void) {
    return ((StoryMode_storyEnd > 0) ? (StoryMode_storyStart - 1) : 0);
}

/* completo: 0 TODO */
int32_t StoryMode_rangeTo(void) {
    StoryCharacter * ch = ((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(StoryMode_charId)))));
    int32_t n = ((ch == NULL) ? 0 : J2CList_size(ch->frames));
    return ((StoryMode_storyEnd > 0) ? fmin(StoryMode_storyEnd, n) : n);
}

/* completo: 0 TODO */
void StoryMode_applySelection(void) {
    StoryCharacter * ch = ((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(StoryMode_charId)))));
    Episode * e = StoryMode_selEp;
    Saga * sg = StoryMode_selSaga;
    int32_t fights = (-1);
    if (((e != NULL) && (e->iStageMax != (-1)))) {
        (fights = e->iStageMax);
    } else if (((sg != NULL) && (sg->iStageMax != (-1)))) {
        (fights = sg->iStageMax);
    } else if ((ch != NULL)) {
        (fights = ch->fights);
    }
    (StoryMode_iStageMax = fights);
    int32_t fBoss = (-1);
    int32_t fRounds = (-1);
    for (int32_t i = StoryMode_rangeFrom(); (i < StoryMode_rangeTo()); (i++)) {
        {
        StoryFrame * f = StoryMode_frameAt(i);
        if ((f == NULL)) {
            continue;
        }
        if ((f->boss != (-1))) {
            (fBoss = f->boss);
        }
        if ((f->rounds != (-1))) {
            (fRounds = f->rounds);
        }
        }
    }
    int32_t b = fBoss;
    if (((b == (-1)) && (e != NULL))) {
        (b = e->boss);
    }
    if (((b == (-1)) && (sg != NULL))) {
        (b = sg->boss);
    }
    if (((b == (-1)) && (ch != NULL))) {
        (b = ch->boss);
    }
    (StoryMode_boss = b);
    int32_t r = ((fRounds != (-1)) ? fRounds : ((ch != NULL) ? ch->rounds : (-1)));
    (StoryMode_iStagePoint = ((r == (-1)) ? (-1) : ((r / 2) + 1)));
}

/* completo: 0 TODO */
int32_t StoryMode_resolveDialogs(int32_t startIdx) {
    StoryFrame * f = StoryMode_frameAt(startIdx);
    if (((f != NULL) && (f->dialogs != (-1)))) {
        return f->dialogs;
    }
    if (((StoryMode_selEp != NULL) && (StoryMode_selEp->dialogs != (-1)))) {
        return StoryMode_selEp->dialogs;
    }
    if (((StoryMode_selSaga != NULL) && (StoryMode_selSaga->dialogs != (-1)))) {
        return StoryMode_selSaga->dialogs;
    }
    StoryCharacter * ch = ((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(StoryMode_charId)))));
    if (((ch != NULL) && (ch->dialogs != (-1)))) {
        return ch->dialogs;
    }
    return ((StoryMode_storyEnd > 0) ? ((StoryMode_storyEnd - StoryMode_storyStart) + 1) : Integer_MAX_VALUE);
}

/* completo: 0 TODO */
J2CList * StoryMode_collectTriggers(void) {
    J2CList * out = J2CList_new();
    for (int32_t i = StoryMode_rangeFrom(); (i < StoryMode_rangeTo()); (i++)) {
        {
        StoryFrame * f = StoryMode_frameAt(i);
        if ((f != NULL)) {
            J2CList_addAll(out, f->triggers);
        }
        }
    }
    return out;
}

/* completo: 0 TODO */
bool StoryMode_showBattleDialog(int32_t startFrame, int32_t count) {
    StoryCharacter * ch = ((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(StoryMode_charId)))));
    int32_t idx = (startFrame - 1);
    if ((((ch == NULL) || (idx < 0)) || (idx >= J2CList_size(ch->frames)))) {
        return false;
    }
    (StoryMode_savedIndex = StoryMode_currentIndex);
    (StoryMode_savedDialog = StoryMode_currentDialog);
    (StoryMode_savedLimit = StoryMode_currentDialogLimit);
    (StoryMode_savedEpilogue = StoryMode_epiloguePending);
    (StoryMode_nonBlockingTrigger = (!((StoryFrame *)(J2CList_get(ch->frames, idx)))->triggerp));
    (StoryMode_battleLimit = (StoryMode_nonBlockingTrigger ? 1 : fmax(1, fmin(count, (J2CList_size(ch->frames) - idx)))));
    StoryMode_pauseGameplay(false, idx);
    StoryMode_showAt((idx - 1));
    return true;
}

/* completo: 0 TODO */
void StoryMode_finishBattleDialog(void) {
    StoryMode_stopTriggerTimer();
    (StoryMode_battleLimit = (-1));
    (StoryMode_nonBlockingTrigger = false);
    (StoryMode_currentIndex = StoryMode_savedIndex);
    (StoryMode_currentDialog = StoryMode_savedDialog);
    (StoryMode_currentDialogLimit = StoryMode_savedLimit);
    (StoryMode_epiloguePending = StoryMode_savedEpilogue);
    StoryMode_hide();
}

/* completo: 0 TODO */
bool StoryMode_hasEpilogue(void) {
    return StoryMode_epiloguePending;
}

/* completo: 0 TODO */
int32_t StoryMode_getPlayer(int32_t charId) {
    if ((!J2CMap_has(StoryMode_storyMap, ((const void *)(charId))))) {
        return (-1);
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t volatile i = (-1);
            for (int32_t i2 = (StoryMode_storyStart - 1); (i2 < StoryMode_storyEnd); (i2++)) {
                {
                const char * str = ((StoryFrame *)(J2CList_get(((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(charId)))))->frames, i2)))->player;
                if (((str != NULL) && (!Str_isEmpty(str)))) {
                    (i = ((int32_t)(J2C_parseIntRadix((const char *)(str), (int32_t)(10)))));
                }
                }
            }
            int32_t j2c_return_2 = i;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return (-1);
            }
        }
    }
}

/* completo: 0 TODO */
int32_t StoryMode_getCpu(int32_t charId) {
    if ((!J2CMap_has(StoryMode_storyMap, ((const void *)(charId))))) {
        return (-1);
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t volatile i = (-1);
            for (int32_t i2 = (StoryMode_storyStart - 1); (i2 < StoryMode_storyEnd); (i2++)) {
                {
                StoryFrame * f = ((StoryFrame *)(J2CList_get(((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(charId)))))->frames, i2)));
                if (((f->cpu != NULL) && (!Str_isEmpty(f->cpu)))) {
                    (i = ((int32_t)(J2C_parseIntRadix((const char *)(f->cpu), (int32_t)(10)))));
                } else if ((f->boss != (-1))) {
                    (i = f->boss);
                }
                }
            }
            if ((i == (-1))) {
                (i = StoryMode_boss);
            }
            int32_t j2c_return_2 = i;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return (-1);
            }
        }
    }
}

/* completo: 0 TODO */
int32_t StoryMode_getBack(int32_t charId) {
    if ((!J2CMap_has(StoryMode_storyMap, ((const void *)(charId))))) {
        return (-1);
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t volatile i = (-1);
            for (int32_t i2 = (StoryMode_storyStart - 1); (i2 < StoryMode_storyEnd); (i2++)) {
                {
                const char * str = ((StoryFrame *)(J2CList_get(((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(charId)))))->frames, i2)))->back;
                if (((str != NULL) && (!Str_isEmpty(str)))) {
                    (i = ((int32_t)(J2C_parseIntRadix((const char *)(str), (int32_t)(10)))));
                }
                }
            }
            int32_t j2c_return_2 = i;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return (-1);
            }
        }
    }
}

/* completo: 0 TODO */
void StoryMode_show(void) {
    StoryMode_pauseGameplay(true, (-1));
    StoryMode_showAt((StoryMode_newMenu ? (StoryMode_storyStart - 2) : (-1)));
}

/* completo: 0 TODO */
void StoryMode_resumeAfterFight(void) {
    (StoryMode_epiloguePending = false);
    StoryMode_pauseGameplay(true, (-1));
    StoryMode_showAt((StoryMode_currentIndex - 1));
}

/* completo: 0 TODO */
void StoryMode_pauseGameplay(bool z, int32_t i) {
    if (z) {
        (StoryMode_pauseGame = true);
    } else if ((i >= 0)) {
        {
        StoryCharacter * ch = ((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(StoryMode_charId)))));
        if (((ch != NULL) && (i < J2CList_size(ch->frames)))) {
            {
            (StoryMode_pauseGame = ((StoryFrame *)(J2CList_get(ch->frames, i)))->triggerp);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void StoryMode_startTriggerTimer(int32_t seconds) {
    StoryMode_stopTriggerTimer();
    (StoryMode_triggerRunnable = StoryMode_anon4_new());
    Handler_postDelayed(StoryMode_triggerHandler, (Runnable)j2c_tramp_Runnable_run_0, StoryMode_triggerRunnable, (int64_t)((fmax(1, seconds) * 1000LL)));
}

/* completo: 0 TODO */
void StoryMode_stopTriggerTimer(void) {
    if ((StoryMode_triggerRunnable != NULL)) {
        {
        Handler_removeCallbacks(StoryMode_triggerHandler, (Runnable)j2c_tramp_Runnable_run_0, StoryMode_triggerRunnable);
        (StoryMode_triggerRunnable = NULL);
        }
    }
}

/* completo: 0 TODO */
void StoryMode_showAt(int32_t startIndex) {
    if ((!J2CMap_has(StoryMode_storyMap, ((const void *)(StoryMode_charId))))) {
        {
        (StoryMode_pauseGame = false);
        return;
        }
    }
    ExecutorService * executor = Executors_newSingleThreadExecutor();
    Handler * handler = Handler_new(Looper_getMainLooper());
    ExecutorService_execute(executor, (Task)j2c_tramp_Task_run_0, (void *)(StoryMode_anon5_new(handler, startIndex)));
}

/* completo: 0 TODO */
void StoryMode_next(void) {
    StoryCharacter * ch = ((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(StoryMode_currentChar)))));
    if ((ch == NULL)) {
        return;
    }
    (StoryMode_currentIndex++);
    (StoryMode_currentDialog++);
    if ((StoryMode_currentDialog == 0)) {
        (StoryMode_currentDialogLimit = ((StoryMode_battleLimit >= 0) ? StoryMode_battleLimit : StoryMode_resolveDialogs(StoryMode_currentIndex)));
    }
    if (((StoryMode_currentDialogLimit >= 0) && (StoryMode_currentDialog >= StoryMode_currentDialogLimit))) {
        {
        if ((StoryMode_battleLimit >= 0)) {
            {
            StoryMode_finishBattleDialog();
            return;
            }
        }
        (StoryMode_currentDialog = (-1));
        (StoryMode_epiloguePending = (((StoryMode_newMenu && (StoryMode_storyEnd > 0)) && (StoryMode_currentIndex < StoryMode_storyEnd)) && (StoryMode_currentIndex < J2CList_size(ch->frames))));
        StoryMode_hide();
        return;
        }
    }
    if ((StoryMode_currentIndex >= J2CList_size(ch->frames))) {
        {
        if ((StoryMode_battleLimit >= 0)) {
            {
            StoryMode_finishBattleDialog();
            return;
            }
        }
        (StoryMode_currentIndex = 0);
        (StoryMode_currentDialog = (-1));
        (StoryMode_currentDialogLimit = 0);
        (StoryMode_epiloguePending = false);
        StoryMode_reset();
        StoryMode_hide();
        return;
        }
    }
    if (((((StoryMode_battleLimit < 0) && StoryMode_newMenu) && (StoryMode_storyEnd > 0)) && (StoryMode_currentIndex >= StoryMode_storyEnd))) {
        {
        (StoryMode_epiloguePending = false);
        StoryMode_reset();
        StoryMode_hide();
        return;
        }
    }
    StoryMode_showFrame();
}

/* parcial: 1 TODO */
void StoryMode_hide(void) {
    StoryMode_stopTriggerTimer();
    StoryMode_stopAllAnimations();
    StoryMode_stopAudio();
    (StoryMode_pauseGame = false);
    if (((StoryMode_storyDialog != NULL) && J2C_TODO("API externa sem esse metodo", "Dialog.isShowing"))) {
        {
        j2c_virt_dismiss_0((void *)(StoryMode_storyDialog));
        }
    }
    (StoryMode_isVisible = false);
}

/* parcial: 48 TODO */
void StoryMode_createDialogLayout(void) {
    Context * context = Utility_activ;
    (StoryMode_w = ((intptr_t)(J2C_TODO("campo de objeto sem tipo", "widthPixels")) / (intptr_t)(2)));
    (StoryMode_h = ((intptr_t)(J2C_TODO("campo de objeto sem tipo", "heightPixels")) / (intptr_t)(3)));
    (StoryMode_storyDialog = Dialog_newTheme(context, J2C_TODO("campo de objeto sem tipo", "Theme_Black_NoTitleBar_Fullscreen")));
    Window * window = J2C_TODO("API externa sem esse metodo", "Dialog.getWindow");
    if ((window != NULL)) {
        {
        J2C_TODO("metodo de objeto externo", "Window.setBackgroundDrawableResource");
        }
    }
    FrameLayout * root = FrameLayout_new();
    View_setBackgroundColor(root, 0x00000000);
    (StoryMode_imageView = ImageView_new());
    ImageView_setScaleType(StoryMode_imageView, J2C_TODO("campo de objeto sem tipo", "FIT_CENTER"));
    (StoryMode_videoView = J2C_TODO("new de classe externa", "VideoView"));
    J2C_TODO("metodo de objeto externo", "VideoView.setVisibility");
    (StoryMode_dialogContainer = FrameLayout_new());
    (StoryMode_dialogImage = ImageView_new());
    ImageView_setAdjustViewBounds(StoryMode_dialogImage, true);
    ImageView_setScaleType(StoryMode_dialogImage, J2C_TODO("campo de objeto sem tipo", "FIT_XY"));
    (StoryMode_dialogText = TextView_new(context));
    TextView_setTextColor(StoryMode_dialogText, 0xFFFFFFFF);
    TextView_setTextSize(StoryMode_dialogText, 18);
    View_setPadding(StoryMode_dialogText, Utility_storyTextPadding(0), Utility_storyTextPadding(1), Utility_storyTextPadding(2), Utility_storyTextPadding(3));
    TextView_setGravity(StoryMode_dialogText, (Gravity_TOP | Gravity_LEFT));
    ViewGroup_addView(StoryMode_dialogContainer, StoryMode_dialogImage, J2C_TODO("new de classe externa", "LayoutParams"));
    LayoutParams * textParams = J2C_TODO("new de classe externa", "LayoutParams");
    (J2C_TODO("campo de objeto externo", "LayoutParams.gravity") = (Gravity_TOP | Gravity_LEFT));
    ViewGroup_addView(StoryMode_dialogContainer, StoryMode_dialogText, textParams);
    ViewGroup_addView(root, StoryMode_imageView, J2C_TODO("new de classe externa", "LayoutParams"));
    ViewGroup_addView(root, StoryMode_videoView, J2C_TODO("new de classe externa", "LayoutParams"));
    ViewGroup_addView(root, StoryMode_dialogContainer, J2C_TODO("new de classe externa", "LayoutParams"));
    (StoryMode_charFrameImage = ImageView_new());
    ImageView_setAdjustViewBounds(StoryMode_charFrameImage, true);
    ImageView_setScaleType(StoryMode_charFrameImage, J2C_TODO("campo de objeto sem tipo", "FIT_CENTER"));
    LayoutParams * charParams = J2C_TODO("new de classe externa", "LayoutParams");
    (J2C_TODO("campo de objeto externo", "LayoutParams.gravity") = (Gravity_TOP | Gravity_CENTER_HORIZONTAL));
    View_setLayoutParams(StoryMode_charFrameImage, charParams);
    ViewGroup_addView(root, StoryMode_charFrameImage, NULL);
    View_setOnClickListener(root, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(StoryMode_anon6_new()));
    Dialog_setContentView(StoryMode_storyDialog, root);
    Dialog_setCancelable(StoryMode_storyDialog, false);
}

/* parcial: 3 TODO */
int32_t StoryMode_dp(int32_t v) {
    return ((int32_t)(((intptr_t)(v) * (intptr_t)(J2C_TODO("campo de objeto sem tipo", "density")))));
}

/* parcial: 21 TODO */
void StoryMode_showFrame(void) {
    StoryFrame * f = ((StoryFrame *)(J2CList_get(((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(StoryMode_currentChar)))))->frames, StoryMode_currentIndex)));
    TextView_setText(StoryMode_dialogText, ((f->dialog != NULL) ? f->dialog : ""));
    if (((f->frame != NULL) && Str_endsWith(f->frame, ".mp4"))) {
        {
        StoryMode_stopAnimation(StoryMode_imageView);
        View_setVisibility(StoryMode_imageView, 8);
        SoundEffect_stopBgm(SoundEffect_getInstance());
        J2C_TODO("metodo de objeto externo", "VideoView.setVisibility");
        J2C_TODO("metodo de objeto externo", "VideoView.setVideoPath");
        j2c_virt_start_0((void *)(StoryMode_videoView));
        }
    } else {
        {
        J2C_TODO("metodo de objeto externo", "VideoView.stopPlayback");
        J2C_TODO("metodo de objeto externo", "VideoView.setVisibility");
        View_setVisibility(StoryMode_imageView, 0);
        StoryMode_setMedia(StoryMode_imageView, J2C_concat("Config/", f->frame), false);
        }
    }
    Bitmap * db = NULL;
    int32_t dw = 0;
    int32_t dh = 0;
    if ((f->dialogImage != NULL)) {
        {
        (db = StoryMode_setMedia(StoryMode_dialogImage, J2C_concat("Config/", f->dialogImage), false));
        LayoutParams * lp = ((LayoutParams *)(J2C_TODO("API externa sem esse metodo", "FrameLayout.getLayoutParams")));
        (dw = ((Bitmap_getWidth(db) * StoryMode_w) / StoryMode_h));
        (dh = ((Bitmap_getHeight(db) * StoryMode_w) / StoryMode_h));
        (J2C_TODO("campo de objeto externo", "LayoutParams.width") = dw);
        (J2C_TODO("campo de objeto externo", "LayoutParams.height") = dh);
        View_setLayoutParams(StoryMode_dialogContainer, lp);
        }
    } else {
        {
        StoryMode_stopAnimation(StoryMode_dialogImage);
        J2C_TODO("API externa sem esse metodo", "ImageView.setImageDrawable");
        }
    }
    if (((f->charframe != NULL) && (!Str_isEmpty(f->charframe)))) {
        {
        const char * * parts = Str_split(f->charframe, "\\|");
        const char * imgPath = Str_trim(parts[0]);
        const char * pos = ((J2C_ALEN(parts) > 1) ? Str_trim(parts[1]) : "left");
        int32_t volatile d = 0;
        if ((J2C_ALEN(parts) > 2)) {
            {
            {
                J2CExFrame j2c_tf1;
                static const int32_t j2c_tc1[] = { J2C_EX_Exception };
                J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                if (setjmp(j2c_tf1.jb) == 0) {
                    (d = ((int32_t)(J2C_parseIntRadix((const char *)(J2C_TODO("String.replaceAll")), (int32_t)(10)))));
                    J2C_ex_pop(&j2c_tf1);
                } else {
                    void *j2c_te1 = j2c_tf1.exc;
                    if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                        void * e = j2c_te1;
                        (void)e;
                    }
                }
            }
            }
        }
        Bitmap * bm = StoryMode_setMedia(StoryMode_charFrameImage, J2C_concat("Config/", imgPath), false);
        if ((bm != NULL)) {
            {
            View_setVisibility(StoryMode_charFrameImage, 0);
            LayoutParams * lp = ((LayoutParams *)(J2C_TODO("API externa sem esse metodo", "ImageView.getLayoutParams")));
            (J2C_TODO("campo de objeto externo", "LayoutParams.width") = (((Bitmap_getWidth(bm) * StoryMode_w) / StoryMode_h) - dw));
            (J2C_TODO("campo de objeto externo", "LayoutParams.height") = (((Bitmap_getHeight(bm) * StoryMode_w) / StoryMode_h) - dh));
            if (Str_eqIC(pos, "left")) {
                {
                (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = ((((intptr_t)(J2C_TODO("campo de objeto externo", "LayoutParams.width")) - (intptr_t)(dw)) / 3) + d));
                }
            } else if (Str_eqIC(pos, "right")) {
                {
                (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = ((((intptr_t)(dw) - (intptr_t)(J2C_TODO("campo de objeto externo", "LayoutParams.width"))) / 3) + d));
                }
            } else if (Str_eqIC(pos, "center")) {
                {
                (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = (0 + d));
                }
            }
            int32_t top = J2C_TODO("API externa sem esse metodo", "FrameLayout.getTop");
            if ((top > 0)) {
                (J2C_TODO("campo de objeto externo", "LayoutParams.topMargin") = ((intptr_t)(top) - (intptr_t)(J2C_TODO("campo de objeto externo", "LayoutParams.height"))));
            } else {
                (J2C_TODO("campo de objeto externo", "LayoutParams.topMargin") = ((intptr_t)(((StoryMode_h * 3) - dh)) - (intptr_t)(J2C_TODO("campo de objeto externo", "LayoutParams.height"))));
            }
            View_setLayoutParams(StoryMode_charFrameImage, lp);
            }
        } else {
            {
            View_setVisibility(StoryMode_charFrameImage, 8);
            }
        }
        }
    } else {
        {
        StoryMode_stopAnimation(StoryMode_charFrameImage);
        View_setVisibility(StoryMode_charFrameImage, 8);
        }
    }
    StoryMode_startMusic(f->music, ((float)((((double)((((float)((TCBManajer_ConfigData[2] & 255))) / 100.0f))) * 0.7))), SoundEffect_getMP(SoundEffect_getInstance()), f->musicloop);
    StoryMode_startMusic(f->pa, (((float)((TCBManajer_ConfigData[3] & 255))) / 100.0f), StoryMode_audio, f->paloop);
    if (((StoryMode_battleLimit >= 0) && StoryMode_nonBlockingTrigger)) {
        {
        StoryFrame * currentFrame = ((StoryFrame *)(J2CList_get(((StoryCharacter *)(J2CMap_get(StoryMode_storyMap, ((const void *)(StoryMode_currentChar)))))->frames, StoryMode_currentIndex)));
        StoryMode_startTriggerTimer(currentFrame->duration);
        }
    }
}

void StoryMode_startMusic(const char * audio, float f, MediaPlayer * mp, const char * loop) {
    if ((((mp == NULL) || (audio == NULL)) || Str_isEmpty(audio))) {
        return;
    }
    /* J2C_REVIEW: try/catch aproximado */
    const char * filePath = File_getAbsolutePath(Utility_getFile(J2C_concat("Config/", audio)));
    if (MediaPlayer_isPlaying(mp)) {
        MediaPlayer_stop(mp);
    }
    MediaPlayer_reset(mp);
    if ((mp == NULL)) {
        (mp = MediaPlayer_new());
    }
    MediaPlayer_setDataSource(mp, filePath);
    MediaPlayer_prepare(mp);
    MediaPlayer_setVolume(mp, f, f);
    MediaPlayer_setLooping(mp, ((loop != NULL) && Str_eq(loop, "true")));
    MediaPlayer_start(mp);
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* completo: 0 TODO */
void StoryMode_stopMusic(MediaPlayer * mp) {
    if ((mp != NULL)) {
        {
        if (MediaPlayer_isPlaying(mp)) {
            MediaPlayer_stop(mp);
        }
        MediaPlayer_reset(mp);
        }
    }
    if ((mp == NULL)) {
        (mp = MediaPlayer_new());
    }
}

/* completo: 0 TODO */
void StoryMode_stopAudio(void) {
    if ((StoryMode_audio != NULL)) {
        {
        if (MediaPlayer_isPlaying(StoryMode_audio)) {
            MediaPlayer_stop(StoryMode_audio);
        }
        MediaPlayer_reset(StoryMode_audio);
        }
    }
    if ((StoryMode_audio == NULL)) {
        (StoryMode_audio = MediaPlayer_new());
    }
}

/* completo: 0 TODO */
void StoryMode_stopAnimation(ImageView * view) {
    if ((view == NULL)) {
        return;
    }
    FrameAnimator * a = NULL; J2CMap_remove(StoryMode_animators, ((const void *)(view)));
    if ((a != NULL)) {
        FrameAnimator_stop(a);
    }
}

/* completo: 0 TODO */
void StoryMode_stopAllAnimations(void) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(J2CMap_values(StoryMode_animators)); j2c_iNone++) {
        FrameAnimator * a = (FrameAnimator *)J2CList_get(J2CMap_values(StoryMode_animators), j2c_iNone);
        FrameAnimator_stop(a);
    }
    J2CMap_clear(StoryMode_animators);
}

/* completo: 0 TODO */
int8_t * StoryMode_readAll(InputStream * is) {
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ByteArrayOutputStream * bos = ByteArrayOutputStream_new();
            int8_t * buf = J2C_NEWARR(int8_t, 8192);
            int32_t volatile n;
            while (((n = InputStream_readArray(is, buf)) != (-1))) {
                ByteArrayOutputStream_write(bos, buf, 0, n);
            }
            int8_t * j2c_return_2 = ByteArrayOutputStream_toByteArray(bos);
            J2C_ex_pop(&j2c_tf1);
            InputStream_close(is);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                InputStream_close(is);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            InputStream_close(is);
        }
    }
}

/* completo: 0 TODO */
Bitmap * StoryMode_setMedia(ImageView * view, const char * name, bool keepIfMissing) {
    int8_t * volatile data = NULL;
    if ((name != NULL)) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                (data = StoryMode_readAll(Utility_getFileIn__0(name)));
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                    (data = NULL);
                }
            }
        }
        }
    }
    Bitmap * first = NULL;
    ImageDecoder * decoder = NULL;
    if (((data != NULL) && (J2C_ALEN(data) > 0))) {
        {
        if ((ImageDecoder_isGIF(data, 0, J2C_ALEN(data)) || ImageDecoder_isAPNG(data, 0, J2C_ALEN(data)))) {
            {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            ImageDecoder * d = ImageDecoder_new(data, 0, J2C_ALEN(data));
            if ((ImageDecoder_getFrameCount(d) > 0)) {
                {
                (first = ImageDecoder_getFrame(d, 0));
                if (ImageDecoder_isAnimated(d)) {
                    (decoder = d);
                }
                }
            }
            }
        }
        if ((first == NULL)) {
            (first = BitmapFactory_decodeByteArray(data, 0, J2C_ALEN(data), NULL));
        }
        }
    }
    if (((first == NULL) && keepIfMissing)) {
        return NULL;
    }
    StoryMode_stopAnimation(view);
    ImageView_setImageBitmap(view, first);
    if ((decoder != NULL)) {
        {
        FrameAnimator * a = FrameAnimator_new(view, decoder);
        J2CMap_put(StoryMode_animators, ((const void *)(view)), (void *)(a));
        FrameAnimator_start(a);
        }
    }
    return first;
}

/* completo: 0 TODO */
Bitmap * StoryMode_loadBitmap(const char * name) {
    if ((name == NULL)) {
        return NULL;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    InputStream * is = Utility_getFileIn__0(name);
    return BitmapFactory_decodeStream(is, NULL);
}

/* parcial: 28 TODO */
void StoryMode_applyFullscreenDialog(Dialog * dialog) {
    Window * window = J2C_TODO("API externa sem esse metodo", "Dialog.getWindow");
    if ((window == NULL)) {
        return;
    }
    if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") >= 28)) {
        {
        J2C_TODO("metodo de objeto externo", "Window.setFlags");
        LayoutParams * lp = J2C_TODO("metodo de objeto externo", "Window.getAttributes");
        (J2C_TODO("campo de objeto externo", "LayoutParams.layoutInDisplayCutoutMode") = J2C_TODO("campo de objeto sem tipo", "LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES"));
        J2C_TODO("metodo de objeto externo", "Window.setAttributes");
        }
    }
    J2C_TODO("metodo de objeto externo", "Window.addFlags");
    J2C_TODO("metodo de objeto sem tipo", "setSystemUiVisibility");
}

void StoryMode__clinit(void) {
    StoryMode_storyMap = J2CMap_new();
    StoryMode_currentChar = 0;
    StoryMode_currentIndex = 0;
    StoryMode_currentDialog = 0;
    StoryMode_currentDialogLimit = 0;
    StoryMode_epiloguePending = false;
    StoryMode_cancelled = false;
    StoryMode_inEpisodeMenu = false;
    StoryMode_menuDifficulty = 0;
    StoryMode_w = 0;
    StoryMode_h = 0;
    StoryMode_nonBlockingTrigger = false;
    StoryMode_isVisible = false;
    StoryMode_pauseGame = false;
    StoryMode_charId = (-1);
    StoryMode_iStagePoint = (-1);
    StoryMode_iStageMax = (-1);
    StoryMode_boss = (-1);
    StoryMode_newMenu = true;
    StoryMode_battleLimit = (-1);
    StoryMode_triggerHandler = Handler_new(Looper_getMainLooper());
    StoryMode_animHandler = Handler_new(Looper_getMainLooper());
    StoryMode_animators = J2CMap_new();
}

