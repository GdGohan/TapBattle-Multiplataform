package javax.microedition.rms;
/** No PC o recorde so dura enquanto o jogo esta aberto. */
public class RecordStore {
  private static byte[] d;
  public static RecordStore openRecordStore(String n, boolean c) throws RecordStoreException { return new RecordStore(); }
  public int getNumRecords() throws RecordStoreException { return d == null ? 0 : 1; }
  public byte[] getRecord(int i) throws RecordStoreException { return d; }
  public int addRecord(byte[] b, int o, int n) throws RecordStoreException { d = b; return 1; }
  public void setRecord(int i, byte[] b, int o, int n) throws RecordStoreException { d = b; }
  public void closeRecordStore() throws RecordStoreException { }
}
