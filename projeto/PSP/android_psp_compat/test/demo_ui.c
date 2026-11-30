#include "android_psp.h"
/* Gera /tmp/ui_demo.png: exemplo de tela montada com o toolkit (480x272). */
static void nop(View *v, void *u) { (void)v; (void)u; }
int main(void) {
  Display_configure(480, 272, 1.2f); UiRoot *r = UiRoot_new(480, 272);
  View *root = LinearLayout_new(LinearLayout_VERTICAL); View_setPadding(root, 10, 8, 10, 8);
  Drawable *bg = GradientDrawable_new(); ColorInt cs[2] = { 0xFF1B2A49u, 0xFF0B1020u }; GradientDrawable_setColors(bg, GradientDrawable_TOP_BOTTOM, cs, 2); View_setBackground(root, bg);
  View *title = TextView_new("TCB Manajer - Menu"); TextView_setTextSize(title, 20); TextView_setTextColor(title, Color_WHITE); TextView_setShadowLayer(title, 1, 1, 1, Color_BLACK); ViewGroup_addView(root, title, NULL);
  View *row = LinearLayout_new(LinearLayout_HORIZONTAL); LayoutParams rl = LayoutParams_make(LP_MATCH_PARENT, LP_MATCH_PARENT); rl.weight = 1; LayoutParams_setMargins(&rl, 0, 8, 0, 0);
  ArrayAdapter *aa = ArrayAdapter_new(); const char *n[] = { "Goku", "Vegeta", "Gohan", "Piccolo", "Trunks", "Krillin" }; for (int i = 0; i < 6; i++) ArrayAdapter_add(aa, n[i]);
  View *list = ListView_new(); ListAdapter la = ArrayAdapter_asListAdapter(aa); ListView_setAdapter(list, &la); ListView_setDivider(list, 0xFF445577u, 1); ListView_setChoiceMode(list, ListView_CHOICE_MODE_SINGLE); ListView_setItemChecked(list, 1, true);
  View_setBackgroundColor(list, 0x55000000u); LayoutParams ll = LayoutParams_make(0, LP_MATCH_PARENT); ll.weight = 1; ViewGroup_addView(row, list, &ll);
  View *col = LinearLayout_new(LinearLayout_VERTICAL); LayoutParams cl = LayoutParams_make(0, LP_MATCH_PARENT); cl.weight = 1; LayoutParams_setMargins(&cl, 10, 0, 0, 0);
  View *b1 = Button_new("Jogar"); View_setOnClickListener(b1, nop, NULL); View *b2 = Button_new("Opcoes"); View_setOnClickListener(b2, nop, NULL);
  LayoutParams bl = LayoutParams_make(LP_MATCH_PARENT, LP_WRAP_CONTENT); LayoutParams_setMargins(&bl, 0, 0, 0, 6); ViewGroup_addView(col, b1, &bl); ViewGroup_addView(col, b2, &bl);
  View *sb = SeekBar_new(); SeekBar_setProgress(sb, 60); LayoutParams sl = LayoutParams_make(LP_MATCH_PARENT, LP_WRAP_CONTENT); ViewGroup_addView(col, sb, &sl);
  View *ed = EditText_new(); EditText_setHint(ed, "Nome do jogador"); TextView_setTextColor(ed, Color_WHITE); ViewGroup_addView(col, ed, &sl);
  ViewGroup_addView(row, col, &cl); ViewGroup_addView(root, row, &rl); UiRoot_setContentView(r, root);
  AlertDialogBuilder *b = AlertDialogBuilder_new(r); AlertDialogBuilder_setTitle(b, "Sair?"); AlertDialogBuilder_setMessage(b, "Deseja realmente sair do jogo?"); AlertDialogBuilder_setPositiveButton(b, "Sim", NULL, NULL); AlertDialogBuilder_setNegativeButton(b, "Nao", NULL, NULL); AlertDialogBuilder_show(b);
  UiRoot_setCursor(r, 300, 90, true); UiRoot_update(r); Bitmap_compressToFile(UiRoot_getBitmap(r), Bitmap_CompressFormat_PNG, 100, "/tmp/ui_demo.png"); return 0;
}
