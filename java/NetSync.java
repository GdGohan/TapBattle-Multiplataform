package com.gdgohan.tapbattle.apk;

import android.content.Context;

import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;

/**
 * Acordo entre os dois aparelhos antes de uma luta em rede (Bluetooth ou Wi-Fi). A luta so fica igual nos dois lados se os dois
 * usarem os mesmos dados, e ter "a mesma quantidade de personagens" nao garante isso. Por isso o handshake troca:
 * <ul>
 *   <li>uma impressao digital do CONTEUDO de cada personagem e carta (tamanho + trechos do arquivo): so valem os que sao identicos;</li>
 *   <li>a memoria de cada aparelho: o MAIS FRACO e a referencia (empate: quem criou a sala), pois e o que mais limita;</li>
 *   <li>as opcoes que mudam a simulacao ({@link #SIM_FILES}): o outro aparelho passa a ler a copia da referencia durante a conexao
 *       ({@link AndroidData#getFile} olha {@link #overlay} primeiro) e volta aos proprios arquivos ao desconectar.</li>
 * </ul>
 * Protocolo "TCB2"; nao conversa com versoes antigas ("TCB1"): os dois aparelhos precisam ter esta versao.
 */
public final class NetSync {
    private NetSync() {}

    static final int CHARS = 256, CARDS = 1024;
    static final int MAX_FILE = 16 * 1024;
    /** Opcoes que mudam o resultado da luta (parede, limite do cenario, transformacao, troca de lado). */
    static final String[] SIM_FILES = {
        "Config/BackDestruction.dac", "Config/StageLimit.dac", "Config/CharTransformation.dac", "Config/SwapChar.dac", "Config/Power.dac"
    };

    /** Pasta com as copias da referencia enquanto conectado; null = cada aparelho usa os proprios arquivos. */
    static volatile File overlay;
    /** true se a referencia (dados usados nos dois lados) e este aparelho. */
    public static volatile boolean iAmReference = true;
    /** Memoria (MB) do aparelho mais fraco da conexao. */
    public static volatile int weakestMemMB;

    /** Chamado por {@link AndroidData#getFile}. */
    static File overlayFile(String filename, File current) {
        File o = overlay;
        if (o == null || filename == null) return current;
        String n = filename.replace("\\", "/");
        for (int i = 0; i < SIM_FILES.length; i++) {
            if (SIM_FILES[i].equals(n)) {
                File f = new File(o, n);
                return f.isFile() ? f : current;
            }
        }
        return current;
    }

    public static void clear() {
        overlay = null;
        iAmReference = true;
        weakestMemMB = 0;
    }

    /** Memoria disponivel deste aparelho, em MB (nos consoles e a RAM livre do jogo; override em C: Tools/overrides/NetSync.c). */
    static int memoryMB() {
        long mb = Runtime.getRuntime().maxMemory() / (1024L * 1024L);
        return (int) Math.max(1L, Math.min(mb, 1000000L));
    }

    /** Le o arquivo inteiro se for pequeno (null se nao existir ou passar de {@link #MAX_FILE}). */
    static byte[] readSmall(File f) {
        try {
            if (f == null || !f.isFile() || f.length() > MAX_FILE) return null;
            return Utility.getBytes(new FileInputStream(f));
        } catch (Throwable t) {
            return null;
        }
    }

    /** Tipos de bloco do .pac que fazem parte da LOGICA da luta (golpes, caixas de acerto, paleta): "bin", "cnv", "dac", "act". */
    static boolean isLogicType(int t) {
        return t == 0x62696E00 || t == 0x636E7600 || t == 0x64616300 || t == 0x61637400;
    }

    static int getIntLE(byte[] b, int at) {
        return (b[at] & 255) | ((b[at + 1] & 255) << 8) | ((b[at + 2] & 255) << 16) | ((b[at + 3] & 255) << 24);
    }

    static int mix(int h, byte[] b, int n) {
        for (int i = 0; i < n; i++) h = h * 16777619 ^ (b[i] & 255);
        return h;
    }

    /**
     * Impressao digital do que importa para a luta. Em .pac comum olha so os blocos de logica (tamanho + primeiros 1 KB de cada),
     * e IGNORA texturas, sprites e sons: o mesmo mod pode ter a versao high e a low memory (texturas reduzidas, Tools/tcb_convert_assets.py)
     * e os dois aparelhos tem de se entender. O que nao for .pac comum (zip, criptografado) usa tamanho + primeiros 4 KB.
     * 0 = arquivo ausente.
     */
    static int fingerprint(File f) {
        try {
            if (f == null || !f.isFile()) return 0;
            long len = f.length();
            if (len <= 0) return 0;
            int logic = logicFingerprint(f, len);
            if (logic != 0) return logic;
            int h = (int) len * 31 + 7;
            FileInputStream in = new FileInputStream(f);
            try {
                byte[] buf = new byte[4096];
                int n = in.read(buf, 0, buf.length);
                h = mix(h, buf, n);
            } finally {
                in.close();
            }
            return h == 0 ? 1 : h;
        } catch (Throwable t) {
            return 1;
        }
    }

    /** 0 = nao parece um .pac comum (ou nao tem bloco de logica). */
    static int logicFingerprint(File f, long len) throws IOException {
        FileInputStream in = new FileInputStream(f);
        byte[] table;
        int count;
        try {
            byte[] head = new byte[2];
            if (in.read(head, 0, 2) != 2) return 0;
            count = (head[0] & 255) + ((head[1] & 255) << 8);
            if (count <= 0 || count > 4096 || (long) count * 16 + 2 > len) return 0;
            table = new byte[count * 16];
            readFully(in, table, table.length);
        } finally {
            in.close();
        }
        long base = (long) count * 16 + 2;
        int h = 17;
        int blocks = 0;
        for (int i = 0; i < count; i++) {
            int at = i * 16;
            long off = getIntLE(table, at) & 0xFFFFFFFFL;
            long size = getIntLE(table, at + 4) & 0xFFFFFFFFL;
            int type = ((table[at + 8] & 255) << 24) | ((table[at + 9] & 255) << 16) | ((table[at + 10] & 255) << 8) | (table[at + 11] & 255);
            if (off + size + base > len) return 0;            // nao e um pac valido: cai na impressao simples
            if (!isLogicType(type)) continue;
            h = h * 31 + type;
            h = h * 31 + (int) size;
            int take = (int) Math.min(size, 1024L);
            if (take > 0) {
                FileInputStream r = new FileInputStream(f);
                try {
                    r.skip(base + off);
                    byte[] buf = new byte[take];
                    readFully(r, buf, take);
                    h = mix(h, buf, take);
                } finally {
                    r.close();
                }
            }
            blocks++;
        }
        if (blocks == 0) return 0;
        return h == 0 ? 1 : h;
    }

    static int hashFiles(Context ctx, String[] names) {
        int h = 17;
        for (int i = 0; i < names.length; i++) {
            if (AndroidData.privatem) {
                if (!Utility.checkFile(ctx, names[i])) return 0;
                h = h * 31 + 1;
                continue;
            }
            int f = fingerprint(AndroidData.getFile(ctx, names[i]));
            if (f == 0) return 0;
            h = h * 31 + f;
        }
        return h == 0 ? 1 : h;
    }

    // ---- inteiros de 32 bits em bytes (big-endian)

    // write(int) do ByteArrayOutputStream nao traduz certo para C (vira escrita de array): so write(byte[], off, len)
    static void putByte(ByteArrayOutputStream o, int v) {
        byte[] b = new byte[1];
        b[0] = (byte) v;
        o.write(b, 0, 1);
    }

    static void putInt(ByteArrayOutputStream o, int v) {
        byte[] b = new byte[4];
        b[0] = (byte) (v >>> 24);
        b[1] = (byte) (v >>> 16);
        b[2] = (byte) (v >>> 8);
        b[3] = (byte) v;
        o.write(b, 0, 4);
    }

    static int getInt(byte[] b, int at) {
        return ((b[at] & 255) << 24) | ((b[at + 1] & 255) << 16) | ((b[at + 2] & 255) << 8) | (b[at + 3] & 255);
    }

    static void readFully(InputStream in, byte[] b, int len) throws IOException {
        int n = 0;
        while (n < len) {
            int k = in.read(b, n, len - n);
            if (k < 0) throw new IOException("TCB2: conexao fechada no handshake");
            n += k;
        }
    }

    // Mensagem: "TCB2" | memoriaMB(4) | servidor(1) | quantidadeDeArquivos(1) | bytesDosArquivos(4) | 256 hashes de lutador(4 cada)
    //           | 1024 hashes de carta(4 cada) | arquivos: indice(1) tamanho(4) conteudo...
    static final int HEADER = 4 + 4 + 1 + 1 + 4;
    static final int HASHES = (CHARS + CARDS) * 4;

    /** Monta a mensagem que este aparelho manda ao outro. */
    static byte[] buildHello(Context ctx, boolean server, int mem) {
        ByteArrayOutputStream files = new ByteArrayOutputStream(1024);
        int count = 0;
        for (int i = 0; i < SIM_FILES.length; i++) {
            byte[] d = readSmall(AndroidData.getFile(ctx, SIM_FILES[i]));
            if (d == null) continue;
            putByte(files, i);
            putInt(files, d.length);
            files.write(d, 0, d.length);
            count++;
        }
        byte[] fb = files.toByteArray();
        ByteArrayOutputStream o = new ByteArrayOutputStream(HEADER + HASHES + fb.length);
        putByte(o, 'T');
        putByte(o, 'C');
        putByte(o, 'B');
        putByte(o, '2');
        putInt(o, mem);
        putByte(o, server ? 1 : 0);
        putByte(o, count);
        putInt(o, fb.length);
        for (int i = 0; i < CHARS; i++) {
            String n = Utility.InttoString(2, i);
            putInt(o, hashFiles(ctx, new String[]{"char" + n + ".pac", "chardemo" + n + ".pac", "charf00" + n + ".pac"}));
        }
        for (int i = 0; i < CARDS; i++) {
            putInt(o, i < 1000 ? hashFiles(ctx, new String[]{"card" + Utility.InttoString(3, i) + ".pac"}) : 0);
        }
        o.write(fb, 0, fb.length);
        return o.toByteArray();
    }

    /** Quem e a referencia: o aparelho mais fraco; empate = quem criou a sala. true = o outro aparelho. */
    static boolean peerIsReference(int mine, int peer, boolean iAmServer, boolean peerIsServer) {
        if (peer != mine) return peer < mine;
        return peerIsServer && !iAmServer;
    }

    /**
     * Faz o handshake: manda a propria mensagem, le a do outro, decide a referencia e prepara {@link #overlay}.
     * @return o mapa de itens em comum no formato de ConnectionManajer.peerData (4 + 32 + 128 bytes), ou null se o outro nao fala "TCB2".
     */
    static byte[] handshake(Context ctx, InputStream in, OutputStream out, boolean server, File cacheDir) throws Exception {
        clear();
        int mymem = memoryMB();
        byte[] mine = buildHello(ctx, server, mymem);
        out.write(mine, 0, mine.length);
        out.flush();
        byte[] head = new byte[HEADER];
        readFully(in, head, HEADER);
        if (head[0] != 'T' || head[1] != 'C' || head[2] != 'B' || head[3] != '2') return null;
        int peerMem = getInt(head, 4);
        boolean peerServer = head[8] != 0;
        int count = head[9] & 255;
        int fileBytes = getInt(head, 10);
        if (fileBytes < 0 || fileBytes > SIM_FILES.length * (MAX_FILE + 8)) throw new IOException("TCB2: tamanho invalido");
        byte[] hashes = new byte[HASHES];
        readFully(in, hashes, HASHES);
        byte[] fb = new byte[fileBytes];
        readFully(in, fb, fileBytes);

        byte[] common = new byte[4 + 32 + 128];
        common[0] = 'T';
        common[1] = 'C';
        common[2] = 'B';
        common[3] = '1';
        for (int i = 0; i < CHARS + CARDS; i++) {
            int theirs = getInt(hashes, i * 4);
            int mineH = getInt(mine, HEADER + i * 4);
            if (mineH == 0 || mineH != theirs) continue;
            if (i < CHARS) common[4 + i / 8] |= 1 << (i & 7);
            else if (i - CHARS < 1000) common[36 + (i - CHARS) / 8] |= 1 << ((i - CHARS) & 7);
        }

        boolean peerRef = peerIsReference(mymem, peerMem, server, peerServer);
        weakestMemMB = Math.min(mymem, peerMem);
        iAmReference = !peerRef;
        if (peerRef && cacheDir != null) {
            File root = new File(cacheDir, "netsync");
            int at = 0;
            for (int k = 0; k < count && at + 5 <= fb.length; k++) {
                int idx = fb[at] & 255;
                int len = getInt(fb, at + 1);
                at += 5;
                if (len < 0 || at + len > fb.length) break;
                if (idx < SIM_FILES.length) {
                    File f = new File(root, SIM_FILES[idx]);
                    f.getParentFile().mkdirs();
                    FileOutputStream fo = new FileOutputStream(f);
                    try {
                        fo.write(fb, at, len);
                    } finally {
                        fo.close();
                    }
                }
                at += len;
            }
            overlay = root;
        }
        LogUtil.log("NetSync: referencia = " + (iAmReference ? "este aparelho" : "o outro") + ", memoria " + mymem + "/" + peerMem + " MB");
        return common;
    }
}
