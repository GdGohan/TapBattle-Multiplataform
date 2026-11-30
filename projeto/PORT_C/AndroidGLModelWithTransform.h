/* j2c v4: AndroidGLModelWithTransform (de AndroidGLModel.java) */
#ifndef J2C_ANDROIDGLMODELWITHTRANSFORM_H
#define J2C_ANDROIDGLMODELWITHTRANSFORM_H

typedef struct AndroidGLModelWithTransform {
    int32_t __cls;
    Context * context;
    J2CList * subMeshes;
    J2CMap * materialTextures;
    float posX;
    float posY;
    float posZ;
    float rotX;
    float rotY;
    float rotZ;
    float scale;
} AndroidGLModelWithTransform;


void AndroidGLModelWithTransform___init__0(AndroidGLModelWithTransform *self, InputStream * objStream);
AndroidGLModelWithTransform *AndroidGLModelWithTransform_new__0(InputStream * objStream);
void AndroidGLModelWithTransform___init__1(AndroidGLModelWithTransform *self, InputStream * objStream, J2CMap * textures);
AndroidGLModelWithTransform *AndroidGLModelWithTransform_new__1(InputStream * objStream, J2CMap * textures);
void AndroidGLModelWithTransform_setPosition(AndroidGLModelWithTransform *self, float x, float y, float z);
void AndroidGLModelWithTransform_setRotation(AndroidGLModelWithTransform *self, float x, float y, float z);
void AndroidGLModelWithTransform_setScale(AndroidGLModelWithTransform *self, float s);
void AndroidGLModelWithTransform_draw(AndroidGLModelWithTransform *self, GL10 * gl);
#endif
