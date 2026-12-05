import java.io.*;
import javax.microedition.media.*;

final class SoundEffect {
  private static final SoundEffect S = new SoundEffect();
  private final Player[] cache = new Player[6];                    // celulares aceitam poucos sons abertos ao mesmo tempo
  private final Object[] key = new Object[6];
  private final byte[][] voice = new byte[40][];
  private int next, voices, count;
  private Player bgm;

  static SoundEffect getInstance() { return S; }
  void dispose() { count = 0; stopBgm(); for (int i = 0; i < 6; i++) close(i); }
  private void close(int i) { if (cache[i] != null) try { cache[i].close(); } catch (Exception e) { } cache[i] = null; key[i] = null; }
  int load(Context c, String n) { return count++; }
  void releaseAudio() { for (int i = 0; i < voices; i++) voice[i] = null; voices = 0; }
  int loadAudioTrack(Context c, byte[] d) { if (voices == 40) return -1; voice[voices++] = d; return voices; }

  private void play(Object k, InputStream in, float vol) {
    if (vol <= 0 || in == null) return;
    try {
      int i = 0;
      while (i < 6 && !k.equals(key[i])) i++;
      if (i == 6) {
        i = next; next = (next + 1) % 6; close(i);
        cache[i] = Manager.createPlayer(in, "audio/x-wav"); cache[i].realize(); cache[i].prefetch(); key[i] = k;
      } else if (cache[i].getState() != Player.STARTED) cache[i].setMediaTime(0);
      cache[i].start();
    } catch (Exception e) { }
  }
  void playSE(int no, float vol) { play("s" + no, getClass().getResourceAsStream("/se/" + no), vol); }
  void playAudio(int no, float vol) { if (no >= 0 && no < voices && voice[no] != null) play(voice[no], new ByteArrayInputStream(voice[no]), vol); }
  void playBgm(Context c, String n, float vol, boolean loop) {
    stopBgm();
    InputStream in = vol > 0 ? getClass().getResourceAsStream("/" + n + ".mid") : null;
    if (in == null) return;
    try { bgm = Manager.createPlayer(in, "audio/midi"); bgm.realize(); if (loop) bgm.setLoopCount(-1); bgm.start(); } catch (Exception e) { }
  }
  void stopBgm() { if (bgm != null) try { bgm.close(); } catch (Exception e) { } bgm = null; }
}
