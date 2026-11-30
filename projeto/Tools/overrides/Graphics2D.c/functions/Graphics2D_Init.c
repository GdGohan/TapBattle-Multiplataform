void Graphics2D_Init(Graphics2D *self) {
    if ((!self->_Init)) {
        {
        (self->iBindID = (-1));
        (self->iRed = 0);
        (self->iGreen = 0);
        (self->iBlue = 0);
        (self->iAlpha = 0);
        (self->iGlRed = 0);
        (self->iGlGreen = 0);
        (self->iGlBlue = 0);
        (self->iGlAlpha = 0);
        (self->iIndexCount = 0);
        (self->iIndexPos = 0);
        (self->_vertexindex = J2C_NEWARR(int8_t, 190));
        (self->_indexBuffer = ByteBuffer_allocateDirect(190));
        (self->_vertex = J2C_NEWARR2(int16_t, Graphics2D_BUFFER_PLAN_MAX, Graphics2D_BUFFER_SIZE_MAX));
        (self->_vertexBuffer = J2C_NEWARR(ShortBuffer *, Graphics2D_BUFFER_PLAN_MAX));
        (self->_coord = J2C_NEWARR2(float, Graphics2D_BUFFER_PLAN_MAX, Graphics2D_BUFFER_SIZE_MAX));
        (self->_coordBuffer = J2C_NEWARR(FloatBuffer *, Graphics2D_BUFFER_PLAN_MAX));
        (self->_color = J2C_NEWARR2(float, Graphics2D_BUFFER_PLAN_MAX, Graphics2D_BUFFER_SIZE_MAX));
        (self->_colorBuffer = J2C_NEWARR(FloatBuffer *, Graphics2D_BUFFER_PLAN_MAX));
        (self->_vertexWork = J2C_NEWARR(float, 8));
        (self->iVertexCount = 0);
        (self->iCoordCount = 0);
        (self->iColorCount = 0);
        (self->iPrimitiveType = (-1));
        (self->iDrawMode = (-1));
        (self->_scal = J2C_NEWARR(int32_t, 3));
        (self->_translate = J2C_NEWARR(int32_t, 3));
        (self->_pushMatrix = 0);
        (self->_viewport = J2C_NEWARR(int32_t, 4));
        for (int32_t i = 0; (i < Graphics2D_BUFFER_PLAN_MAX); (i++)) {
            {
            if ((self->_vertexBuffer[i] == NULL)) {
                {
                ByteBuffer * bb = ByteBuffer_allocateDirect((J2C_ALEN(self->_vertex[i]) * 2));
                ByteBuffer_order(bb, 0);
                (self->_vertexBuffer[i] = ByteBuffer_asShortBuffer(bb));
                self->_vertexBuffer[i]->pos = 0;
                }
            }
            if ((self->_coordBuffer[i] == NULL)) {
                {
                ByteBuffer * bb2 = ByteBuffer_allocateDirect((J2C_ALEN(self->_coord[i]) * 4));
                ByteBuffer_order(bb2, 0);
                (self->_coordBuffer[i] = ByteBuffer_asFloatBuffer(bb2));
                FloatBuffer_positionSet(self->_coordBuffer[i], 0);
                }
            }
            if ((self->_colorBuffer[i] == NULL)) {
                {
                ByteBuffer * bb3 = ByteBuffer_allocateDirect((J2C_ALEN(self->_color[i]) * 4));
                ByteBuffer_order(bb3, 0);
                (self->_colorBuffer[i] = ByteBuffer_asFloatBuffer(bb3));
                FloatBuffer_positionSet(self->_colorBuffer[i], 0);
                }
            }
            }
        }
        (self->_scal[0] = 100);
        (self->_scal[1] = 100);
        (self->_scal[2] = 100);
        (self->_translate[0] = 0);
        (self->_translate[1] = 0);
        (self->_translate[2] = 0);
        (self->_viewport[0] = 0);
        (self->_viewport[1] = 0);
        (self->_viewport[2] = 0);
        (self->_viewport[3] = 0);
        GLMatrix_setIdentityM(self->_currentModelMatrix, 0);
        GLMatrix_setIdentityM(self->_currentModelMatrix, 0);
        GLMatrix_setIdentityM(self->_currentModelMatrix, 0);
        (self->_Init = true);
        }
    }
}
