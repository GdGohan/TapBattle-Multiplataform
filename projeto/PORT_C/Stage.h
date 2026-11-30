/* j2c v4: Stage (de MenuStage.java) */
#ifndef J2C_STAGE_H
#define J2C_STAGE_H

typedef struct Stage {
    int32_t __cls;
    int32_t id;
    const char * name;
    File * image;
} Stage;


void Stage___init(Stage *self, int32_t id, const char * name, File * image);
Stage *Stage_new(int32_t id, const char * name, File * image);
#endif
