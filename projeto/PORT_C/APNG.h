/* j2c v4: APNG (de ImageDecoder.java) */
#ifndef J2C_APNG_H
#define J2C_APNG_H

typedef struct APNG {
    int32_t __cls;
    int32_t width;
    int32_t height;
    int32_t numPlays;
    int8_t * ihdrChunk;
    J2CList * frames2;
    J2CList * extraChunks;
    int32_t playTime;
} APNG;


void APNG___init(APNG *self);
APNG *APNG_new(void);
#endif
