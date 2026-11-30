#ifndef ANDROID_MEDIA_H
#define ANDROID_MEDIA_H
/* android.media.MediaPlayer / SoundPool / AudioTrack / AudioManager.
 * Mixer por software 44.1 kHz estereo 16-bit. Decoders: WAV, OGG Vorbis (stb_vorbis), MP3 (minimp3). */

/* Chamado pelo init de plataforma. No PSP cria a thread que alimenta sceAudio. */
bool Audio_init(void);
void Audio_shutdown(void);
/* Renderiza n frames estereo no buffer (usado pela thread do PSP e pelos testes no host). */
void Audio_render(int16_t *out, int frames);
void Audio_setMasterVolume(float v);       /* 0..1 */
/* Decodificacao adiantada dos streams (MediaPlayer). Sem thread propria, Audio_render a chama sozinho.
 * Com thread (PSP): a plataforma roda Audio_decodeThreadLoop(&rodando) numa thread de prioridade
 * entre a de audio e a principal. Devolve true se decodificou algo. */
bool Audio_decodeService(void);
void Audio_decodeThreadLoop(volatile int *running);

/* ---------------- AudioManager ---------------- */
#define AudioManager_STREAM_MUSIC 3
#define AudioManager_AUDIOFOCUS_GAIN 1
#define AudioManager_AUDIOFOCUS_REQUEST_GRANTED 1
static inline int AudioManager_requestAudioFocus(void) { return AudioManager_AUDIOFOCUS_REQUEST_GRANTED; }

/* ---------------- MediaPlayer (somente audio) ---------------- */
typedef struct MediaPlayer MediaPlayer;
typedef void (*MediaPlayer_Listener)(MediaPlayer *mp, void *user);
typedef bool (*MediaPlayer_ErrorListener)(MediaPlayer *mp, int what, int extra, void *user);
MediaPlayer *MediaPlayer_new(void);
MediaPlayer *MediaPlayer_create(Context *ctx, const char *assetOrFilePath);  /* MediaPlayer.create + prepare */
bool  MediaPlayer_setDataSource(MediaPlayer *mp, const char *path);          /* arquivo ou caminho de asset */
bool  MediaPlayer_setDataSourceFd(MediaPlayer *mp, const AssetFileDescriptor *fd);
static inline bool MediaPlayer_setDataSourceFdParts(MediaPlayer *mp, int fd, int64_t off, int64_t len) { (void)mp; (void)fd; (void)off; (void)len; return false; }
/* Equivalente do setDataSource(fd, off, len) do Android: reabre o OGG/MP3 pelo caminho do asset (o FILE* do
 * descritor e fechado pelo chamador logo depois, entao o player precisa do seu proprio FILE*). */
bool  MediaPlayer_setDataSourceAsset(MediaPlayer *mp, const AssetFileDescriptor *fd);
bool  MediaPlayer_prepare(MediaPlayer *mp);
void  MediaPlayer_prepareAsync(MediaPlayer *mp);       /* dispara OnPrepared pelo Looper */
void  MediaPlayer_start(MediaPlayer *mp);
void  MediaPlayer_pause(MediaPlayer *mp);
void  MediaPlayer_stop(MediaPlayer *mp);
void  MediaPlayer_reset(MediaPlayer *mp);
void  MediaPlayer_release(MediaPlayer *mp);
bool  MediaPlayer_isPlaying(const MediaPlayer *mp);
void  MediaPlayer_setLooping(MediaPlayer *mp, bool loop);
void  MediaPlayer_seekTo(MediaPlayer *mp, int msec);
int   MediaPlayer_getDuration(const MediaPlayer *mp);
int   MediaPlayer_getCurrentPosition(const MediaPlayer *mp);
void  MediaPlayer_setVolume(MediaPlayer *mp, float left, float right);
void  MediaPlayer_setOnCompletionListener(MediaPlayer *mp, MediaPlayer_Listener l, void *user);
void  MediaPlayer_setOnPreparedListener(MediaPlayer *mp, MediaPlayer_Listener l, void *user);
void  MediaPlayer_setOnSeekCompleteListener(MediaPlayer *mp, MediaPlayer_Listener l, void *user);
void  MediaPlayer_setOnErrorListener(MediaPlayer *mp, MediaPlayer_ErrorListener l, void *user);
static inline void MediaPlayer_setAudioStreamType(MediaPlayer *mp, int t) { (void)mp; (void)t; }
static inline void MediaPlayer_setAudioAttributes(MediaPlayer *mp, const void *attrs) { (void)mp; (void)attrs; }   /* AudioAttributes: sem efeito no PSP (um unico mixer) */
static inline void MediaPlayer_setSurface(MediaPlayer *mp, void *surface) { (void)mp; (void)surface; }
static inline int  MediaPlayer_getVideoWidth(const MediaPlayer *mp) { (void)mp; return 0; }
static inline int  MediaPlayer_getVideoHeight(const MediaPlayer *mp) { (void)mp; return 0; }

/* ---------------- SoundPool ---------------- */
typedef struct SoundPool SoundPool;
SoundPool *SoundPool_new(int maxStreams);
static inline SoundPool *SoundPool_newCompat(int maxStreams, int streamType, int srcQuality) { (void)streamType; (void)srcQuality; return SoundPool_new(maxStreams); }
int   SoundPool_load(SoundPool *sp, const char *path, int priority);         /* soundId>0 ou 0 */
int   SoundPool_loadFd(SoundPool *sp, const AssetFileDescriptor *fd, int priority);
int   SoundPool_play(SoundPool *sp, int soundId, float left, float right, int priority, int loop, float rate);
void  SoundPool_stop(SoundPool *sp, int streamId);
void  SoundPool_release(SoundPool *sp);

/* ---------------- AudioFormat (constantes do Android) ---------------- */
#define AudioFormat_CHANNEL_CONFIGURATION_MONO   2     /* legado (API 1-4) */
#define AudioFormat_CHANNEL_CONFIGURATION_STEREO 3
#define AudioFormat_CHANNEL_OUT_MONO             4
#define AudioFormat_CHANNEL_OUT_STEREO           12
#define AudioFormat_ENCODING_PCM_16BIT           2
#define AudioFormat_ENCODING_PCM_8BIT            3
#define AudioFormat_ENCODING_PCM_FLOAT           4
/* Converte a configuracao de canais do Android para 1 ou 2; 0 = invalida. Como no Android, 2 e
 * CHANNEL_CONFIGURATION_MONO (nao "dois canais") e 1 e CHANNEL_CONFIGURATION_DEFAULT (mono).
 * Quem ja tem o numero de canais chama AudioTrack_new direto. */
static inline int AudioFormat_channelCount(int cfg) {
  switch (cfg) {
    case 1: case AudioFormat_CHANNEL_CONFIGURATION_MONO: case AudioFormat_CHANNEL_OUT_MONO: return 1;
    case AudioFormat_CHANNEL_CONFIGURATION_STEREO: case AudioFormat_CHANNEL_OUT_STEREO: return 2;
    default: return 0;
  }
}

/* ---------------- AudioTrack (modo STREAM) ----------------
 * Semantica do Android que o jogo usa (SoundEffect.playVoice: play -> write -> flush -> stop):
 *  - write() bloqueia ate os dados caberem no buffer da faixa;
 *  - flush() so descarta dados quando a faixa esta parada/pausada (tocando, e no-op);
 *  - stop() em modo STREAM termina de tocar o que ja foi escrito e so entao para.
 * getPlayState() ja devolve STOPPED logo apos stop(), como no Android. */
typedef struct AudioTrack AudioTrack;
#define AudioTrack_STATE_UNINITIALIZED 0
#define AudioTrack_STATE_INITIALIZED 1
#define AudioTrack_PLAYSTATE_STOPPED 1
#define AudioTrack_PLAYSTATE_PAUSED 2
#define AudioTrack_PLAYSTATE_PLAYING 3
#define AudioTrack_MODE_STATIC 0
#define AudioTrack_MODE_STREAM 1
int         AudioTrack_getMinBufferSize(int sampleRate, int channels);
static inline int AudioTrack_getMinBufferSizeCompat(int sampleRate, int channelConfig, int encoding) {
  (void)encoding; int ch = AudioFormat_channelCount(channelConfig); return ch ? AudioTrack_getMinBufferSize(sampleRate, ch) : -2; /* ERROR_BAD_VALUE */
}
AudioTrack *AudioTrack_new(int sampleRate, int channels, int bufferBytes);
/* new AudioTrack(streamType, rate, channelConfig, encoding, bufferBytes, mode). So PCM 16 bits e suportado. */
static inline AudioTrack *AudioTrack_newCompat(int stream, int sampleRate, int channelConfig, int encoding, int bufferBytes, int mode) {
  (void)stream; (void)mode; int ch = AudioFormat_channelCount(channelConfig);
  if (!ch || (encoding != AudioFormat_ENCODING_PCM_16BIT && encoding != 1 /* ENCODING_DEFAULT */)) return NULL;
  return AudioTrack_new(sampleRate, ch, bufferBytes);
}
int   AudioTrack_getState(const AudioTrack *t);          /* NULL -> STATE_UNINITIALIZED */
int   AudioTrack_getPlayState(const AudioTrack *t);
void  AudioTrack_play(AudioTrack *t);
int   AudioTrack_write(AudioTrack *t, const int16_t *samples, int count);     /* count em amostras int16; bloqueia ate caber */
/* write(byte[] pcm16le, offsetInBytes, sizeInBytes): devolve bytes escritos. */
int   AudioTrack_writeBytes(AudioTrack *t, const int8_t *data, int offsetInBytes, int sizeInBytes);
/* write(short[], offsetInShorts, sizeInShorts): devolve amostras escritas. */
static inline int AudioTrack_writeShorts(AudioTrack *t, const int16_t *s, int off, int count) { return s ? AudioTrack_write(t, s + off, count) : -2; }
/* O Java tem as duas sobrecargas de write(); o tradutor gera AudioTrack_writeCompat e o tipo do array decide. */
#define AudioTrack_writeCompat(t, arr, off, n) _Generic((arr), \
    int8_t *: AudioTrack_writeBytes, const int8_t *: AudioTrack_writeBytes, \
    uint8_t *: AudioTrack_writeBytes, const uint8_t *: AudioTrack_writeBytes, \
    default: AudioTrack_writeShorts)((t), (arr), (off), (n))
void  AudioTrack_flush(AudioTrack *t);
void  AudioTrack_stop(AudioTrack *t);
void  AudioTrack_pause(AudioTrack *t);
void  AudioTrack_setStereoVolume(AudioTrack *t, float l, float r);
void  AudioTrack_release(AudioTrack *t);

/* Video (VideoView/MediaCodec/MediaFormat/SurfaceTexture): sem equivalente. */
#endif
