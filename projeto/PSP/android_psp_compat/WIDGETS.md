# Levantamento de widgets (parte 5) — o que o java__1_.zip realmente usa

Fonte: imports e chamadas de método nos 142 arquivos .java. Números = ocorrências.

## Classes (arquivos que as importam)
Activity 33 · View 32 · TextView 22 · Toast 19 · LinearLayout 18 · ViewGroup 16 · Gravity 14 · AlertDialog 14 · ListView 13 · FrameLayout 13 · ImageView 11 · WindowManager 11 · Dialog 11 · Button 10 · ArrayAdapter 10 · AdapterView 9 · VideoView 8 · Drawable 8 · RelativeLayout 6 · GradientDrawable 6 · EditText 4 · BitmapDrawable 4 · SeekBar 3 · ProgressDialog 3 · HorizontalScrollView 2 · StateListDrawable 2 · ScrollView/Switch/Spinner/ImageButton 1 cada.

## Núcleo realmente chamado
* **View**: setVisibility (VISIBLE/INVISIBLE/GONE), setOnClickListener (52), setOnTouchListener, setOnKeyListener, setOnGenericMotionListener, setBackground/BackgroundColor/BackgroundResource, setPadding, setLayoutParams/getLayoutParams, setAlpha, setScaleX/Y, setPivotX/Y, setTranslationX, setX/Y, setRotationY, setTag/getTag, setId/findViewById, getLocationInWindow, post/postDelayed, **animate()** (ViewPropertyAnimator), setClickable/Focusable, requestFocus.
* **LinearLayout** (orientation, gravity, LayoutParams com peso), **FrameLayout** (LayoutParams + gravity), **RelativeLayout** (ALIGN_PARENT_*, CENTER_*, BELOW), **ScrollView/HorizontalScrollView** (smoothScrollTo).
* **TextView/Button**: setText, setTextColor, setTextSize, setGravity, setPadding, setShadowLayer, setTypeface, setSingleLine, setMinWidth/Height, compound drawable, setEnabled.
* **ImageView**: setImageBitmap/Drawable, ScaleType FIT_CENTER/FIT_XY/CENTER_CROP, setAdjustViewBounds.
* **ListView + ArrayAdapter/BaseAdapter**: setAdapter, setOnItemClickListener, getCheckedItemPositions, notifyDataSetChanged, divider, selector, smoothScrollToPosition.
* **SeekBar** (setMax/setProgress/OnSeekBarChangeListener), **EditText** (getText, setHint, TYPE_CLASS_NUMBER).
* **Dialog / AlertDialog.Builder / ProgressDialog**: show, dismiss, setCancelable, setContentView.
* **Drawables**: GradientDrawable (cor, cantos arredondados, stroke), BitmapDrawable, StateListDrawable.
* Ignoráveis no PSP: SYSTEM_UI_FLAG_* (14×), WindowManager.LayoutParams flags, Window/WindowInsets.

## Onde pesa (linhas): NewMenu 1983 · ExtraModes 1130 · StoryMode 1150 · MenuKit 1070 · CharStore 811 · OnlineStoreActivity 610 · MusicMenu 597 · SagaCarouselView 336

## Proposta de mini-toolkit (ap_ui)
1. Árvore View com measure/layout/draw, desenhada no `Canvas` por software e enviada como 1 textura 512×512 só quando houver `invalidate()`.
2. Layouts: Linear (peso/gravity), Frame (gravity), Relative (regras acima), Scroll.
3. Leafs: TextView, Button, ImageView, SeekBar, ListView(+Adapter), EditText (teclado via utilitário OSK do PSP — modal).
4. Drawables: Gradient, Bitmap, StateList (pressed), NinePatch (já existe).
5. Dialog/AlertDialog/ProgressDialog como pilha de overlays; Toast já existe.
6. Entrada: cursor virtual (já existe) + navegação por D-pad/foco.
7. `animate()` sobre ValueAnimator (já existe).

## Status
Implementado em `src/ui_*.c` (51 testes no PC). Pendências: Spinner/Switch/ImageButton (1 uso cada), GridView, VideoView.
