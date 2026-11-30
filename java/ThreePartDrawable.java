package com.gdgohan.tapbattle.apk;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.ColorFilter;
import android.graphics.Paint;
import android.graphics.Rect;
import android.graphics.drawable.Drawable;

public class ThreePartDrawable extends Drawable {
    public final Bitmap left;
    public final Bitmap center;
    public final Bitmap right;
    public final Rect tmp = new Rect();
    public final Paint paint = new Paint(Paint.FILTER_BITMAP_FLAG);
    public ColorFilter colorFilter;

    public ThreePartDrawable(Bitmap left, Bitmap center, Bitmap right) {
        this.left = left;
        this.center = center;
        this.right = right;
    }
    
    public Bitmap[] getBp() {
        return new Bitmap[]{left, center, right};
    }

    @Override
    public void draw(Canvas canvas) {
        int w = getBounds().width();
        int h = getBounds().height();

        int leftW = left != null ? left.getWidth() * h / left.getHeight() : 0;
        int rightW = right != null ? right.getWidth() * h / right.getHeight() : 0;

        paint.setColorFilter(colorFilter); // aplica filtro

        if (left != null) {
            tmp.set(0, 0, leftW, h);
            canvas.drawBitmap(left, null, tmp, paint);
        }

        if (right != null) {
            tmp.set(w - rightW, 0, w, h);
            canvas.drawBitmap(right, null, tmp, paint);
        }

        if (center != null) {
            int cx0 = leftW;
            int cx1 = Math.max(leftW, w - rightW);
            if (cx1 > cx0) {
                tmp.set(cx0, 0, cx1, h);
                canvas.drawBitmap(center, null, tmp, paint);
            }
        }
    }

    @Override
    public void setAlpha(int alpha) {
        paint.setAlpha(alpha);
        invalidateSelf();
    }

    @Override
    public void setColorFilter(ColorFilter colorFilter) {
        this.colorFilter = colorFilter;
        invalidateSelf();
    }

    @Override
    public int getOpacity() {
        return android.graphics.PixelFormat.TRANSLUCENT;
    }
}