package javax.microedition.rms;
/** No PC os registros so duram enquanto o jogo esta aberto. Cada nome guarda a sua lista, numerada a partir de 1, como no celular. */
public class RecordStore {
  private static final java.util.HashMap<String, java.util.ArrayList<byte[]>> all = new java.util.HashMap<String, java.util.ArrayList<byte[]>>();
  private final java.util.ArrayList<byte[]> d;
  private RecordStore(java.util.ArrayList<byte[]> l) { d = l; }
  public static RecordStore openRecordStore(String n, boolean c) throws RecordStoreException {
    java.util.ArrayList<byte[]> l = all.get(n);
    if (l == null) { if (!c) throw new RecordStoreException(); l = new java.util.ArrayList<byte[]>(); all.put(n, l); }
    return new RecordStore(l);
  }
  public int getNumRecords() throws RecordStoreException { return d.size(); }
  public byte[] getRecord(int i) throws RecordStoreException { if (i < 1 || i > d.size()) throw new RecordStoreException(); return d.get(i - 1).clone(); }
  public int addRecord(byte[] b, int o, int n) throws RecordStoreException { d.add(java.util.Arrays.copyOfRange(b, o, o + n)); return d.size(); }
  public void setRecord(int i, byte[] b, int o, int n) throws RecordStoreException { if (i < 1 || i > d.size()) throw new RecordStoreException(); d.set(i - 1, java.util.Arrays.copyOfRange(b, o, o + n)); }
  public void closeRecordStore() throws RecordStoreException { }
}
