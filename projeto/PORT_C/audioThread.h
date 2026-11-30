/* j2c v4: audioThread (de SoundEffect.java) */
#ifndef J2C_AUDIOTHREAD_H
#define J2C_AUDIOTHREAD_H

typedef struct audioThread {
    int32_t __cls;
    SoundEffect *j2c_outer;
    bool _end;
    int32_t _index;
} audioThread;


void audioThread___init(audioThread *self);
audioThread *audioThread_new(SoundEffect *j2c_outer);
void audioThread_End(audioThread *self);
int32_t audioThread_findWavDataOffset(audioThread *self, int8_t * data);
void audioThread_run(audioThread *self);
void audioThread_setData(audioThread *self, int32_t i);
#endif
