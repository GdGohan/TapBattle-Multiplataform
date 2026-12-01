/* j2c v4: TalkingTextPlayer */
#include "j2c_all.h"

Handler * TalkingTextPlayer_handler;
bool TalkingTextPlayer_open;
bool TalkingTextPlayer_isTalking;
MediaPlayer * TalkingTextPlayer_currentPlayer;
int32_t TalkingTextPlayer_playbackGeneration;
J2CMap * TalkingTextPlayer_soundFiles;
void TalkingTextPlayer___init(TalkingTextPlayer *self) {
    if (!self) return;
}

TalkingTextPlayer *TalkingTextPlayer_new(void) {
    TalkingTextPlayer *self = (TalkingTextPlayer *)J2C_OBJECT_CALLOC(1, sizeof(TalkingTextPlayer));
    if (!self) return NULL;
    self->__cls = TalkingTextPlayer_CLSID;
    TalkingTextPlayer___init(self);
    return self;
}

/* completo: 0 TODO */
void TalkingTextPlayer_loadMouthPack(const char * pack) {
    J2CMap_clear(TalkingTextPlayer_soundFiles);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    File * folder = Utility_getFile(J2C_concat(pack, "/Voice"));
    if (((folder == NULL) || (!File_exists(folder)))) {
        return;
    }
    File * * files = File_listFiles(folder);
    if ((files == NULL)) {
        return;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        {
        if (((f == NULL) || (!File_isFile(f)))) {
            continue;
        }
        const char * name = Str_toLower(File_getName(f));
        if (Str_endsWith(name, ".wav")) {
            {
            const char * key = Str_sub2(name, 0, (Str_len(name) - 4));
            J2CMap_putK(TalkingTextPlayer_soundFiles, ((const void *)((void *)(J2C_strkeep(key)))), (void *)((void *)(f)), J2C_K_STR);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TalkingTextPlayer_play(const char * text, const char * pack) {
    TalkingTextPlayer_stop();
    TalkingTextPlayer_loadMouthPack(pack);
    J2CList * sequence = TalkingTextPlayer_buildSequence(((text == NULL) ? "" : Str_toLower(text)));
    if ((J2CList_size(sequence) == 0)) {
        return;
    }
    int32_t session = TalkingTextPlayer_playbackGeneration;
    (TalkingTextPlayer_isTalking = true);
    TalkingTextPlayer_playNext(sequence, pack, session);
}

/* completo: 0 TODO */
J2CList * TalkingTextPlayer_buildSequence(const char * text) {
    J2CList * sequence = J2CList_new();
    int32_t i = 0;
    while ((i < Str_len(text))) {
        {
        const char * remaining = Str_sub(text, i);
        const char * key = NULL;
        int32_t usedLength = 1;
        for (int32_t len = 3; (len > 0); (len--)) {
            {
            if ((Str_len(remaining) >= len)) {
                {
                const char * sub = Str_sub2(remaining, 0, len);
                if (J2CMap_has(TalkingTextPlayer_soundFiles, ((const void *)(sub)))) {
                    {
                    (key = sub);
                    (usedLength = len);
                    break;
                    }
                }
                }
            }
            }
        }
        if ((key != NULL)) {
            J2CList_add(sequence, (void *)(J2C_strkeep(key)));
        }
        (i += usedLength);
        }
    }
    return sequence;
}

/* completo: 0 TODO */
void TalkingTextPlayer_playNext(J2CList * sequence, const char * pack, int32_t session) {
    if (((!TalkingTextPlayer_isTalking) || (session != TalkingTextPlayer_playbackGeneration))) {
        return;
    }
    if ((J2CList_size(sequence) == 0)) {
        {
        TalkingTextPlayer_finish(session);
        return;
        }
    }
    const char * key = J2CList_removeAt(sequence, 0);
    File * file = ((File *)(J2CMap_get(TalkingTextPlayer_soundFiles, ((const void *)(key)))));
    if (((file == NULL) || (!File_isFile(file)))) {
        {
        TalkingTextPlayer_playNext(sequence, pack, session);
        return;
        }
    }
    MediaPlayer * player = MediaPlayer_new();
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            MediaPlayer_setDataSource(player, File_getAbsolutePath(file));
            MediaPlayer_setOnCompletionListener(player, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onCompletion_1, (void *)(TalkingTextPlayer_anon1_new(pack, sequence, session)));
            MediaPlayer_setOnErrorListener(player, (MediaPlayer_ErrorListener)j2c_tramp_MediaPlayer_ErrorListener_onError_3, (void *)(TalkingTextPlayer_anon2_new(pack, sequence, session)));
            MediaPlayer_prepare(player);
            if (((!TalkingTextPlayer_isTalking) || (session != TalkingTextPlayer_playbackGeneration))) {
                {
                TalkingTextPlayer_releasePlayer(player);
                J2C_ex_pop(&j2c_tf1);
                return;
                }
            }
            (TalkingTextPlayer_currentPlayer = player);
            MediaPlayer_start(player);
            Handler_post(TalkingTextPlayer_handler, (Runnable)TalkingTextPlayer_anon3_run, TalkingTextPlayer_anon3_new(pack, session));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                TalkingTextPlayer_releasePlayer(player);
                if ((TalkingTextPlayer_currentPlayer == player)) {
                    (TalkingTextPlayer_currentPlayer = NULL);
                }
                if (((session == TalkingTextPlayer_playbackGeneration) && TalkingTextPlayer_isTalking)) {
                    {
                    TalkingTextPlayer_playNext(sequence, pack, session);
                    }
                }
            }
        }
    }
}

/* completo: 0 TODO */
void TalkingTextPlayer_releasePlayer(MediaPlayer * player) {
    if ((player == NULL)) {
        return;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    MediaPlayer_setOnCompletionListener(player, NULL, NULL);
    MediaPlayer_setOnErrorListener(player, NULL, NULL);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            MediaPlayer_release(player);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
}

/* completo: 0 TODO */
void TalkingTextPlayer_finish(int32_t session) {
    if ((session != TalkingTextPlayer_playbackGeneration)) {
        return;
    }
    (TalkingTextPlayer_isTalking = false);
    (TalkingTextPlayer_open = false);
    if ((TalkingTextPlayer_currentPlayer != NULL)) {
        {
        TalkingTextPlayer_releasePlayer(TalkingTextPlayer_currentPlayer);
        (TalkingTextPlayer_currentPlayer = NULL);
        }
    }
}

/* completo: 0 TODO */
void TalkingTextPlayer_stop(void) {
    (TalkingTextPlayer_playbackGeneration++);
    (TalkingTextPlayer_isTalking = false);
    MediaPlayer * player = TalkingTextPlayer_currentPlayer;
    (TalkingTextPlayer_currentPlayer = NULL);
    if ((player != NULL)) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                MediaPlayer_stop(player);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * ignored = j2c_te1;
                    (void)ignored;
                }
            }
        }
        TalkingTextPlayer_releasePlayer(player);
        }
    }
    (TalkingTextPlayer_open = false);
}

/* completo: 0 TODO */
void TalkingTextPlayer_toggleMouth(const char * pack) {
    InputStream * is = NULL;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    const char * frame = (TalkingTextPlayer_open ? "close.png" : "open.png");
    (TalkingTextPlayer_open = (!TalkingTextPlayer_open));
    (is = Utility_getFileIn__0(J2C_concat(J2C_concat(pack, "/"), frame)));
    if ((is == NULL)) {
        if ((is != NULL)) {
            {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            InputStream_close(is);
            }
        }
        return;
    }
    Bitmap * bm = BitmapFactory_decodeStream(is, NULL);
    if (((bm != NULL) && (StoryMode_charFrameImage2 != NULL))) {
        {
        ImageView_setImageBitmap(StoryMode_charFrameImage2, bm);
        }
    }
    if ((is != NULL)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        InputStream_close(is);
        }
    }
}

void TalkingTextPlayer__clinit(void) {
    TalkingTextPlayer_handler = Handler_new(Looper_getMainLooper());
    TalkingTextPlayer_open = false;
    TalkingTextPlayer_isTalking = false;
    TalkingTextPlayer_currentPlayer = NULL;
    TalkingTextPlayer_playbackGeneration = 0;
    TalkingTextPlayer_soundFiles = J2CMap_new();
}

