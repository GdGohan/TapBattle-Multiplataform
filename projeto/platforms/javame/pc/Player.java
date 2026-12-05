package javax.microedition.media;
public interface Player {
  int PREFETCHED = 300, STARTED = 400;
  void realize() throws MediaException;
  void prefetch() throws MediaException;
  void start() throws MediaException;
  void stop() throws MediaException;
  int getState();
  void setLoopCount(int n);
  void close();
  long setMediaTime(long t) throws MediaException;
}
