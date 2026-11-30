void GL20_glDrawElements__0(GL20 *self, int32_t mode, int32_t count, int32_t type, Buffer * indices) {
    if (((indices == NULL) || (count <= 0))) {
        return;
    }
    Buffer * idx = indices;
    int32_t t = type;
    if (J2C_isinst((const void *)(indices), (int32_t)(0))) {
        {
        IntBuffer * ib = ((IntBuffer *)(indices));
        ShortBuffer * sb = J2C_TODO("API externa sem esse metodo", "ByteBuffer.asShortBuffer");
        int32_t p = IntBuffer_position(ib);
        for (int32_t i = 0; (i < count); (i++)) {
            {
            int32_t v = IntBuffer_get(ib, (p + i));
            if (((v < 0) || (v > 0xFFFF))) {
                {
                Log_w(GL20_TAG, "glDrawElements: indice > 65535 ignorado");
                return;
                }
            }
            J2C_TODO("metodo de objeto externo", "ShortBuffer.put");
            }
        }
        J2C_TODO("metodo de objeto externo", "ShortBuffer.position");
        (idx = sb);
        (t = 5123);
        }
    }
    int32_t * prev = GL20_beginDraw(self);
    J2C_TODO("metodo de objeto sem tipo", "glDrawElements");
    GL20_endDraw(self, prev);
}
