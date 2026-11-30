/* j2c v4: SubMesh (de AndroidGLModel.java) */
#ifndef J2C_SUBMESH_H
#define J2C_SUBMESH_H

typedef struct SubMesh {
    int32_t __cls;
    FloatBuffer * vertexBuffer;
    FloatBuffer * texBuffer;
    FloatBuffer * normalBuffer;
    ShortBuffer * indexBuffer;
    int32_t indexCount;
    AndroidGLTexture * texture;
} SubMesh;


void SubMesh___init(SubMesh *self);
SubMesh *SubMesh_new(void);
void SubMesh_draw(SubMesh *self, GL10 * gl);
#endif
