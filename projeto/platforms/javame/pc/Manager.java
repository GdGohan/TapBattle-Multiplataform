package javax.microedition.media;
public class Manager {
  public static Player createPlayer(java.io.InputStream s, String type) throws java.io.IOException, MediaException {
    if (type.equals("audio/midi")) try {
      final javax.sound.midi.Sequencer q = javax.sound.midi.MidiSystem.getSequencer(); q.open(); q.setSequence(new java.io.BufferedInputStream(s));
      return new Player() {
        public void setLoopCount(int n) { q.setLoopCount(n < 0 ? -1 : n - 1); } public void close() { q.close(); }
        public void realize() { } public void prefetch() { } public void start() { q.start(); } public void stop() { q.stop(); }
        public int getState() { return q.isRunning() ? STARTED : PREFETCHED; }
        public long setMediaTime(long t) { q.setMicrosecondPosition(t); return t; }
      };
    } catch (Exception e) { throw new MediaException(); }
    try {
      final javax.sound.sampled.Clip c = javax.sound.sampled.AudioSystem.getClip();
      c.open(javax.sound.sampled.AudioSystem.getAudioInputStream(new java.io.BufferedInputStream(s)));
      return new Player() {
        public void setLoopCount(int n) { c.loop(n < 0 ? -1 : n - 1); } public void close() { c.close(); }
        public void realize() { } public void prefetch() { } public void start() { c.start(); } public void stop() { c.stop(); }
        public int getState() { return c.isRunning() ? STARTED : PREFETCHED; }
        public long setMediaTime(long t) { c.setFramePosition(0); return 0; }
      };
    } catch (Exception e) { throw new MediaException(); }
  }
}
