/* j2c v4: AndroidGLModel */
#include "j2c_all.h"

const char * AndroidGLModel_TAG;
void AndroidGLModel___init__0(AndroidGLModel *self, InputStream * objStream) {
    if (!self) return;
    (self->context = Utility_activ);
    AndroidGLModel_loadOBJ(self, objStream);
}

AndroidGLModel *AndroidGLModel_new__0(InputStream * objStream) {
    AndroidGLModel *self = (AndroidGLModel *)J2C_OBJECT_CALLOC(1, sizeof(AndroidGLModel));
    if (!self) return NULL;
    self->__cls = AndroidGLModel_CLSID;
    self->subMeshes = J2CList_new();
    self->materialTextures = J2CMap_new();
    AndroidGLModel___init__0(self, objStream);
    return self;
}

void AndroidGLModel___init__1(AndroidGLModel *self, InputStream * objStream, J2CMap * textures) {
    if (!self) return;
    (self->context = Utility_activ);
    if ((textures != NULL)) {
        (self->materialTextures = textures);
    }
    AndroidGLModel_loadOBJ(self, objStream);
}

AndroidGLModel *AndroidGLModel_new__1(InputStream * objStream, J2CMap * textures) {
    AndroidGLModel *self = (AndroidGLModel *)J2C_OBJECT_CALLOC(1, sizeof(AndroidGLModel));
    if (!self) return NULL;
    self->__cls = AndroidGLModel_CLSID;
    self->subMeshes = J2CList_new();
    self->materialTextures = J2CMap_new();
    AndroidGLModel___init__1(self, objStream, textures);
    return self;
}

/* parcial: 3 TODO */
void AndroidGLModel_loadOBJ(AndroidGLModel *self, InputStream * input) {
    BufferedReader * reader = BufferedReader_new(InputStreamReader_new(input, NULL));
    J2CList * vList = J2CList_new();
    J2CList * vtList = J2CList_new();
    SubMesh * currentMesh = SubMesh_new();
    J2CList * vertices = J2CList_new();
    J2CList * texCoords = J2CList_new();
    J2CList * indices = J2CList_new();
    const char * line = NULL;
    int32_t indexCounter = 0;
    while (((line = BufferedReader_readLine(reader)) != NULL)) {
        {
        (line = Str_trim(line));
        if ((Str_isEmpty(line) || Str_startsWith(line, "#"))) {
            continue;
        }
        if (Str_startsWith(line, "v ")) {
            {
            const char * * p = Str_split(line, "\\s+");
            if ((J2C_ALEN(p) >= 4)) {
                {
                J2CList_add(vList, (void *)(J2C_ARRLIT(float, 3, ((float)(J2C_parseFloat((const char *)(p[1])))), ((float)(J2C_parseFloat((const char *)(p[2])))), ((float)(J2C_parseFloat((const char *)(p[3])))))));
                }
            }
            }
        } else if (Str_startsWith(line, "vt ")) {
            {
            const char * * p = Str_split(line, "\\s+");
            if ((J2C_ALEN(p) >= 3)) {
                {
                J2CList_add(vtList, (void *)(J2C_ARRLIT(float, 2, ((float)(J2C_parseFloat((const char *)(p[1])))), (1.0f - ((float)(J2C_parseFloat((const char *)(p[2]))))))));
                }
            }
            }
        } else if (Str_startsWith(line, "mtllib ")) {
            {
            const char * mtlName = Str_trim(Str_sub(line, 7));
            {
                J2CExFrame j2c_tf1;
                static const int32_t j2c_tc1[] = { J2C_EX_Exception };
                J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                if (setjmp(j2c_tf1.jb) == 0) {
                    InputStream * mtlStream = FileInputStream_new(AndroidData_getFile(self->context, mtlName));
                    J2CMap * m = MTLParser_loadMTL(self->context, mtlStream);
                    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(J2C_TODO("Map.entrySet")); j2c_iNone++) {
                        Entry * e = (Entry *)J2CList_get(J2C_TODO("Map.entrySet"), j2c_iNone);
                        {
                        if ((!J2CMap_has(self->materialTextures, ((const void *)(J2C_TODO("metodo inexistente", "Entry.getKey")))))) {
                            {
                            J2CMap_putK(self->materialTextures, ((const void *)((void *)(J2C_TODO("metodo inexistente", "Entry.getKey")))), (void *)((void *)(J2C_TODO("metodo inexistente", "Entry.getValue"))), J2C_K_STR);
                            }
                        }
                        }
                    }
                    J2C_ex_pop(&j2c_tf1);
                } else {
                    void *j2c_te1 = j2c_tf1.exc;
                    if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                        void * e = j2c_te1;
                        (void)e;
                        Log_w(AndroidGLModel_TAG, J2C_concat(J2C_concat(J2C_concat("mtllib load falhou: ", mtlName), " -> "), J2C_ex_toString(e)));
                    }
                }
            }
            }
        } else if (Str_startsWith(line, "usemtl ")) {
            {
            if ((!(J2CList_size(vertices) == 0))) {
                {
                AndroidGLModel_buildSubMesh(self, currentMesh, vertices, texCoords, indices);
                J2CList_add(self->subMeshes, (void *)(currentMesh));
                J2CList_clear(vertices);
                J2CList_clear(texCoords);
                J2CList_clear(indices);
                (indexCounter = 0);
                (currentMesh = SubMesh_new());
                }
            }
            const char * currentMaterial = Str_trim(Str_sub(line, 7));
            (currentMesh->texture = ((AndroidGLTexture *)(J2CMap_get(self->materialTextures, ((const void *)(currentMaterial))))));
            }
        } else if (Str_startsWith(line, "f ")) {
            {
            const char * * p = Str_split(line, "\\s+");
            if ((J2C_ALEN(p) < 4)) {
                continue;
            }
            for (int32_t i = 1; (i <= 3); (i++)) {
                {
                const char * * idx = Str_split(p[i], "/");
                int32_t vIndex = (((int32_t)(J2C_parseIntRadix((const char *)(idx[0]), (int32_t)(10)))) - 1);
                int32_t tIndex = (((J2C_ALEN(idx) > 1) && (!Str_isEmpty(idx[1]))) ? (((int32_t)(J2C_parseIntRadix((const char *)(idx[1]), (int32_t)(10)))) - 1) : (-1));
                float * v = ((float *)(J2CList_get(vList, vIndex)));
                J2CList_add(vertices, J2C_boxf(v[0]));
                J2CList_add(vertices, J2C_boxf(v[1]));
                J2CList_add(vertices, J2C_boxf(v[2]));
                if (((tIndex >= 0) && (tIndex < J2CList_size(vtList)))) {
                    {
                    float * uv = ((float *)(J2CList_get(vtList, tIndex)));
                    J2CList_add(texCoords, J2C_boxf(uv[0]));
                    J2CList_add(texCoords, J2C_boxf(uv[1]));
                    }
                } else {
                    {
                    J2CList_add(texCoords, J2C_boxf(0.0f));
                    J2CList_add(texCoords, J2C_boxf(0.0f));
                    }
                }
                J2CList_add(indices, J2C_box(((int16_t)(indexCounter))));
                (indexCounter++);
                }
            }
            }
        }
        }
    }
    if (((!(J2CList_size(vertices) == 0)) || (currentMesh->texture != NULL))) {
        {
        AndroidGLModel_buildSubMesh(self, currentMesh, vertices, texCoords, indices);
        J2CList_add(self->subMeshes, (void *)(currentMesh));
        }
    }
    BufferedReader_close(reader);
}

/* completo: 0 TODO */
void AndroidGLModel_buildSubMesh(AndroidGLModel *self, SubMesh * mesh, J2CList * verts, J2CList * uvs, J2CList * idx) {
    (mesh->vertexBuffer = AndroidGLModel_makeFloatBuffer(self, verts));
    (mesh->texBuffer = AndroidGLModel_makeFloatBuffer(self, uvs));
    (mesh->indexBuffer = AndroidGLModel_makeShortBuffer(self, idx));
    (mesh->indexCount = J2CList_size(idx));
    float * normals = AndroidGLModel_generateNormals(self, verts);
    (mesh->normalBuffer = AndroidGLModel_makeFloatBufferFromArray(self, normals));
}

/* completo: 0 TODO */
float * AndroidGLModel_generateNormals(AndroidGLModel *self, J2CList * v) {
    if (((v == NULL) || (J2CList_size(v) < 9))) {
        return J2C_NEWARR(float, 0);
    }
    float * n = J2C_NEWARR(float, J2CList_size(v));
    for (int32_t i = 0; (i < J2CList_size(v)); (i += 9)) {
        {
        float x1 = J2C_unboxf(J2CList_get(v, i));
        float y1 = J2C_unboxf(J2CList_get(v, (i + 1)));
        float z1 = J2C_unboxf(J2CList_get(v, (i + 2)));
        float x2 = J2C_unboxf(J2CList_get(v, (i + 3)));
        float y2 = J2C_unboxf(J2CList_get(v, (i + 4)));
        float z2 = J2C_unboxf(J2CList_get(v, (i + 5)));
        float x3 = J2C_unboxf(J2CList_get(v, (i + 6)));
        float y3 = J2C_unboxf(J2CList_get(v, (i + 7)));
        float z3 = J2C_unboxf(J2CList_get(v, (i + 8)));
        float ux = (x2 - x1);
        float uy = (y2 - y1);
        float uz = (z2 - z1);
        float vx = (x3 - x1);
        float vy = (y3 - y1);
        float vz = (z3 - z1);
        float nx = ((uy * vz) - (uz * vy));
        float ny = ((uz * vx) - (ux * vz));
        float nz = ((ux * vy) - (uy * vx));
        float len = ((float)(sqrt((((nx * nx) + (ny * ny)) + (nz * nz)))));
        if ((len != 0.0f)) {
            {
            (nx /= len);
            (ny /= len);
            (nz /= len);
            }
        }
        for (int32_t j = 0; (j < 3); (j++)) {
            {
            (n[(i + (j * 3))] = nx);
            (n[((i + (j * 3)) + 1)] = ny);
            (n[((i + (j * 3)) + 2)] = nz);
            }
        }
        }
    }
    return n;
}

/* parcial: 2 TODO */
FloatBuffer * AndroidGLModel_makeFloatBuffer(AndroidGLModel *self, J2CList * list) {
    if ((list == NULL)) {
        return NULL;
    }
    ByteBuffer * bb = ByteBuffer_order(ByteBuffer_allocateDirect((J2CList_size(list) * 4)), J2C_TODO("metodo de objeto sem tipo", "nativeOrder"));
    FloatBuffer * fb = ByteBuffer_asFloatBuffer(bb);
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
        void * f = (void *)J2CList_get(list, j2c_iNone);
        FloatBuffer_put(fb, J2C_unboxf(f));
    }
    FloatBuffer_positionSet(fb, 0);
    return fb;
}

/* parcial: 2 TODO */
FloatBuffer * AndroidGLModel_makeFloatBufferFromArray(AndroidGLModel *self, float * arr) {
    if ((arr == NULL)) {
        return NULL;
    }
    ByteBuffer * bb = ByteBuffer_order(ByteBuffer_allocateDirect((J2C_ALEN(arr) * 4)), J2C_TODO("metodo de objeto sem tipo", "nativeOrder"));
    FloatBuffer * fb = ByteBuffer_asFloatBuffer(bb);
    FloatBuffer_putArray(fb, arr);
    FloatBuffer_positionSet(fb, 0);
    return fb;
}

/* parcial: 4 TODO */
ShortBuffer * AndroidGLModel_makeShortBuffer(AndroidGLModel *self, J2CList * list) {
    if ((list == NULL)) {
        return NULL;
    }
    ByteBuffer * bb = ByteBuffer_order(ByteBuffer_allocateDirect((J2CList_size(list) * 2)), J2C_TODO("metodo de objeto sem tipo", "nativeOrder"));
    ShortBuffer * sb = ByteBuffer_asShortBuffer(bb);
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
        void * s = (void *)J2CList_get(list, j2c_iNone);
        J2C_TODO("API externa sem esse metodo", "ShortBuffer.put");
    }
    J2C_TODO("API externa sem esse metodo", "ShortBuffer.position");
    return sb;
}

/* completo: 0 TODO */
void AndroidGLModel_draw(AndroidGLModel *self, GL10 * gl) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(self->subMeshes); j2c_iNone++) {
        SubMesh * mesh = (SubMesh *)J2CList_get(self->subMeshes, j2c_iNone);
        {
        if ((mesh->texture != NULL)) {
            {
            if (AndroidGLTexture_isGIF(mesh->texture)) {
                AndroidGLTexture_updateGIFFrame(mesh->texture, gl);
            }
            if (AndroidGLTexture_isAPNG(mesh->texture)) {
                AndroidGLTexture_updateAPNGFrame(mesh->texture, gl);
            }
            glEnable(3553);
            glBindTexture(3553, AndroidGLTexture_GetImage(mesh->texture));
            }
        } else {
            {
            glDisable(3553);
            }
        }
        SubMesh_draw(mesh, gl);
        }
    }
}

/* completo: 0 TODO */
AndroidGLModelWithTransform * AndroidGLModel_createModel(Context * context, const char * objPath, const char * mtlPath, float x, float y, float z, float rotX, float rotY, float rotZ, float scale) {
    InputStream * objStream = FileInputStream_new(AndroidData_getFile(context, objPath));
    J2CMap * textures = NULL;
    if (((mtlPath != NULL) && (!Str_isEmpty(mtlPath)))) {
        {
        InputStream * mtlStream = FileInputStream_new(AndroidData_getFile(context, mtlPath));
        (textures = MTLParser_loadMTL(context, mtlStream));
        }
    }
    AndroidGLModelWithTransform * model;
    if ((textures != NULL)) {
        (model = AndroidGLModelWithTransform_new__1(objStream, textures));
    } else {
        (model = AndroidGLModelWithTransform_new__0(objStream));
    }
    AndroidGLModelWithTransform_setPosition(model, x, y, z);
    AndroidGLModelWithTransform_setRotation(model, rotX, rotY, rotZ);
    AndroidGLModelWithTransform_setScale(model, scale);
    return model;
}

void AndroidGLModel__clinit(void) {
    AndroidGLModel_TAG = "AndroidGLModel";
}

