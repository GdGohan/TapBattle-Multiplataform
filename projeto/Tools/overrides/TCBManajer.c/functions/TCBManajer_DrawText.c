void TCBManajer_DrawText(TCBManajer *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4, const char * var5, int32_t var6, int32_t var7, int32_t var8, int32_t var9, int32_t var10, int32_t var11, int32_t var12) {
    RectF * var14 = StringTexture_drawString(self->stringTexture[var2], var5, var8, var9, var10, var11, 255);
    if ((var14 != NULL)) {
        {
        (TCBManajer_iStringXpos = (((int32_t)(var14->left)) + ((int32_t)(RectF_width(var14)))));
        TCB * var13 = TCBManajer__TaskMake(self, var1, 34, var3);
        (var13->_work[0] = var4);
        (var13->_work[1] = var6);
        (var13->_work[2] = var7);
        (var13->_work[3] = ((int32_t)(var14->left)));
        (var13->_work[4] = ((int32_t)(var14->top)));
        (var13->_work[5] = ((int32_t)(RectF_width(var14))));
        (var13->_work[6] = ((int32_t)(RectF_height(var14))));
        (var13->_work[7] = var12);
        (var13->_work[8] = var2);
        }
    }
}
