import java.io.IOException;
import javax.bluetooth.*;
import javax.microedition.io.Connector;
import javax.microedition.io.StreamConnectionNotifier;

/** So o que precisa da API javax.bluetooth (JSR-82). */
final class LinkBt {
  private static final String ID = "7a9b1c20f4e34b7d9a51c0de7ab1e001";

  static StreamConnectionNotifier servidor() throws IOException {
    LocalDevice.getLocalDevice().setDiscoverable(DiscoveryAgent.GIAC);
    return (StreamConnectionNotifier) Connector.open("btspp://localhost:" + ID + ";name=TapBattle");
  }
  /** Procura um celular por perto com a sala aberta (leva uns 10 s) e devolve o endereco, ou null. */
  static String procurar() throws IOException {
    return LocalDevice.getLocalDevice().getDiscoveryAgent().selectService(new UUID(ID, false), ServiceRecord.NOAUTHENTICATE_NOENCRYPT, false);
  }
}
