/* j2c v4: MusicPlayerActivity */
#include "j2c_all.h"

void MusicPlayerActivity___init(MusicPlayerActivity *self) {
    if (!self) return;
}

MusicPlayerActivity *MusicPlayerActivity_new(void) {
    MusicPlayerActivity *self = (MusicPlayerActivity *)J2C_OBJECT_CALLOC(1, sizeof(MusicPlayerActivity));
    if (!self) return NULL;
    self->__cls = MusicPlayerActivity_CLSID;
    self->isPlaying = false;
    MusicPlayerActivity___init(self);
    return self;
}

/* parcial: 1 TODO */
void MusicPlayerActivity_updateSeekBar(MusicPlayerActivity *self) {
    if ((self->mediaPlayer != NULL)) {
        {
        J2C_TODO("API externa sem esse metodo", "SeekBar.setProgress");
        if (MediaPlayer_isPlaying(self->mediaPlayer)) {
            {
            View_postDelayed(self->seekBar, (Task)j2c_tramp_Task_run_0, (void *)(MusicPlayerActivity_anon1_new(self)), 100LL);
            }
        }
        }
    }
}

/* parcial: 16 TODO */
void MusicPlayerActivity_onCreate(MusicPlayerActivity *self, Bundle * bundle) {
    J2C_TODO("super sem base traduzida");
    (self->mainLayout = LinearLayout_new(self));
    LinearLayout_setOrientation(self->mainLayout, 1);
    J2C_TODO("API externa sem esse metodo", "LinearLayout.setBackgroundResource");
    J2C_TODO("metodo desconhecido", "setContentView");
    File * musicDir = AndroidData_getFile(self, "");
    if ((File_exists(musicDir) && File_isDirectory(musicDir))) {
        {
        (self->musicFiles = File_listFilesFiltered(musicDir, OggFileFilter_new(self)));
        }
    } else {
        {
        (self->musicFiles = J2C_NEWARR(File *, 0));
        }
    }
    ListView * listView = ListView_new();
    View_setBackgroundColor(listView, (-2130706433));
    J2CList * musicNames = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(self->musicFiles); j2c_iNone++) {
        File * file = self->musicFiles[j2c_iNone];
        {
        J2CList_add(musicNames, (void *)(J2C_strkeep(File_getName(file))));
        }
    }
    ListView_setAdapter(listView, ArrayAdapter_new());
    (self->seekBar = SeekBar_new());
    ViewGroup_addView(self->mainLayout, self->seekBar, J2C_TODO("new de classe externa", "LayoutParams"));
    ViewGroup_addView(self->mainLayout, listView, J2C_TODO("new de classe externa", "LayoutParams"));
    ListView_setOnItemClickListener(listView, (OnItemClickCb)j2c_tramp_OnItemClickCb_onItemClick_3, (void *)(MusicItemClickListener_new(self)));
    SeekBar_setOnSeekBarChangeListener(self->seekBar, (OnSeekBarChangeCb)j2c_tramp_OnSeekBarChangeCb_onProgressChanged_3, (void *)(SeekBarListener_new(self)));
}

/* parcial: 1 TODO */
void MusicPlayerActivity_onDestroy(MusicPlayerActivity *self) {
    if ((self->mediaPlayer != NULL)) {
        {
        MediaPlayer_release(self->mediaPlayer);
        }
    }
    J2C_TODO("super sem base traduzida");
}

/* parcial: 4 TODO */
void MusicPlayerActivity_onStop(MusicPlayerActivity *self) {
    J2C_TODO("super sem base traduzida");
    if ((self->mediaPlayer != NULL)) {
        {
        if (self->isPlaying) {
            {
            MediaPlayer_pause(self->mediaPlayer);
            (self->isPlaying = false);
            J2C_TODO("API externa sem esse metodo", "SeekBar.setProgress");
            }
        } else {
            {
            MediaPlayer_release(self->mediaPlayer);
            const char * filePath = File_getAbsolutePath(AndroidData_getFile(self, "bgm_00.ogg"));
            (self->mediaPlayer = MediaPlayer_create(J2C_TODO("metodo desconhecido", "getApplicationContext"), Uri_fromFile(File_new(filePath))));
            MediaPlayer_start(self->mediaPlayer);
            J2C_TODO("API externa sem esse metodo", "SeekBar.setProgress");
            }
        }
        }
    }
}

