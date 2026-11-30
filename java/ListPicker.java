package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.graphics.Color;
import android.view.Gravity;
import android.view.View;
import android.widget.FrameLayout;
import android.widget.HorizontalScrollView;
import android.widget.LinearLayout;
import android.widget.TextView;

import java.util.ArrayList;
import java.util.List;

/**
 * Seletor em faixa na parte de BAIXO da tela, usado por Palette e slot.
 *
 * Não cobre o jogo: só a faixa inferior aparece (com rolagem horizontal) e o resto da tela
 * continua visível. Toque em uma opção = marcar (o menu NÃO fecha); toque de novo na opção
 * marcada, ou em "Confirmar", = escolher e fechar. "Fechar" cancela. Funciona também por
 * D-pad/gamepad (esquerda/direita move e marca, A confirma, B cancela).
 * Todos os callbacks são chamados na thread de UI, uma única vez.
 */
final class ListPicker {
    private ListPicker() {}

    interface Listener {
        void onPick(int index);

        void onCancel();
    }

    /** @return false se não foi possível mostrar (sem Activity); nesse caso nenhum callback é chamado. */
    static boolean show(Context ctx, String title, List<String> labels, Listener listener) {
        return new Picker(ctx, title, labels, listener).show();
    }

    private static final class Picker {
        private final Context ctx;
        private final String title;
        private final List<String> labels;
        private final Listener listener;
        private MenuKit.Overlay overlay;
        private HorizontalScrollView scroller;
        private final List<TextView> chips = new ArrayList<TextView>();
        private TextView confirm;
        private int armed = -1; // opção marcada (-1 = nenhuma)
        private boolean done;

        Picker(Context ctx, String title, List<String> labels, Listener listener) {
            this.ctx = ctx;
            this.title = title;
            this.labels = labels;
            this.listener = listener;
        }

        boolean show() {
            if (labels.isEmpty()) return false;
            overlay = MenuKit.Overlay.create(ctx, new MenuKit.NavAdapter() {
                @Override public void onLeft()    { step(-1); }
                @Override public void onRight()   { step(1); }
                @Override public void onUp()      { step(-1); }
                @Override public void onDown()    { step(1); }
                @Override public void onConfirm() { if (armed < 0) arm(0); else pick(armed); }
                @Override public void onCancel()  { cancel(); }
            });
            if (overlay == null) return false;
            build(overlay.root);
            overlay.show();
            return true;
        }

        private void build(FrameLayout root) {
            root.setBackgroundColor(Color.TRANSPARENT); // o jogo continua visível; só bloqueia o toque

            LinearLayout strip = new LinearLayout(ctx);
            strip.setOrientation(LinearLayout.VERTICAL);
            strip.setBackground(MenuKit.panelBackground(ctx));
            strip.setPadding(MenuKit.dp(ctx, 30), MenuKit.dp(ctx, 12), MenuKit.dp(ctx, 30), MenuKit.dp(ctx, 12));
            FrameLayout.LayoutParams sp = new FrameLayout.LayoutParams(
                    FrameLayout.LayoutParams.MATCH_PARENT, FrameLayout.LayoutParams.WRAP_CONTENT,
                    Gravity.BOTTOM);
            sp.leftMargin = MenuKit.dp(ctx, 10);
            sp.rightMargin = MenuKit.dp(ctx, 10);
            sp.bottomMargin = MenuKit.dp(ctx, 8);
            root.addView(strip, sp);

            // título (+ passo do fluxo) e dica
            LinearLayout head = new LinearLayout(ctx);
            head.setOrientation(LinearLayout.HORIZONTAL);
            head.setGravity(Gravity.CENTER_VERTICAL);
            String[] stepNames = PreBattle.steps;
            TextView t = MenuKit.label(ctx, title.toUpperCase(), 18, MenuKit.GOLD, true);
            LinearLayout.LayoutParams tp = new LinearLayout.LayoutParams(
                    0, LinearLayout.LayoutParams.WRAP_CONTENT, 1f);
                        head.addView(t, tp);
            TextView hint = MenuKit.label(ctx,
                    MenuKit.tr("Tap to select, then Confirm", "Toque para selecionar e depois Confirmar"),
                    12, 0xFFCFEFFF, false);
            head.addView(hint);
            strip.addView(head, new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT, LinearLayout.LayoutParams.WRAP_CONTENT));

            // faixa rolável com as opções
            scroller = new HorizontalScrollView(ctx);
            scroller.setHorizontalScrollBarEnabled(false);
            scroller.setOverScrollMode(View.OVER_SCROLL_NEVER);
            LinearLayout row = new LinearLayout(ctx);
            row.setOrientation(LinearLayout.HORIZONTAL);
            row.setGravity(Gravity.CENTER_VERTICAL);
            for (int i = 0; i < labels.size(); i++) {
                final int index = i;
                TextView chip = MenuKit.label(ctx, labels.get(i), 15, Color.WHITE, true);
                chip.setGravity(Gravity.CENTER);
                chip.setMinWidth(MenuKit.dp(ctx, 120));
                chip.setMinHeight(MenuKit.dp(ctx, 50));
                chip.setPadding(MenuKit.dp(ctx, 26), MenuKit.dp(ctx, 6), MenuKit.dp(ctx, 28), MenuKit.dp(ctx, 8));
                chip.setClickable(true);
                chip.setOnClickListener(new View.OnClickListener() {
                    @Override public void onClick(View v) {
                        if (index != armed) arm(index); // um toque marca; só "Confirmar" fecha o menu
                    }
                });
                chips.add(chip);
                LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(
                        LinearLayout.LayoutParams.WRAP_CONTENT, LinearLayout.LayoutParams.WRAP_CONTENT);
                lp.rightMargin = MenuKit.dp(ctx, 6);
                row.addView(chip, lp);
            }
            scroller.addView(row, new HorizontalScrollView.LayoutParams(
                    HorizontalScrollView.LayoutParams.WRAP_CONTENT, HorizontalScrollView.LayoutParams.WRAP_CONTENT));
            LinearLayout.LayoutParams scp = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT, LinearLayout.LayoutParams.WRAP_CONTENT);
            scp.topMargin = MenuKit.dp(ctx, 8);
            strip.addView(scroller, scp);

            // botões: Fechar (cancela) e Confirmar
            LinearLayout buttons = new LinearLayout(ctx);
            buttons.setOrientation(LinearLayout.HORIZONTAL);
            buttons.setGravity(Gravity.CENTER_VERTICAL | Gravity.RIGHT);
            TextView close = MenuKit.pill(ctx, MenuKit.tr("Close", "Fechar"), new Runnable() {
                @Override public void run() { cancel(); }
            });
            confirm = MenuKit.primary(ctx, MenuKit.tr("Confirm", "Confirmar"), new Runnable() {
                @Override public void run() { if (armed >= 0) pick(armed); } // só vale com uma opção marcada
            });
            LinearLayout.LayoutParams bp = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.WRAP_CONTENT, LinearLayout.LayoutParams.WRAP_CONTENT);
            bp.leftMargin = MenuKit.dp(ctx, 8);
            buttons.addView(close);
            buttons.addView(confirm, bp);
            LinearLayout.LayoutParams bl = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT, LinearLayout.LayoutParams.WRAP_CONTENT);
            bl.topMargin = MenuKit.dp(ctx, 8);
            strip.addView(buttons, bl);

            refresh();
        }

        private void refresh() {
            for (int i = 0; i < chips.size(); i++) {
                TextView c = chips.get(i);
                boolean on = i == armed;
                c.setTextColor(on ? MenuKit.GOLD : Color.WHITE);
                c.setBackground(on
                        ? MenuKit.skinned(ctx, "plate_cyan", MenuKit.plate(ctx, 0xFF6BE03A, 0xFF16851A, 0xFFB6FF8A, 10f))
                        : MenuKit.skinned(ctx, "plate_outline", MenuKit.plate(ctx, 0xFF2D8FD0, 0xFF0B3A66, MenuKit.BLUE, 10f)));
            }
            if (confirm != null) confirm.setAlpha(armed >= 0 ? 1f : 0.45f);
        }

        /** Marca uma opção sem fechar o menu e a traz para o centro da faixa. */
        private void arm(int index) {
            if (done || index < 0 || index >= chips.size()) return;
            armed = index;
            MenuKit.sfx(ctx, "menu_move.ogg");
            refresh();
            final TextView chip = chips.get(index);
            MenuKit.pop(chip);
            scroller.post(new Runnable() {
                @Override public void run() {
                    int target = chip.getLeft() - (scroller.getWidth() - chip.getWidth()) / 2;
                    scroller.smoothScrollTo(Math.max(0, target), 0);
                }
            });
        }

        private void step(int delta) {
            int n = labels.size();
            arm(armed < 0 ? (delta > 0 ? 0 : n - 1) : ((armed + delta) % n + n) % n);
        }

        private void pick(int index) {
            if (done || index < 0 || index >= labels.size()) return;
            done = true;
            MenuKit.sfx(ctx, "menu_ok.ogg");
            overlay.dismiss();
            listener.onPick(index);
        }

        private void cancel() {
            if (done) return;
            done = true;
            overlay.dismiss();
            listener.onCancel();
        }
    }
}
