/* j2c v4: SubMesh */
#include "j2c_all.h"

void SubMesh___init(SubMesh *self) {
    if (!self) return;
}

SubMesh *SubMesh_new(void) {
    SubMesh *self = (SubMesh *)J2C_OBJECT_CALLOC(1, sizeof(SubMesh));
    if (!self) return NULL;
    self->__cls = SubMesh_CLSID;
    SubMesh___init(self);
    return self;
}

/* completo: 0 TODO */
void SubMesh_draw(SubMesh *self, GL10 * gl) {
    if ((self->texture != NULL)) {
        {
        glEnable(3553);
        glBindTexture(3553, AndroidGLTexture_GetImage(self->texture));
        }
    } else {
        {
        glDisable(3553);
        }
    }
    GL10_glEnableClientState(32884);
    GL10_glEnableClientState(32888);
    GL10_glEnableClientState(32885);
    glEnable(2896);
    glEnable(16384);
    float * ambient = J2C_ARRLIT(float, 4, 0.2f, 0.2f, 0.2f, 1.0f);
    float * diffuse = J2C_ARRLIT(float, 4, 0.9f, 0.9f, 0.9f, 1.0f);
    float * pos = J2C_ARRLIT(float, 4, 0.0f, 0.0f, 5.0f, 1.0f);
    GL10_glLightfvOffset(16384, 4608, ambient, 0);
    GL10_glLightfvOffset(16384, 4609, diffuse, 0);
    GL10_glLightfvOffset(16384, 4611, pos, 0);
    GL10_glVertexPointer(3, 5126, 0, self->vertexBuffer);
    GL10_glTexCoordPointer(2, 5126, 0, self->texBuffer);
    GL10_glNormalPointer(5126, 0, self->normalBuffer);
    GL10_glDrawElements(4, self->indexCount, 5123, self->indexBuffer);
    GL10_glDisableClientState(32884);
    GL10_glDisableClientState(32888);
    GL10_glDisableClientState(32885);
    glDisable(2896);
}

