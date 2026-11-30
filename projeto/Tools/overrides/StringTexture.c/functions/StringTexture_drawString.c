RectF * StringTexture_drawString(StringTexture *self, const char * str, int32_t size, int32_t r, int32_t g, int32_t b, int32_t a) {
    RectF * rectF = (RectF *)J2C_OBJECT_CALLOC(1, sizeof(RectF));
    if (rectF == NULL) return NULL;
    if ((self->ypos >= 512)) {
        {
        return NULL;
        }
    }
    if ((self->newfont && BitmapTextRenderer_canRender(self->renderer, str))) {
        {
        BitmapTextRenderer_setY(self->renderer, self->ypos);
        RectF * bmpRect = BitmapTextRenderer_drawString(self->renderer, str, size, r, g, b, a);
        float width = BitmapTextRenderer_textWidth(self->renderer, str, size);
        float height = (bmpRect != NULL) ? RectF_height(bmpRect) : Paint_getFontMetrics(self->paint, NULL);
        RectF_set(rectF, 0.0f, self->ypos, width, self->ypos + height);
        (self->ypos += height);
        (self->drawCount++);
        return rectF;
        }
    }
    Paint_setTextSize(self->paint, size);
    Paint_setAntiAlias(self->paint, true);
    Paint_setARGB(self->paint, a, r, g, b);
    Paint_setStyle(self->paint, Paint_Style_FILL);
    Paint_FontMetrics * fontMetrics = (Paint_FontMetrics *)Paint_getFontMetricsObject(self->paint);
    int32_t ceilTop = (int32_t)ceil(fontMetrics ? fontMetrics->top : -12.0f);
    int32_t ceilBottom = (int32_t)ceil(fontMetrics ? fontMetrics->bottom : 4.0f);
    Canvas_drawText(self->canvas, str, 0.0f, (self->ypos - ceilTop), self->paint);
    float f = 0.0f;
    float * widths = J2C_NEWARR(float, Str_len(str));
    Paint_getTextWidths(self->paint, str, widths);
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(widths); j2c_iNone++) {
        float w = widths[j2c_iNone];
        {
        (f += w);
        }
    }
    RectF_set(rectF, 0.0f, self->ypos, f, self->ypos + fabsf((float)ceilTop) + fabsf((float)ceilBottom));
    (self->ypos += (fabs(ceilTop) + fabs(ceilBottom)));
    (self->drawCount++);
    return rectF;
}
