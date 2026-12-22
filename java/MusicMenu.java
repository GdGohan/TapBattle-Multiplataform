package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.content.res.AssetFileDescriptor;
import android.graphics.Bitmap;
import android.graphics.Color;
import android.graphics.drawable.BitmapDrawable;
import android.graphics.drawable.GradientDrawable;
import android.media.MediaPlayer;
import android.util.Log;
import android.view.Gravity;
import android.view.View;
import android.view.ViewGroup;
import android.widget.AdapterView;
import android.widget.BaseAdapter;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.ListView;
import android.widget.TextView;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

/**
 * Menu de escolha de música de batalha.
 *
 *   1 toque numa música  -> toca um trecho dela (prévia)
 *   2 toques seguidos na MESMA música -> seleciona
 *   Voltar / B / "Cancelar" -> mantém a música que já estava tocando
 *
 * Lê Config/AudioSND.dac ("$SND_55:bgm_03=Nome"). As imagens de fundo vêm da pasta Music/;
 * se existir Music/bgm_03.png, ela aparece quando essa música está destacada. As setas
 * trocam o fundo manualmente.
 *
 * Quem abre o menu (SoundEffect.MenuSM) pausa a música atual enquanto ele está aberto e
 * decide o que fazer em {@link Listener}. Todos os callbacks vêm na thread de UI.
 */
final class MusicMenu {
    private static final String TAG = "MusicMenu";

    interface Listener {
        /** O jogador confirmou esta música (nome do arquivo sem ".ogg", ex.: "bgm_03"). */
        void onChosen(String bgmFile);

        /** O jogador cancelou. */
        void onCancel();

        /** Sempre chamado por último, depois de onChosen/onCancel: menu já fechado. */
        void onClosed();
    }

    static void show(Context ctx, String current, float volume, Listener listener) {
        try {
            new Screen(ctx, current, volume, listener).show();
        } catch (Throwable t) {
            Log.e(TAG, "Falha ao abrir o menu de música", t);
            listener.onCancel();
            listener.onClosed();
        }
    }

    // =================================================================================

    private static final int PREVIEW_MS = 12000;     // tamanho do trecho
    private static final int FADE_IN_MS = 300;
    private static final int FADE_OUT_MS = 1000;
    private static final int TICK_MS = 80;

    private static final class Track {
        final String file;
        final String name;
        final boolean available;

        Track(String file, String name, boolean available) {
            this.file = file;
            this.name = name;
            this.available = available;
        }
    }

    private static final class Screen {
        private final Context ctx;
        private final String current;
        private final float volume;
        private final Listener listener;
        private final MenuKit.ImageLoader loader;
        private final List<Track> tracks = new ArrayList<Track>();
        private final List<File> gallery;
        private final ArrayList<File> musicDirs; // Music/ dos mods Multiple, do mod ativo e do jogo base

        private MenuKit.Overlay overlay;
        private MenuKit.Backdrop backdrop;
        private ListView list;
        private TrackAdapter adapter;
        private TextView status;
        private View progress;

        private int cursor;       // item em foco (D-pad/gamepad)
        private int armed = -1;   // item que já tocou a prévia: o próximo toque nele seleciona
        private int galleryIndex = -1;
        private int token;
        private boolean done;

        private MediaPlayer player;
        private boolean previewing;
        private int previewStart, previewLen;
        private final Runnable tick = new Runnable() {
            @Override public void run() { onTick(); }
        };

        Screen(Context ctx, String current, float volume, Listener listener) {
            this.ctx = ctx;
            this.current = current == null ? "" : current;
            this.volume = volume;
            this.listener = listener;
            this.loader = new MenuKit.ImageLoader(ctx);
            // um mod com Music/ vazia (ou sem imagens) nao pode esconder as imagens dos outros mods e do base
            this.musicDirs = ModLoader.allDirs(ctx, "Music");
            this.gallery = new ArrayList<File>();
            Set<String> names = new HashSet<String>();
            for (File d : musicDirs) {
                for (File f : MenuKit.listImages(d)) {
                    if (names.add(MenuKit.baseName(f.getName()).toLowerCase(java.util.Locale.ROOT))) gallery.add(f);
                }
            }
        }

        // ----------------------------------------------------------- dados

        private void loadTracks() {
            Set<String> seen = new HashSet<String>();
            ArrayList<File> configs = ModLoader.audioConfigFiles(ctx);
            for (File config : configs) {
                for (MenuKit.Entry e : MenuKit.readEntries(config, "$SND_")) {
                    if (!seen.add(e.key)) continue; // principal tem precedencia sobre complementares
                    tracks.add(new Track(e.key, e.label, trackExists(e.key)));
                }
                // GROUP { Music } importa automaticamente os .ogg da pasta indicada,
                // relativa à raiz de dados do mod que contém este AudioSND.dac.
                loadGroups(config, seen);
            }
            for (int i = 0; i < tracks.size(); i++) {
                if (tracks.get(i).file.equals(current)) {
                    cursor = i;
                    break;
                }
            }
        }


        private void loadGroups(File config, Set<String> seen) {
            java.io.BufferedReader reader = null;
            try {
                reader = new java.io.BufferedReader(new java.io.InputStreamReader(
                        new java.io.FileInputStream(config), "UTF-8"));
                String line;
                boolean inGroup = false;
                while ((line = reader.readLine()) != null) {
                    String value = line.trim();
                    if (value.length() == 0 || value.startsWith("//") || value.startsWith("#")) continue;
                    if (value.toUpperCase(java.util.Locale.ROOT).startsWith("GROUP")) {
                        inGroup = value.indexOf("{") >= 0;
                        String inline = value.substring(value.indexOf("{") + 1).replace("}", "").trim();
                        if (inline.length() > 0) addGroup(config, inline, seen);
                        if (value.indexOf("}") >= 0) inGroup = false;
                        continue;
                    }
                    if (inGroup) {
                        if (value.indexOf("}") >= 0) {
                            String before = value.substring(0, value.indexOf("}")).trim();
                            if (before.length() > 0) addGroup(config, before, seen);
                            inGroup = false;
                        } else addGroup(config, value, seen);
                    }
                }
            } catch (Throwable e) {
                Log.w(TAG, "Falha ao ler GROUP em " + config, e);
            } finally {
                if (reader != null) try { reader.close(); } catch (IOException ignored) {}
            }
        }

        private void addGroup(File config, String folderName, Set<String> seen) {
            try {
                File dataRoot = config.getParentFile().getParentFile();
                File folder = new File(dataRoot, folderName.replace("\\", "/"));
                File[] files = folder.listFiles();
                if (files == null) return;
                java.util.Arrays.sort(files, new java.util.Comparator<File>() {
                    public int compare(File a, File b) { return a.getName().compareToIgnoreCase(b.getName()); }
                });
                for (File file : files) {
                    if (!file.isFile() || !ModLoader.isAudioFile(file.getName())) continue;
                    String key = file.getName().substring(0, file.getName().lastIndexOf('.'));
                    if (seen.add(key)) tracks.add(new Track(key, key, true));
                }
            } catch (Throwable e) {
                Log.w(TAG, "Falha ao importar GROUP " + folderName, e);
            }
        }

        /** Evita escolher uma música cujo arquivo não existe (o player do jogo travaria nela). */
        private boolean trackExists(String name) {
            try {
                if (ModLoader.findTrack(ctx, name) != null) return true;
                if (AndroidData.assets) {
                    try {
                        InputStream in = ctx.getAssets().open(name + ".ogg");
                        in.close();
                        return true;
                    } catch (IOException ignored) {
                        // cai para o arquivo na pasta do jogo
                    }
                }
                return AndroidData.getFile(ctx, name + ".ogg").isFile();
            } catch (Exception e) {
                return false;
            }
        }

        // ----------------------------------------------------------- UI

        void show() {
            loadTracks();
            if (tracks.isEmpty()) {
                Log.w(TAG, "Config/AudioSND.dac sem músicas");
                loader.close();
                listener.onCancel();
                listener.onClosed();
                return;
            }
            overlay = MenuKit.Overlay.create(ctx, new MenuKit.NavAdapter() {
                @Override public void onLeft()    { shiftGallery(-1); }
                @Override public void onRight()   { shiftGallery(1); }
                @Override public void onUp()      { moveCursor(-1); }
                @Override public void onDown()    { moveCursor(1); }
                @Override public void onConfirm() { tap(cursor); }
                @Override public void onCancel()  { cancel(); }
            });
            if (overlay == null) {
                loader.close();
                listener.onCancel();
                listener.onClosed();
                return;
            }
            build(overlay.root);
            overlay.show();
            MenuKit.playSound(ctx, "select_music.ogg");
            list.setSelection(Math.max(0, cursor - 2));
            if (!gallery.isEmpty()) shiftGallery(0);
            else backdrop.show(new GradientDrawable(GradientDrawable.Orientation.TOP_BOTTOM,
                    new int[]{0xFF0C8F0C, 0xFF065206}), false);
        }

        private void build(FrameLayout root) {
            backdrop = new MenuKit.Backdrop(ctx, root);
            MenuKit.addFx(ctx, root, gallery.isEmpty());

            View dim = new View(ctx); // escurece o fundo para o painel e as letras ficarem legíveis
            dim.setBackgroundColor(0x66000000);
            root.addView(dim, new FrameLayout.LayoutParams(
                    FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.MATCH_PARENT));

            FrameLayout ui = new FrameLayout(ctx);
            ui.setPadding(MenuKit.dp(ctx, 28), MenuKit.dp(ctx, 16), MenuKit.dp(ctx, 28), MenuKit.dp(ctx, 16));
            root.addView(ui, new FrameLayout.LayoutParams(
                    FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.MATCH_PARENT));

            // painel da esquerda
            LinearLayout panel = new LinearLayout(ctx);
            panel.setOrientation(LinearLayout.VERTICAL);
            panel.setBackground(MenuKit.panelBackground(ctx));
            panel.setPadding(MenuKit.dp(ctx, 26), MenuKit.dp(ctx, 14), MenuKit.dp(ctx, 20), MenuKit.dp(ctx, 12));
            ui.addView(panel, new FrameLayout.LayoutParams(MenuKit.dp(ctx, 400),
                    FrameLayout.LayoutParams.MATCH_PARENT, Gravity.LEFT));

            String[] stepNames = PreBattle.steps;
            panel.addView(MenuKit.banner(ctx,
                    stepNames != null ? MenuKit.tr("Step ", "Etapa ") + (PreBattle.stepIndex + 1) + "/" + stepNames.length
                                      : MenuKit.tr("Battle", "Batalha"),
                    MenuKit.tr("Music", "Música")));
            View stepsView = MenuKit.stepBar(ctx, stepNames, PreBattle.stepIndex);
            if (stepsView != null) {
                LinearLayout.LayoutParams sl = new LinearLayout.LayoutParams(
                        LinearLayout.LayoutParams.WRAP_CONTENT, LinearLayout.LayoutParams.WRAP_CONTENT);
                sl.topMargin = MenuKit.dp(ctx, 6);
                panel.addView(stepsView, sl);
            }
            TextView hint = MenuKit.label(ctx, MenuKit.tr(
                    "Tap to preview \u2022 tap again to select",
                    "Toque para ouvir \u2022 toque de novo para escolher"), 13, 0xFFFFD699, false);
            hint.setPadding(0, MenuKit.dp(ctx, 8), 0, MenuKit.dp(ctx, 8));
            panel.addView(hint);

            list = new ListView(ctx);
            list.setDivider(null);
            list.setDividerHeight(0);
            list.setSelector(new android.graphics.drawable.ColorDrawable(Color.TRANSPARENT));
            list.setFocusable(false);
            list.setOverScrollMode(View.OVER_SCROLL_NEVER);
            adapter = new TrackAdapter();
            list.setAdapter(adapter);
            list.setOnItemClickListener(new AdapterView.OnItemClickListener() {
                @Override public void onItemClick(AdapterView<?> p, View v, int position, long id) { tap(position); }
            });
            panel.addView(list, new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT, 0, 1f));

            FrameLayout bar = new FrameLayout(ctx); // barra de progresso da prévia
            bar.setBackgroundColor(0x33FFFFFF);
            progress = new View(ctx);
            progress.setBackgroundColor(MenuKit.BLUE);
            progress.setPivotX(0f);
            progress.setScaleX(0f);
            bar.addView(progress, new FrameLayout.LayoutParams(
                    FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.MATCH_PARENT));
            LinearLayout.LayoutParams barLp = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT, MenuKit.dp(ctx, 3));
            barLp.topMargin = MenuKit.dp(ctx, 8);
            panel.addView(bar, barLp);

            status = MenuKit.label(ctx, "", 13, 0xCCFFFFFF, false);
            status.setPadding(0, MenuKit.dp(ctx, 6), 0, 0);
            status.setSingleLine(true);
            panel.addView(status);

            // canto superior direito: cancelar
            TextView close = MenuKit.pill(ctx, MenuKit.tr("Keep default", "Manter padrão"), new Runnable() {
                @Override public void run() { cancel(); }
            });
            ui.addView(close, new FrameLayout.LayoutParams(
                    FrameLayout.LayoutParams.WRAP_CONTENT, FrameLayout.LayoutParams.WRAP_CONTENT,
                    Gravity.TOP | Gravity.RIGHT));

            // canto inferior direito: trocar a imagem de fundo
            if (gallery.size() > 1) {
                LinearLayout arrows = new LinearLayout(ctx);
                arrows.setOrientation(LinearLayout.HORIZONTAL);
                int b = MenuKit.dp(ctx, 64);
                LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(b, b);
                lp.leftMargin = MenuKit.dp(ctx, 10);
                arrows.addView(MenuKit.arrowButton(ctx, false, new Runnable() {
                    @Override public void run() { shiftGallery(-1); }
                }), lp);
                arrows.addView(MenuKit.arrowButton(ctx, true, new Runnable() {
                    @Override public void run() { shiftGallery(1); }
                }), lp);
                ui.addView(arrows, new FrameLayout.LayoutParams(
                        FrameLayout.LayoutParams.WRAP_CONTENT, FrameLayout.LayoutParams.WRAP_CONTENT,
                        Gravity.BOTTOM | Gravity.RIGHT));
            }
            setStatus(MenuKit.tr("Select a track", "Escolha uma faixa"));
        }

        private void setStatus(String s) {
            status.setText(s);
        }

        // ----------------------------------------------------------- interação

        private void moveCursor(int delta) {
            if (done) return;
            int n = tracks.size();
            cursor = ((cursor + delta) % n + n) % n;
            MenuKit.sfx(ctx, "menu_move.ogg");
            adapter.notifyDataSetChanged();
            list.smoothScrollToPosition(cursor);
        }

        /** Primeiro toque: prévia. Segundo toque seguido no mesmo item: seleciona. */
        private void tap(int position) {
            if (done || position < 0 || position >= tracks.size()) return;
            Track t = tracks.get(position);
            cursor = position;
            if (!t.available) {
                armed = -1;
                stopPreview();
                setStatus(MenuKit.tr("File not found: ", "Arquivo não encontrado: ") + t.file + ".ogg");
                adapter.notifyDataSetChanged();
                return;
            }
            if (position == armed) {
                confirm(t);
                return;
            }
            armed = position;
            showGalleryFor(t);
            startPreview(t);
            adapter.notifyDataSetChanged();
        }

        private void confirm(Track t) {
            if (done) return;
            done = true;
            teardown();
            try {
                listener.onChosen(t.file);
            } finally {
                listener.onClosed(); // sempre: é ele que libera a thread do jogo
            }
        }

        private void cancel() {
            if (done) return;
            done = true;
            teardown();
            try {
                listener.onCancel();
            } finally {
                listener.onClosed();
            }
        }

        private void teardown() {
            stopPreview();
            backdrop.stop();
            overlay.dismiss();
            loader.close();
        }

        // ----------------------------------------------------------- prévia

        private void startPreview(final Track t) {
            stopPreview();
            setStatus(MenuKit.tr("Loading ", "Carregando ") + t.name + "\u2026");
            try {
                final MediaPlayer p = new MediaPlayer();
                player = p;
                if (!setSource(p, t.file)) throw new IOException("sem fonte de áudio para " + t.file);
                p.setOnPreparedListener(new MediaPlayer.OnPreparedListener() {
                    @Override public void onPrepared(MediaPlayer mp) {
                        if (mp != player || done) return;
                        int d = mp.getDuration();
                        previewLen = d > 0 ? Math.min(PREVIEW_MS, d) : PREVIEW_MS;
                        // começa a ~30% da música (refrão/miolo costuma dizer mais que a introdução)
                        previewStart = d > previewLen ? Math.min((int) (d * 0.30f), d - previewLen) : 0;
                        mp.setVolume(0f, 0f);
                        mp.seekTo(previewStart);
                    }
                });
                p.setOnSeekCompleteListener(new MediaPlayer.OnSeekCompleteListener() {
                    @Override public void onSeekComplete(MediaPlayer mp) {
                        if (mp != player || done || previewing) return;
                        mp.start();
                        previewing = true;
                        setStatus(MenuKit.tr("Previewing: ", "Ouvindo: ") + t.name);
                        adapter.notifyDataSetChanged();
                        MenuKit.ui().postDelayed(tick, TICK_MS);
                    }
                });
                p.setOnCompletionListener(new MediaPlayer.OnCompletionListener() {
                    @Override public void onCompletion(MediaPlayer mp) { if (mp == player) endPreview(); }
                });
                p.setOnErrorListener(new MediaPlayer.OnErrorListener() {
                    @Override public boolean onError(MediaPlayer mp, int what, int extra) {
                        if (mp == player) {
                            stopPreview();
                            setStatus(MenuKit.tr("Could not play ", "Não foi possível tocar ") + t.name);
                            adapter.notifyDataSetChanged();
                        }
                        return true;
                    }
                });
                p.prepareAsync();
            } catch (Exception e) {
                Log.w(TAG, "Prévia falhou: " + e);
                stopPreview();
                setStatus(MenuKit.tr("Could not play ", "Não foi possível tocar ") + t.name);
            }
        }

        private void onTick() {
            MediaPlayer p = player;
            if (p == null || !previewing || done) return;
            try {
                int pos = p.getCurrentPosition() - previewStart;
                if (pos >= previewLen) {
                    endPreview();
                    return;
                }
                if (pos < 0) pos = 0;
                float fade = Math.min(1f, Math.min(pos / (float) FADE_IN_MS, (previewLen - pos) / (float) FADE_OUT_MS));
                float v = volume * Math.max(0f, fade);
                p.setVolume(v, v);
                progress.setScaleX(pos / (float) previewLen);
                MenuKit.ui().postDelayed(tick, TICK_MS);
            } catch (IllegalStateException e) {
                stopPreview();
            }
        }

        /** A prévia acabou sozinha: a música continua "armada" e o próximo toque seleciona. */
        private void endPreview() {
            stopPreview();
            if (armed >= 0 && armed < tracks.size()) {
                setStatus(MenuKit.tr("Tap again to select: ", "Toque de novo para escolher: ") + tracks.get(armed).name);
            }
            adapter.notifyDataSetChanged();
        }

        private void stopPreview() {
            MenuKit.ui().removeCallbacks(tick);
            previewing = false;
            if (progress != null) progress.setScaleX(0f);
            MediaPlayer p = player;
            player = null;
            if (p != null) {
                try { p.setOnPreparedListener(null); p.setOnSeekCompleteListener(null); p.setOnCompletionListener(null); } catch (Exception ignored) {}
                try { p.stop(); } catch (Exception ignored) {}
                try { p.release(); } catch (Exception ignored) {}
            }
        }

        /** Aponta o player para "nome.ogg", seja de assets ou da pasta do jogo. */
        private boolean setSource(MediaPlayer p, String name) throws IOException {
            File grp = ModLoader.findTrack(ctx, name);
            if (grp != null) {
                p.setDataSource(grp.getAbsolutePath());
                return true;
            }
            if (AndroidData.assets) {
                try {
                    AssetFileDescriptor afd = ctx.getAssets().openFd(name + ".ogg");
                    try {
                        p.setDataSource(afd.getFileDescriptor(), afd.getStartOffset(), afd.getLength());
                    } finally {
                        afd.close();
                    }
                    return true;
                } catch (IOException compressedOrMissing) {
                    File cached = copyAssetToCache(name);
                    if (cached != null) {
                        p.setDataSource(cached.getAbsolutePath());
                        return true;
                    }
                }
            }
            File f = AndroidData.getFile(ctx, name + ".ogg");
            if (!f.isFile()) return false;
            p.setDataSource(f.getAbsolutePath());
            return true;
        }

        private File copyAssetToCache(String name) {
            File out = new File(ctx.getCacheDir(), "preview_" + name + ".ogg");
            if (out.isFile() && out.length() > 0) return out;
            InputStream in = null;
            OutputStream os = null;
            try {
                in = ctx.getAssets().open(name + ".ogg");
                os = new FileOutputStream(out);
                byte[] buf = new byte[16 * 1024];
                int n;
                while ((n = in.read(buf)) > 0) os.write(buf, 0, n);
                return out;
            } catch (IOException e) {
                return null;
            } finally {
                try { if (in != null) in.close(); } catch (IOException ignored) {}
                try { if (os != null) os.close(); } catch (IOException ignored) {}
            }
        }

        // ----------------------------------------------------------- fundo

        private void shiftGallery(int delta) {
            int n = gallery.size();
            if (done || n == 0) return;
            galleryIndex = galleryIndex < 0 ? 0 : ((galleryIndex + delta) % n + n) % n;
            loadBackdrop(gallery.get(galleryIndex), delta != 0);
            if (n > 1) {
                loader.prefetch(gallery.get((galleryIndex + 1) % n));
                loader.prefetch(gallery.get((galleryIndex - 1 + n) % n));
            }
        }

        /** Música destacada com imagem própria (Music/bgm_03.png) mostra essa imagem. */
        private void showGalleryFor(Track t) {
            File f = null;
            for (File d : musicDirs) {
                f = MenuKit.findImage(d, t.file);
                if (f != null) break;
            }
            if (f == null) return;
            int at = gallery.indexOf(f);
            if (at >= 0) galleryIndex = at;
            loadBackdrop(f, true);
        }

        private void loadBackdrop(File f, final boolean animate) {
            final int mine = ++token;
            loader.load(f, new MenuKit.ImageLoader.Callback() {
                @Override public void onLoaded(File file, Bitmap bmp) {
                    if (mine == token && !done) backdrop.show(new BitmapDrawable(ctx.getResources(), bmp), animate);
                }
            });
        }

        // ----------------------------------------------------------- lista

        private final class TrackAdapter extends BaseAdapter {
            @Override public int getCount() { return tracks.size(); }
            @Override public Object getItem(int i) { return tracks.get(i); }
            @Override public long getItemId(int i) { return i; }

            @Override public View getView(int position, View convert, ViewGroup parent) {
                Row row;
                if (convert == null) {
                    row = new Row(ctx);
                    convert = row.view;
                    convert.setTag(row);
                } else {
                    row = (Row) convert.getTag();
                }
                Track t = tracks.get(position);
                boolean isArmed = position == armed;
                row.title.setText(t.name);
                row.title.setTextColor(!t.available ? 0x66FFFFFF : (isArmed ? MenuKit.GOLD : Color.WHITE));

                String sub = null;
                if (!t.available) sub = MenuKit.tr("File not found", "Arquivo não encontrado");
                else if (isArmed) sub = previewing
                        ? MenuKit.tr("\u266A Previewing \u2022 tap again to select", "\u266A Ouvindo \u2022 toque de novo para escolher")
                        : MenuKit.tr("Tap again to select", "Toque de novo para escolher");
                else if (t.file.equals(current)) sub = MenuKit.tr("Currently playing", "Tocando agora");
                row.sub.setText(sub == null ? "" : sub);
                row.sub.setVisibility(sub == null ? View.GONE : View.VISIBLE);

                if (isArmed) row.view.setBackground(MenuKit.skinned(ctx, "plate_cyan", MenuKit.slant(ctx, 0xFF6BE03A, 0xFF16851A, 0xFFB6FF8A, 1.5f, 8f)));
                else if (position == cursor) row.view.setBackground(MenuKit.skinned(ctx, "plate_outline", MenuKit.slant(ctx, 0xAA2D8FD0, 0xAA0B3A66, MenuKit.BLUE, 1.5f, 8f)));
                else row.view.setBackground(null);
                if (isArmed) row.title.setTextColor(MenuKit.GOLD);
                row.sub.setTextColor(0xFFFFFFFF);
                row.eq.setVisibility(isArmed && previewing ? View.VISIBLE : View.GONE);
                return convert;
            }
        }

        private static final class Row {
            final LinearLayout view;
            final TextView title, sub;
            final MenuKit.EqView eq;

            Row(Context c) {
                view = new LinearLayout(c);
                view.setOrientation(LinearLayout.HORIZONTAL);
                view.setPadding(MenuKit.dp(c, 18), MenuKit.dp(c, 9), MenuKit.dp(c, 18), MenuKit.dp(c, 9));
                view.setMinimumHeight(MenuKit.dp(c, 50));
                view.setGravity(Gravity.CENTER_VERTICAL);
                LinearLayout texts = new LinearLayout(c);
                texts.setOrientation(LinearLayout.VERTICAL);
                title = MenuKit.label(c, "", 16, Color.WHITE, true);
                title.setShadowLayer(0, 0, 0, 0);
                sub = MenuKit.label(c, "", 12, 0xFFFFD699, false);
                sub.setShadowLayer(0, 0, 0, 0);
                texts.addView(title);
                texts.addView(sub);
                view.addView(texts, new LinearLayout.LayoutParams(0, LinearLayout.LayoutParams.WRAP_CONTENT, 1f));
                eq = new MenuKit.EqView(c);
                eq.setVisibility(View.GONE);
                view.addView(eq, new LinearLayout.LayoutParams(MenuKit.dp(c, 26), MenuKit.dp(c, 22)));
            }
        }
    }
}
