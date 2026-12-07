/* j2c v4: AndroidGLModelWithTransform */
#include "j2c_all.h"

void AndroidGLModelWithTransform___init__0(AndroidGLModelWithTransform *self, InputStream * objStream) {
    if (!self) return;
    0;
}

AndroidGLModelWithTransform *AndroidGLModelWithTransform_new__0(InputStream * objStream) {
    AndroidGLModelWithTransform *self = (AndroidGLModelWithTransform *)J2C_OBJECT_CALLOC(1, sizeof(AndroidGLModelWithTransform));
    if (!self) return NULL;
    self->__cls = AndroidGLModelWithTransform_CLSID;
    self->posX = 0;
    self->posY = 0;
    self->posZ = (-5);
    self->rotX = 0;
    self->rotY = 0;
    self->rotZ = 0;
    self->scale = 1.0f;
    AndroidGLModelWithTransform___init__0(self, objStream);
    return self;
}

void AndroidGLModelWithTransform___init__1(AndroidGLModelWithTransform *self, InputStream * objStream, J2CMap * textures) {
    if (!self) return;
    0;
}

AndroidGLModelWithTransform *AndroidGLModelWithTransform_new__1(InputStream * objStream, J2CMap * textures) {
    AndroidGLModelWithTransform *self = (AndroidGLModelWithTransform *)J2C_OBJECT_CALLOC(1, sizeof(AndroidGLModelWithTransform));
    if (!self) return NULL;
    self->__cls = AndroidGLModelWithTransform_CLSID;
    self->posX = 0;
    self->posY = 0;
    self->posZ = (-5);
    self->rotX = 0;
    self->rotY = 0;
    self->rotZ = 0;
    self->scale = 1.0f;
    AndroidGLModelWithTransform___init__1(self, objStream, textures);
    return self;
}

/* completo: 0 TODO */
void AndroidGLModelWithTransform_setPosition(AndroidGLModelWithTransform *self, float x, float y, float z) {
    (self->posX = x);
    (self->posY = y);
    (self->posZ = z);
}

/* completo: 0 TODO */
void AndroidGLModelWithTransform_setRotation(AndroidGLModelWithTransform *self, float x, float y, float z) {
    (self->rotX = x);
    (self->rotY = y);
    (self->rotZ = z);
}

/* completo: 0 TODO */
void AndroidGLModelWithTransform_setScale(AndroidGLModelWithTransform *self, float s) {
    (self->scale = s);
}

/* completo: 0 TODO */
void AndroidGLModelWithTransform_draw(AndroidGLModelWithTransform *self, GL10 * gl) {
    GL10_glPushMatrix();
    GL10_glTranslatef(self->posX, self->posY, self->posZ);
    GL10_glRotatef(self->rotX, 1, 0, 0);
    GL10_glRotatef(self->rotY, 0, 1, 0);
    GL10_glRotatef(self->rotZ, 0, 0, 1);
    GL10_glScalef(self->scale, self->scale, self->scale);
    AndroidGLModel_draw(self, gl);
    GL10_glPopMatrix();
}

