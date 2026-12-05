package javax.microedition.media;
public class Manager {
  public static Player createPlayer(java.io.InputStream s, String type) throws java.io.IOException, MediaException {
    try {
      final javax.sound.sampled.Clip c = javax.sound.sampled.AudioSystem.getClip();
      c.open(javax.sound.sampled.AudioSystem.getAudioInputStream(new java.io.BufferedInputStream(s)));
      return new Player() {
        public void realize() { } public void prefetch() { } public void start() { c.start(); }
        public int getState() { return c.isRunning() ? STARTED : PREFETCHED; }
        public long setMediaTime(long t) { c.setFramePosition(0); return 0; }
      };
    } catch (Exception e) { throw new MediaException(); }
  }
}
