/* j2c v4: Field (de SprExtractor.java) */
#ifndef J2C_FIELD_H
#define J2C_FIELD_H

typedef struct Field {
    int32_t __cls;
    SprExtractor *j2c_outer;
} Field;

extern int32_t Field_MID_X;
extern int32_t Field_MID_Y;
extern int32_t Field_MID_W;
extern int32_t Field_MID_H;
extern int32_t Field_CROP_X;
extern int32_t Field_CROP_Y;
extern int32_t Field_CROP_W;
extern int32_t Field_CROP_H;
extern int32_t Field_ALPHA;
extern int32_t Field_ROT;

void Field___init(Field *self);
Field *Field_new(SprExtractor *j2c_outer);
#endif
