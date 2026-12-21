package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.Color;
import android.graphics.drawable.BitmapDrawable;
import android.graphics.drawable.Drawable;
import android.graphics.drawable.GradientDrawable;
import android.util.Log;
import android.view.GestureDetector;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.TextView;

import java.io.File;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

/**
 * Menu de escolha de cenário (Versus / Treino).
 *
 * É um carrossel: cada clique nas setas troca a imagem E o cenário selecionado ao mesmo tempo
 * (não existe mais a lista separada). Cenário sem imagem usa a imagem padrão.
 *
 * Arquivos usados (pasta do jogo):
 *   Config/BackNo.dac   linhas "$BACK_:ID=Nome"  ou  "$BACK_:ID=Nome|arquivo.png"
 *   Back/               imagens de prévia
 *   Back/default.png    imagem padrão (opcional; senão usa o drawable "back" do app)
 *   select_stage.ogg    som ao abrir (opcional)
 *
 * Qual imagem pertence a qual cenário:
 *   1) "|arquivo.png" na linha do .dac, se existir;
 *   2) senão, a N-ésima imagem da pasta (ordem natural: back2 antes de back10) vale para o
 *      N-ésimo cenário do .dac. Acabaram as imagens, cenário usa a padrão.
 *
 * Uso pelo jogo (compatível com o código antigo):
 *   MenuStage.MBackno(ctx);  MenuStage.await();  if (MenuStage.iBackNoS != -1) ...
 * iBackNoS fica em -1 quando o jogador cancela (aí vale o cenário padrão do personagem).
 */
// "extends Activity" é mantido só por compatibilidade com o AndroidManifest/classe antiga.
public final class MenuStage extends Activity {
    private static final String TAG = "MenuStage";

    public volatile static int iBackNoS = -1;
    public volatile static boolean mshow3 = true;

    private static final MenuKit.Gate gate = new MenuKit.Gate();

    /** Bloqueia a thread do jogo até o menu fechar (substitui o laço vazio com mshow3). */
    public static void await() {
        gate.await();
    }

    public static void MBackno(final Context context) {
        iBackNoS = -1;
        mshow3 = true;
        gate.begin(); // síncrono: quando este método retorna, o jogo já pode esperar
        MenuKit.runOnUi(new Runnable() {
            @Override public void run() {
                try {
                    new Carousel(context).show();
                } catch (Throwable t) {
                    Log.e(TAG, "Falha ao abrir o menu de cenário", t);
                    complete(-1);
                }
            }
        });
    }

    private static void complete(int stageId) {
        iBackNoS = stageId; // primeiro o resultado...
        mshow3 = false;     // ...depois libera quem espera
        gate.end();
    }

    // =================================================================================

    private static final class Stage {
        final int id;
        final String name;
        final File image; // null = usa a padrão

        Stage(int id, String name, File image) {
            this.id = id;
            this.name = name;
            this.image = image;
        }
    }

    private static final class Carousel {
        private final Context ctx;
        private final MenuKit.ImageLoader loader;
        private final List<Stage> stages = new ArrayList<Stage>();
        private File defaultFile;

        private MenuKit.Overlay overlay;
        private MenuKit.Backdrop backdrop;
        private TextView title, counter, noPreview;
        private LinearLayout dots;
        private int index;
        private int token; // descarta resultado de imagem que chegou atrasado
        private boolean done;

        Carousel(Context ctx) {
            this.ctx = ctx;
            this.loader = new MenuKit.ImageLoader(ctx);
        }

        // ----------------------------------------------------------- dados

        private void loadStages() {
            // Back/ de TODAS as fontes (mod, Sagas/Cenarios da Loja, base): getFile("Back") devolvia so uma pasta.
            final List<File> dirs = ModLoader.allDirs(ctx, "Back");
            File dir = dirs.isEmpty() ? AndroidData.getFile(ctx, "Back") : dirs.get(0);
            if (dirs.isEmpty()) dirs.add(dir);
            defaultFile = null;
            for (File d : dirs) { defaultFile = MenuKit.findImage(d, "default"); if (defaultFile != null) break; }

            List<MenuKit.Entry> entries =
                    MenuKit.readEntries(AndroidData.getFile(ctx, "Config/BackNo.dac"), "$BACK_");

            // imagens indicadas explicitamente saem do "sorteio por posição"
            List<File> pool = new java.util.ArrayList<File>();
            Set<String> seenNames = new HashSet<String>();
            for (File d : dirs) {
                for (File f : MenuKit.listImages(d)) if (seenNames.add(f.getName().toLowerCase())) pool.add(f);
            }
            Set<String> explicit = new HashSet<String>();
            for (MenuKit.Entry e : entries) {
                if (e.extra.length() > 0) explicit.add(e.extra.toLowerCase());
            }
            for (int i = pool.size() - 1; i >= 0; i--) {
                if (explicit.contains(pool.get(i).getName().toLowerCase())) pool.remove(i);
            }

            int auto = 0;
            for (MenuKit.Entry e : entries) {
                int id;
                try {
                    id = Integer.parseInt(e.key);
                } catch (NumberFormatException ex) {
                    Log.w(TAG, "BackNo.dac: id inválido '" + e.key + "', linha ignorada");
                    continue;
                }
                File img = null;
                if (e.extra.length() > 0) {
                    for (File d : dirs) {
                        File f = new File(d, e.extra);
                        if (!f.isFile()) f = MenuKit.findImage(d, MenuKit.baseName(e.extra));
                        if (f != null && f.isFile()) { img = f; break; }
                    }
                } else if (auto < pool.size()) {
                    img = pool.get(auto);
                }
                if (e.extra.length() == 0) auto++;
                stages.add(new Stage(id, e.label, img));
            }

            // abre já no cenário padrão do personagem
            int start = 0;
            for (int i = 0; i < stages.size(); i++) {
                if (stages.get(i).id == TCBManajer.iBackNo) {
                    start = i;
                    break;
                }
            }
            index = start;
        }

        // ----------------------------------------------------------- UI

        void show() {
            loadStages();
            if (stages.isEmpty()) {
                Log.w(TAG, "Config/BackNo.dac sem cenários: nada para escolher");
                loader.close();
                complete(-1);
                return;
            }
            overlay = MenuKit.Overlay.create(ctx, new MenuKit.NavAdapter() {
                @Override public void onLeft()    { go(-1); }
                @Override public void onRight()   { go(1); }
                @Override public void onConfirm() { choose(); }
                @Override public void onCancel()  { cancel(); }
            });
            if (overlay == null) { // sem Activity: não há como mostrar, segue com o padrão
                loader.close();
                complete(-1);
                return;
            }
            build(overlay.root);
            overlay.show();
            MenuKit.playSound(ctx, "select_stage.ogg");
            showStage(false);
        }

        private void build(FrameLayout root) {
            backdrop = new MenuKit.Backdrop(ctx, root);
            MenuKit.addFx(ctx, root);

            View scrim = new View(ctx); // degradê atrás do texto, para ler bem sobre qualquer imagem
            scrim.setBackground(new GradientDrawable(GradientDrawable.Orientation.TOP_BOTTOM,
                    new int[]{0x00000000, 0xE6000000}));
            root.addView(scrim, new FrameLayout.LayoutParams(
                    FrameLayout.LayoutParams.MATCH_PARENT, MenuKit.dp(ctx, 240), Gravity.BOTTOM));

            // controles ficam afastados das bordas por causa de notch/cantos arredondados
            FrameLayout ui = new FrameLayout(ctx);
            int side = MenuKit.dp(ctx, 28), vert = MenuKit.dp(ctx, 16);
            ui.setPadding(side, vert, side, vert);
            root.addView(ui, new FrameLayout.LayoutParams(
                    FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.MATCH_PARENT));

            LinearLayout headBox = new LinearLayout(ctx);
            headBox.setOrientation(LinearLayout.VERTICAL);
            String[] stepNames = PreBattle.steps;
            headBox.addView(MenuKit.banner(ctx,
                    stepNames != null ? MenuKit.tr("Step ", "Etapa ") + (PreBattle.stepIndex + 1) + "/" + stepNames.length
                                      : MenuKit.tr("Versus", "Versus"),
                    MenuKit.tr("Stage", "Cenário")));
            View bar = MenuKit.stepBar(ctx, stepNames, PreBattle.stepIndex);
            if (bar != null) {
                LinearLayout.LayoutParams bl = new LinearLayout.LayoutParams(
                        LinearLayout.LayoutParams.WRAP_CONTENT, LinearLayout.LayoutParams.WRAP_CONTENT);
                bl.topMargin = MenuKit.dp(ctx, 6);
                headBox.addView(bar, bl);
            }
            ui.addView(headBox, new FrameLayout.LayoutParams(
                    FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.WRAP_CONTENT,
                    Gravity.TOP | Gravity.LEFT));

            TextView close = MenuKit.pill(ctx, MenuKit.tr("Default", "Padrão"), new Runnable() {
                @Override public void run() { cancel(); }
            });
            ui.addView(close, new FrameLayout.LayoutParams(
                    FrameLayout.LayoutParams.WRAP_CONTENT, FrameLayout.LayoutParams.WRAP_CONTENT,
                    Gravity.BOTTOM | Gravity.LEFT));

            View prev = MenuKit.arrowButton(ctx, false, new Runnable() {
                @Override public void run() { go(-1); }
            });
            View next = MenuKit.arrowButton(ctx, true, new Runnable() {
                @Override public void run() { go(1); }
            });
            int btn = MenuKit.dp(ctx, 64);
            ui.addView(prev, new FrameLayout.LayoutParams(btn, btn, Gravity.LEFT | Gravity.CENTER_VERTICAL));
            ui.addView(next, new FrameLayout.LayoutParams(btn, btn, Gravity.RIGHT | Gravity.CENTER_VERTICAL));
            if (stages.size() < 2) { // com um único cenário as setas não fazem nada
                prev.setVisibility(View.GONE);
                next.setVisibility(View.GONE);
            }

            LinearLayout info = new LinearLayout(ctx);
            info.setOrientation(LinearLayout.VERTICAL);
            info.setGravity(Gravity.CENTER_HORIZONTAL);
            ui.addView(info, new FrameLayout.LayoutParams(
                    FrameLayout.LayoutParams.WRAP_CONTENT, FrameLayout.LayoutParams.WRAP_CONTENT,
                    Gravity.BOTTOM | Gravity.CENTER_HORIZONTAL));

            title = MenuKit.label(ctx, "", 30, Color.WHITE, true);
            title.setGravity(Gravity.CENTER);
            info.addView(title);

            counter = MenuKit.label(ctx, "", 14, 0xCCFFFFFF, false);
            info.addView(counter);

            noPreview = MenuKit.label(ctx, MenuKit.tr("No preview image", "Sem imagem de prévia"), 12, 0x99FFFFFF, false);
            info.addView(noPreview);

            dots = new LinearLayout(ctx);
            dots.setOrientation(LinearLayout.HORIZONTAL);
            dots.setGravity(Gravity.CENTER);
            if (stages.size() > 1 && stages.size() <= 12) {
                for (int i = 0; i < stages.size(); i++) {
                    View d = new View(ctx);
                    LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(MenuKit.dp(ctx, 8), MenuKit.dp(ctx, 8));
                    lp.setMargins(MenuKit.dp(ctx, 3), MenuKit.dp(ctx, 6), MenuKit.dp(ctx, 3), MenuKit.dp(ctx, 6));
                    dots.addView(d, lp);
                }
            }
            info.addView(dots);

            TextView ok = MenuKit.primary(ctx, MenuKit.tr("Use this stage", "Usar este cenário"), new Runnable() {
                @Override public void run() { choose(); }
            });
            ok.setMinWidth(MenuKit.dp(ctx, 240));
            info.addView(ok);

            TextView hint = MenuKit.label(ctx, MenuKit.tr(
                    "Swipe or use the arrows to browse  \u2022  A / OK to select  \u2022  B / Back to cancel",
                    "Deslize ou use as setas para navegar  \u2022  A / OK seleciona  \u2022  B / Voltar cancela"),
                    12, 0x99FFFFFF, false);
            hint.setPadding(0, MenuKit.dp(ctx, 8), 0, 0);
            info.addView(hint);

            // deslizar para os lados também troca de cenário
            final GestureDetector swipe = new GestureDetector(ctx, new GestureDetector.SimpleOnGestureListener() {
                @Override public boolean onDown(MotionEvent e) { return true; }
                @Override public boolean onFling(MotionEvent a, MotionEvent b, float vx, float vy) {
                    if (Math.abs(vx) > 600 && Math.abs(vx) > Math.abs(vy) * 1.5f) {
                        go(vx < 0 ? 1 : -1);
                        return true;
                    }
                    return false;
                }
            });
            root.setOnTouchListener(new View.OnTouchListener() {
                @Override public boolean onTouch(View v, MotionEvent ev) {
                    swipe.onTouchEvent(ev);
                    return true;
                }
            });
        }

        // ----------------------------------------------------------- ações

        private void go(int delta) {
            int n = stages.size();
            if (done || n < 2) return;
            index = ((index + delta) % n + n) % n;
            MenuKit.sfx(ctx, "menu_move.ogg");
            showStage(true);
        }

        private void choose() {
            MenuKit.sfx(ctx, "menu_ok.ogg");
            finish(stages.get(index).id);
        }

        private void cancel() {
            finish(-1);
        }

        private void finish(int result) {
            if (done) return;
            done = true;
            backdrop.stop();
            overlay.dismiss();
            loader.close();
            complete(result);
        }

        // ----------------------------------------------------------- exibição

        private File imageOf(int i) {
            Stage s = stages.get(i);
            return s.image != null ? s.image : defaultFile;
        }

        private void showStage(final boolean animate) {
            Stage s = stages.get(index);
            title.setText(s.name);
            counter.setText((index + 1) + " / " + stages.size());
            noPreview.setVisibility(s.image == null ? View.VISIBLE : View.GONE);
            for (int i = 0; i < dots.getChildCount(); i++) {
                dots.getChildAt(i).setBackground(MenuKit.shape(
                        i == index ? MenuKit.ACCENT : 0x66FFFFFF, MenuKit.dp(ctx, 4)));
            }

            final int mine = ++token;
            File img = imageOf(index);
            if (img == null) {
                backdrop.show(fallbackDrawable(), animate);
            } else {
                loader.load(img, new MenuKit.ImageLoader.Callback() {
                    @Override public void onLoaded(File file, Bitmap bmp) {
                        if (mine == token && !done) {
                            backdrop.show(new BitmapDrawable(ctx.getResources(), bmp), animate);
                        }
                    }
                });
            }
            int n = stages.size();
            if (n > 1) { // já deixa as vizinhas prontas: a troca fica instantânea
                loader.prefetch(imageOf((index + 1) % n));
                loader.prefetch(imageOf((index - 1 + n) % n));
            }
        }

        /** Sem Back/default.png: usa o drawable "back" do app; se também não existir, um degradê. */
        private Drawable fallbackDrawable() {
            try {
                int id = ctx.getResources().getIdentifier("back", "drawable", ctx.getPackageName());
                if (id != 0) return ctx.getResources().getDrawable(id);
            } catch (Exception ignored) {
            }
            return new GradientDrawable(GradientDrawable.Orientation.TOP_BOTTOM,
                    new int[]{0xFF0C8F0C, 0xFF065206});
        }
    }
}
