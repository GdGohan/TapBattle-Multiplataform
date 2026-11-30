/* j2c v4: AndroidGLModel (de AndroidGLModel.java) */
#ifndef J2C_ANDROIDGLMODEL_H
#define J2C_ANDROIDGLMODEL_H

typedef struct AndroidGLModel {
    int32_t __cls;
    Context * context;
    J2CList * subMeshes;
    J2CMap * materialTextures;
} AndroidGLModel;

extern const char * AndroidGLModel_TAG;

void AndroidGLModel___init__0(AndroidGLModel *self, InputStream * objStream);
AndroidGLModel *AndroidGLModel_new__0(InputStream * objStream);
void AndroidGLModel___init__1(AndroidGLModel *self, InputStream * objStream, J2CMap * textures);
AndroidGLModel *AndroidGLModel_new__1(InputStream * objStream, J2CMap * textures);
void AndroidGLModel_loadOBJ(AndroidGLModel *self, InputStream * input);
void AndroidGLModel_buildSubMesh(AndroidGLModel *self, SubMesh * mesh, J2CList * verts, J2CList * uvs, J2CList * idx);
float * AndroidGLModel_generateNormals(AndroidGLModel *self, J2CList * v);
FloatBuffer * AndroidGLModel_makeFloatBuffer(AndroidGLModel *self, J2CList * list);
FloatBuffer * AndroidGLModel_makeFloatBufferFromArray(AndroidGLModel *self, float * arr);
ShortBuffer * AndroidGLModel_makeShortBuffer(AndroidGLModel *self, J2CList * list);
void AndroidGLModel_draw(AndroidGLModel *self, GL10 * gl);
AndroidGLModelWithTransform * AndroidGLModel_createModel(Context * context, const char * objPath, const char * mtlPath, float x, float y, float z, float rotX, float rotY, float rotZ, float scale);
void AndroidGLModel__clinit(void);
#endif
