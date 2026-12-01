package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.view.View;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.view.Gravity;
import java.io.InputStream;
import java.util.ArrayList;
import android.widget.TextView;
import android.graphics.Color;
import android.view.View;
import android.view.ViewGroup;
import android.content.Context;
import android.view.MotionEvent;
import android.graphics.Canvas;

public class SagaCarouselView extends FrameLayout {

    /* =====================
       LISTENERS
       ===================== */

    public interface OnSagaClickListener {
        void onSagaClicked(StoryMenuModels.Saga saga);
    }

    public interface OnEpisodeClickListener {
        void onEpisodeClicked(StoryMenuModels.Episode episode);
    }

    private OnSagaClickListener sagaListener;
    private OnEpisodeClickListener episodeListener;

    /* =====================
       DATA
       ===================== */

    private float offset = 0;
    private ArrayList<StoryMenuModels.Saga> sagas;
    private ArrayList<StoryMenuModels.Episode> episodes;
    private float lastX;
    
    public SagaCarouselView(Context c) {
        super(c);
        setChildrenDrawingOrderEnabled(true);
        setClipChildren(false);
        setClipToPadding(false);
        setClipToOutline(false);
    }
    
    @Override
    protected int getChildDrawingOrder(final int childCount, int i) {
    
        if (childCount == 0) return i;
    
        Integer[] order = new Integer[childCount];
    
        for (int j = 0; j < childCount; j++) {
            order[j] = j;
        }
    
        java.util.Arrays.sort(order, new java.util.Comparator<Integer>() {
            @Override
            public int compare(Integer a, Integer b) {
    
                float diffA = a - offset;
                float diffB = b - offset;
    
                diffA = (diffA + childCount) % childCount;
                if (diffA > childCount / 2f) diffA -= childCount;
    
                diffB = (diffB + childCount) % childCount;
                if (diffB > childCount / 2f) diffB -= childCount;
    
                float distA = Math.abs(diffA);
                float distB = Math.abs(diffB);
    
                return Float.compare(distB, distA); // mais distante desenha primeiro
            }
        });
    
        return order[i];
    }

    /* =====================
       SETTERS
       ===================== */

    public void setOnSagaClickListener(OnSagaClickListener l) {
        this.sagaListener = l;
    }

    public void setOnEpisodeClickListener(OnEpisodeClickListener l) {
        this.episodeListener = l;
    }

    /* =====================
       SAGAS
       ===================== */

    public void setSagas(final ArrayList<StoryMenuModels.Saga> sagas) {
        this.sagas = sagas;
        removeAllViews();
        offset = 0;

        for (int i = 0; i < sagas.size(); i++) {
            final StoryMenuModels.Saga saga = sagas.get(i);
            
            FrameLayout container = new FrameLayout(Utility.activ);

            FrameLayout.LayoutParams lp = new FrameLayout.LayoutParams(
                    dp(220),
                    dp(220)
            );
            lp.gravity = Gravity.CENTER;
            container.setLayoutParams(lp);

            ImageView iv = new ImageView(Utility.activ);
            iv.setImageBitmap(load(saga.image));
            iv.setScaleType(ImageView.ScaleType.FIT_CENTER);
            iv.setLayoutParams(new FrameLayout.LayoutParams(
                    LayoutParams.MATCH_PARENT,
                    LayoutParams.MATCH_PARENT
            ));
            
            TextView tv = new TextView(Utility.activ);
            tv.setText(saga.name);
            tv.setTextColor(Color.WHITE);
            tv.setTextSize(18);
            tv.setGravity(Gravity.CENTER);
            tv.setShadowLayer(8f, 0f, 0f, Color.BLACK);
    
            tv.setLayoutParams(new FrameLayout.LayoutParams(
                    LayoutParams.MATCH_PARENT,
                    LayoutParams.MATCH_PARENT
            ));
            
            container.addView(iv);
            container.addView(tv);

            container.setOnClickListener(new OnClickListener() {
                @Override
                public void onClick(View v) {
            
                    int count = getChildCount();
                    if (count == 0) return;
                    
                    int centerIndex = Math.round(offset);
                    centerIndex = (centerIndex % count + count) % count;
            
                    if (sagaListener != null && centerIndex < sagas.size()) {
                        sagaListener.onSagaClicked(sagas.get(centerIndex));
                    }
                }
            });

            addView(container);
        }
    }

    /* =====================
       EPISODES
       ===================== */

    public void setEpisodes(final ArrayList<StoryMenuModels.Episode> episodes) {
        this.episodes = episodes;
        removeAllViews();
        offset = 0;

        for (int i = 0; i < episodes.size(); i++) {
            final StoryMenuModels.Episode ep = episodes.get(i);
            
            FrameLayout container = new FrameLayout(Utility.activ);

            FrameLayout.LayoutParams lp = new FrameLayout.LayoutParams(
                    dp(220),
                    dp(220)
            );
            lp.gravity = Gravity.CENTER;
            container.setLayoutParams(lp);
            
            ImageView iv = new ImageView(Utility.activ);
            iv.setImageBitmap(load(ep.image));
            iv.setScaleType(ImageView.ScaleType.FIT_CENTER);
            iv.setLayoutParams(new FrameLayout.LayoutParams(
                    LayoutParams.MATCH_PARENT,
                    LayoutParams.MATCH_PARENT
            ));
            
            TextView tv = new TextView(Utility.activ);
            tv.setText(ep.name);
            tv.setTextColor(Color.WHITE);
            tv.setTextSize(18);
            tv.setGravity(Gravity.CENTER);
            tv.setShadowLayer(8f, 0f, 0f, Color.BLACK);
    
            tv.setLayoutParams(new FrameLayout.LayoutParams(
                    LayoutParams.MATCH_PARENT,
                    LayoutParams.MATCH_PARENT
            ));
            
            container.addView(iv);
            container.addView(tv);

            container.setOnClickListener(new OnClickListener() {
                @Override
                public void onClick(View v) {
            
                    int count = getChildCount();
                    if (count == 0) return;
                    
                    int centerIndex = Math.round(offset);
                    centerIndex = (centerIndex % count + count) % count;
            
                    if (episodeListener != null && centerIndex < episodes.size()) {
                        episodeListener.onEpisodeClicked(episodes.get(centerIndex));
                    }
                }
            });
            
            addView(container);
        }
    }

    /* =====================
       DRAW
       ===================== */

    @Override
    protected void dispatchDraw(Canvas canvas) {
    
        float centerX = getWidth() / 2f;
        float centerY = getHeight() / 2f;
    
        // Mantem os cards dentro da largura disponivel, inclusive em telas estreitas.
        float radius = Math.min(dp(250), getWidth() * 0.34f);
    
        int count = getChildCount();
        if (count == 0) return;
    
        for (int i = 0; i < count; i++) {
    
            View v = getChildAt(i);
    
            float angle = (360f / count) * (i - offset);
            double rad = Math.toRadians(angle);
    
            float x = (float) (Math.sin(rad) * radius);
            float y = (float) (Math.cos(rad) * radius * 0.3f);
    
            float diff = i - offset;
            diff = (diff + count) % count;
            if (diff > count / 2f) diff -= count;
            
            float distanceFromCenter = Math.abs(diff);
            
            float scale = 1.2f - (distanceFromCenter * 0.3f);
            if (scale < 0.6f) scale = 0.6f;
            
            float alpha = 1f - (distanceFromCenter * 0.3f);
            if (alpha < 0.3f) alpha = 0.3f;
            
            v.setRotationY((i - offset) * 30f);
            v.setCameraDistance(8000);
                
            v.setX(centerX + x - v.getMeasuredWidth() / 2f);
            v.setY(centerY - y - v.getMeasuredHeight() / 2f);
            v.setPivotX(v.getMeasuredWidth() / 2f);
            v.setPivotY(v.getMeasuredHeight() / 2f);
            v.setScaleX(scale);
            v.setScaleY(scale);
            v.setAlpha(alpha);
        }
    
        super.dispatchDraw(canvas);
    }
    
    @Override
    public boolean onTouchEvent(MotionEvent event) {
    
        switch (event.getAction()) {
    
            case MotionEvent.ACTION_DOWN:
                lastX = event.getX();
                return true;
    
            case MotionEvent.ACTION_MOVE:
                float dx = event.getX() - lastX;
                offset -= dx / 300f;
                lastX = event.getX();
                invalidate();
                int count = getChildCount();
                if (count > 0) {
                    offset = (offset % count + count) % count;
                }
                return true;
    
            case MotionEvent.ACTION_UP:
            case MotionEvent.ACTION_CANCEL:
                snapToNearest();
                return true;
        }
    
        return super.onTouchEvent(event);
    }
    
    private void snapToNearest() {
        int count = getChildCount();
        if (count == 0) return;
    
        float nearest = Math.round(offset);
        offset = nearest;
        invalidate();
    }

    /* =====================
       LOAD
       ===================== */

    private Bitmap load(String p) {
        if (p == null || p.isEmpty()) return null;
    
        try {
            InputStream is = Utility.getFileIn("Config/" + p);
            return BitmapFactory.decodeStream(is);
        } catch (Exception e) {
            return null;
        }
    }
    
    private int dp(int v) {
        return (int)(v * getResources().getDisplayMetrics().density);
    }
}