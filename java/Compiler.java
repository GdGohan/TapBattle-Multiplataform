package com.zue.gd.util;

import java.io.*;
import java.util.*;
import java.lang.reflect.Field;
import java.lang.reflect.Method;
import com.zue.gd.util.DumpCompleteness;
import com.gdgohan.tapbattle.apk.*;

public class Compiler extends GameData {

    public static String MainPath;
    public static String sufix = "/Dump";
    
    private static final int TYPE_PNG = 0x706E6700;
    private static final int TYPE_ACT = 0x61637400;
    private static final int TYPE_BIN = 0x62696E00;
    private static final int TYPE_CNV = 0x636E7600;
    private static final int TYPE_DAC = 0x64616300;
    private static final int TYPE_SPR = 0x73707200;
    private static final int TYPE_WAV = 0x77617600;

    /**
     * Confere se a extração realmente gerou a pasta do Dump.
     *
     * Antes isto esperava o próprio .pac existir e parar de crescer — o que não
     * diz nada sobre a extração (o .pac já existe; quem escreve é o extrator,
     * de forma síncrona) e, quando o pac vem de um ZIP/mod (src != null), o
     * .pac nem está no disco: dava 5 s de espera e seguia para o build com a
     * pasta ainda vazia. Agora a espera é pela pasta Dump/&lt;pac&gt; com arquivos.
     */
    /**
     * Raiz de dados que realmente contem Dump/<pac>. Prioridade: pacotes extras (ModLoader.multipleDirs: mods Multiple
     * e Loja, para que um mod "fix" sobrescreva), depois o mod ativo (MainPath) e, se o mod nao traz o Dump nem o
     * .pac, o jogo base. Sem achar em lugar nenhum, vale MainPath (onde uma extracao nova grava).
     */
    public static File dumpRoot(String pacName) {
        if (MainPath == null) MainPath = AndroidData.getFile(Utility.activ, "").getAbsolutePath();
        java.util.ArrayList<File> extras = ModLoader.multipleDirs;
        if (extras != null) {
            for (int i = 0; i < extras.size(); i++) {
                File r = extras.get(i);
                if (r != null && new File(new File(r, "Dump"), pacName).isDirectory()) return r;
            }
        }
        File own = new File(MainPath);
        if (ModLoader.dir == null || hasDumpFiles(new File(new File(own, "Dump"), pacName))) return own;
        // o mod traz o proprio .pac (no principal ou num Multiple): o Dump sai dele, nao do base
        File pac = AndroidData.getFile(Utility.activ, pacName + ".pac");
        File basePac = AndroidData.getBaseFile(Utility.activ, pacName + ".pac");
        if (pac.length() >= 2 && !pac.equals(basePac)) return own;
        File base = ModLoader.dataDir(AndroidData.getBaseFile(Utility.activ, ""));
        return hasDumpFiles(new File(new File(base, "Dump"), pacName)) ? base : own;
    }

    /** O .pac existe e tem conteúdo (>= 2 bytes)? Vazio/ausente = o Dump é a única fonte. */
    private boolean pacUsable(String pacName) {
        try {
            byte[] b = readPacBytes(pacName);
            return b != null && b.length >= 2;
        } catch (Throwable t) {
            return false;
        }
    }

    /** A pasta tem algum arquivo de Dump (ignora marcador, manifesto, #HELP e backups)? */
    private static boolean hasDumpFiles(File dir) {
        File[] kids = dir == null ? null : dir.listFiles();
        if (kids == null) return false;
        for (File k : kids) {
            String n = k.getName();
            if (k.isDirectory()) {
                if (!n.startsWith("#") && !n.startsWith("_") && hasDumpFiles(k)) return true;
            } else if (!n.equals(".dumpfmt") && !n.equals(".dumpfiles")) {
                return true;
            }
        }
        return false;
    }

    private void waitForExtraction(String pacName) {
        File folder = new File(dumpRoot(pacName) + sufix, pacName);
        for (int attempts = 0; attempts < 50; attempts++) {
            String[] children = folder.list();
            if (folder.isDirectory() && children != null && children.length > 0) return;
            try {
                Thread.sleep(100);
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
                return;
            }
        }
        LogUtil.log("Compiler: a extração de " + pacName + ".pac não gerou arquivos em "
                + folder.getAbsolutePath());
    }

    /** Pasta existente mas vazia pode ser sobra de uma extração interrompida. */

    /** Fallback de segurança: manter o jogo inicializável se o Dump falhar. */
    private GameData loadOriginalPac(GlobalWork gw, String pacName, int cnvType, int loadFilter) {
        try {
            byte[] pacBytes = readPacBytes(pacName);
            if (pacBytes != null && pacBytes.length >= 2 && this.Init(gw, pacBytes, cnvType, loadFilter)) return this;
            LogUtil.log("Compiler.loadSpecial: PAC original indisponível/inválido: " + pacName + ".pac");
        } catch (Throwable fallbackError) {
            LogUtil.log("Compiler.loadSpecial: fallback do PAC falhou: " + fallbackError);
            fallbackError.printStackTrace();
        }
        return null;
    }

    public boolean startCompile(GlobalWork gw, TCBManajer tm, int slot, int i) {
        return startCompile(gw, tm, slot, i, null);
    }
    
    public boolean startCompile(GlobalWork gw, TCBManajer tm, int slot, int i, byte[] src) {
        if (MainPath == null) MainPath = AndroidData.getFile(Utility.activ, "").getAbsolutePath();
        Utility.getFolder(sufix);
        try {
            int[] idList = tm.IDList;
            int[] loadData = tm.LoadData;
            int[] loadFilter = tm.LoadFilter;
            GameData chrGameData = tm.ChrGameData[slot];

            String pacName = tm.GetResName2(gw, idList[slot], loadData[slot]);
            if (pacName == null) return false;

            File projectFolder = new File(dumpRoot(pacName) + sufix, pacName);

            // 1. Garantir que a pasta exista (Extrair se necessário)
            if (!projectFolder.exists()) {
                PacExtractor.extract(sufix, MainPath, pacName + ".pac", src);
                waitForExtraction(pacName); // Espera o PAC estar íntegro no disco
                // IMPORTANTE: Após extrair o PAC, a pasta do projeto é criada.
                // Mas os arquivos lá dentro podem precisar de build/limpeza inicial.
            } else {
                // Dump no formato antigo? Faz backup e converte para o formato novo.
                DumpMigrator.migrateIfNeeded(projectFolder, pacName);
                // Se a pasta já existia, limpamos arquivos temporários antigos
                cleanProjectFolder(dumpRoot(pacName) + sufix, pacName);
            }

            // 2. COMPILAR SEMPRE (Independente se acabou de extrair ou se já existia)
            // Isso garante que os .txt virão .bin/.cnv para o loadFromProjectFolder funcionar
            PacBuilder.build(projectFolder.getAbsolutePath());

            // 3. Carregamento para a memória
            if (pacName.equalsIgnoreCase("gamedata") || pacName.equalsIgnoreCase("text00")) {
                return true;
            }

            boolean okF = chrGameData.InitFromFolder(gw, projectFolder, i);
            return okF;

            //GameData result = this.loadFromProjectFolder(gw, pacName, 2, loadFilter[slot]);
            /*if (result != null) {
                chrGameData[slot] = result;
                return true;
            }*/
        } catch (Throwable e) {
            LogUtil.log("Compiler: " + e);
            e.printStackTrace();
        }
        return false;
    }
    
    /**
     * Compila/carrega uma SUBCHAR no modo Dump sem alterar os demais arquivos do PAC.
     * Procura primeiro sub.zip e, na ausência deste, a pasta sub/.
     */
    public boolean startCompileSub(GlobalWork gw, TCBManajer tm, GameData target, int slot, String sub, int i, byte[] src) {
        if (MainPath == null) MainPath = AndroidData.getFile(Utility.activ, "").getAbsolutePath();
        Utility.getFolder(sufix);
        try {
            String pacName = tm.GetResName2(gw, tm.IDList[slot], tm.LoadData[slot]);
            if (pacName == null) return false;

            File projectFolder = new File(dumpRoot(pacName) + sufix, pacName);
            if (!projectFolder.exists()) {
                PacExtractor.extract(sufix, MainPath, pacName + ".pac", src);
                waitForExtraction(pacName);
            } else {
                DumpMigrator.migrateIfNeeded(projectFolder, pacName);   // converte (com backup) se for formato antigo
            }

            File zipFile = null;
            File subFolder = null;
            File[] children = projectFolder.listFiles();
            if (children != null) {
                for (File child : children) {
                    String name = child.getName().toLowerCase(Locale.ROOT);
                    if (child.isFile() && name.equals(sub.toLowerCase(Locale.ROOT) + ".zip")) zipFile = child;
                    else if (child.isDirectory() && name.equals(sub.toLowerCase(Locale.ROOT))) subFolder = child;
                }
            }

            if (zipFile != null) {
                byte[] zip;
                try (FileInputStream in = new FileInputStream(zipFile)) {
                    zip = Utility.getBytes(in);
                }
                return target.InitFromZip(gw, zip, i, pacName, null);
            }
            if (subFolder != null) {
                PacBuilder.build(subFolder.getAbsolutePath());
                boolean okS = target.InitFromFolder(gw, subFolder, i);
                return okS;
            }
            LogUtil.log("startCompileSub: " + sub + " (.zip ou pasta) não encontrado em " + projectFolder);
        } catch (Throwable e) {
            LogUtil.log("Compiler: " + e);
            e.printStackTrace();
        }
        return false;
    }

    public GameData loadSpecial(GlobalWork gw, final String pacName, int cnvType, int loadFilter) {
      if (MainPath == null) MainPath = AndroidData.getFile(Utility.activ, "").getAbsolutePath();
      Utility.getFolder(sufix);
      try {
            File projectFolder = new File(dumpRoot(pacName) + sufix, pacName);

            // Pasta ainda inexistente: o que o extrator gravar já nasce no formato NOVO.
            final boolean fresh = !projectFolder.exists();
            // Formato antigo primeiro (com backup); depois o preenchimento não mistura formatos.
            DumpMigrator.migrateIfNeeded(projectFolder, pacName);
            // Completo = todos os arquivos listados no manifesto existem. Dumps antigos
            // sem manifesto são aceitos se tiverem .dumpfmt (extração/migração concluída)
            // e ao menos um arquivo real. Manifesto presente mas parcial continua sendo
            // reparado com extração temporária, sem sobrescrever arquivos existentes.
            // Dump já pronto + .pac de 0 bytes/ausente (é assim que o Dump é "ligado" no lugar do .pac):
            // não há de onde extrair; compila e carrega o que já está na pasta, sem exigir o manifesto.
            if (hasDumpFiles(projectFolder) && !pacUsable(pacName)) {
                LogUtil.log("Compiler.loadSpecial: " + pacName + ".pac vazio ou ausente; usando o Dump existente sem extrair");
            } else if (!DumpCompleteness.isComplete(projectFolder)) {
                // Usa o mesmo caminho de resolução do jogo: mod ativo, base e
                // assets; também remove a cifra gdgohan antes de extrair.
                final byte[] pacBytes = readPacBytes(pacName);
                final String tmpSufix = sufix + ".fill";
                DumpCompleteness.fillMissing(projectFolder, new File(MainPath + tmpSufix, pacName),
                        new DumpCompleteness.Extractor() {
                            public void run() throws Exception {
                                PacExtractor.extract(tmpSufix, MainPath, pacName + ".pac", pacBytes);
                            }
                        });
                waitForExtraction(pacName); // Aguarda arquivos reais, não só a existência da pasta
                // fillMissing não copia o marcador (.dumpfmt); sem ele a próxima carga reconvertia
                // um Dump recém-extraído como se fosse formato antigo.
                if (fresh) DumpMigrator.markCurrent(projectFolder);
            }
            cleanProjectFolder(dumpRoot(pacName) + sufix, pacName);

            // COMPILA SEMPRE, inclusive logo depois da extração: sem isto o
            // primeiro uso do modo Dump carregava só os .txt (InitFromFolder lê
            // .bin/.cnv/.dac), então gamedata/text00 abriam com as tabelas
            // vazias e o jogo caía. Só funcionava na segunda execução, quando a
            // pasta já existia e o build rodava no "else".
            PacBuilder.build(projectFolder.getAbsolutePath());

            boolean ok = this.InitFromFolder(gw, projectFolder, cnvType);

            // Dump quebrado (texto editado à mão com erro, build que falhou) não
            // pode impedir o jogo de abrir: sem as tabelas o TCBManajer cai no
            // primeiro InitTicket. Nesse caso lê o .pac original, como se o
            // modo Dump estivesse desligado.
            if (!ok || this.piGameData == null) {
                LogUtil.log("Compiler.loadSpecial: o Dump de " + pacName
                        + " não carregou; usando o .pac original");
                return loadOriginalPac(gw, pacName, cnvType, loadFilter);
            }
            return this;
            //return this.loadFromProjectFolder(gw, pacName, cnvType, loadFilter);
        
      } catch (Throwable e) {
        LogUtil.log("Compiler.loadSpecial: " + e);
        e.printStackTrace();
        return loadOriginalPac(gw, pacName, cnvType, loadFilter);
      }
    }

        private GameData loadFromProjectFolder(GlobalWork gw, String name, int cnvType, int loadFilter) {
        this.NAME = name;
        this.Dispose(gw);
        
        File folder = new File(dumpRoot(name) + sufix, name);
        File pacFile = AndroidData.getFile(Utility.activ, name + ".pac");
        
        if (!folder.exists() || !pacFile.exists()) return null;

        try {
            byte[] pacHeader = readHeader(pacFile, (int) pacFile.length());
            int dataCount = (pacHeader[0] & 255) | ((pacHeader[1] & 255) << 8);

            Method decodeMethod = GameData.class.getDeclaredMethod("decodeData", 
                GlobalWork.class, byte[].class, int.class, int.class, int.class, int.class, int.class);
            decodeMethod.setAccessible(true);

            for (int i = 0; i < dataCount; i++) {
                int tablePos = (i << 4) + 2;
                int type = ((pacHeader[tablePos + 8] & 255) << 24) | 
                           ((pacHeader[tablePos + 9] & 255) << 16) | 
                           ((pacHeader[tablePos + 10] & 255) << 8) | 
                           (pacHeader[tablePos + 11] & 255);
                
                String idx = String.format("%03d", i);

                // TRATAMENTO ESPECIAL PARA SPR
                if (type == TYPE_SPR) {
                    if ((loadFilter & 32) == 0) {
                        if (this.sprite != null) {
                            this.sprite.Dispose(gw);
                        }
                        // Instancia nossa classe que lê da pasta extraída
                        String sprPath = new File(folder, idx + ".spr").getAbsolutePath();
                        this.sprite = new CompilerSpriteData(sprPath);
                        this.sprite.Init(gw, 0, (byte[]) null); 
                    }
                } else {
                    // FLUXO NORMAL PARA PNG, BIN, ACT, etc.
                    byte[] fileData = getFileBytesByType(folder, idx, type);
                    if (fileData != null) {
                        decodeMethod.invoke(this, gw, fileData, 0, fileData.length, type, cnvType, loadFilter);
                    }
                }
            }
            return this;
        } catch (Exception e) {
            e.printStackTrace();
            return null;
        }
    }

    private byte[] getFileBytesByType(File folder, String idx, int type) throws IOException {
        File file = null;
        switch (type) {
            case TYPE_PNG: file = new File(folder, idx + ".png"); break;
            case TYPE_WAV: file = new File(folder, idx + ".wav"); break;
            case TYPE_ACT: file = new File(folder, idx + ".act"); break;
            case TYPE_BIN: file = new File(folder, idx + ".bin"); break;
            case TYPE_CNV: file = new File(folder, idx + ".cnv"); break;
            case TYPE_DAC: file = new File(folder, idx + ".dac"); break;
            case TYPE_SPR: 
                // Para o SPR, o arquivo binário principal fica dentro da subpasta
                file = new File(new File(folder, idx + ".spr"), idx + ".bin"); 
                break;
        }
        return (file != null && file.exists()) ? readFullFile(file) : null;
    }


    private Object getReflectedField(Object obj, String fieldName) throws Exception {
        Field f = obj.getClass().getDeclaredField(fieldName);
        f.setAccessible(true);
        return f.get(obj);
    }

    /**
     * Apaga só os binários que o build vai regenerar a partir de um .txt existente
     * (000.dac quando há 000.dac.txt etc.). A versão antiga montava o nome pelo índice
     * do bloco na tabela do .pac, mas o extrator grava BIN/CNV/DAC/ACT/SPR sempre como
     * "000" — apagava o arquivo errado (inclusive .act cru). Agora usa a lógica correta
     * do PacBuilder.
     */
    public void cleanProjectFolder(String path, String pacName) {
        String folderName = pacName.toLowerCase().endsWith(".pac") ? pacName.substring(0, pacName.length() - 4) : pacName;
        PacBuilder.cleanProjectFolder(new File(path, folderName));
    }

    private byte[] readFullFile(File f) throws IOException {
        byte[] b = new byte[(int) f.length()];
        try (FileInputStream in = new FileInputStream(f)) { in.read(b); }
        return b;
    }

    private byte[] readHeader(File f, int size) throws IOException {
        try (FileInputStream in = new FileInputStream(f)) {
            byte[] b = new byte[Math.min(size, (int)f.length())];
            in.read(b); return b;
        }
    }
    
        // Classe customizada para ignorar o Sub-PAC e ler os arquivos da pasta
        public static class CompilerSpriteData extends SpriteData {
        private String folderPath;

        public CompilerSpriteData(String path) {
            super();
            this.folderPath = path;
        }

        @Override
        public boolean Init(GlobalWork gw, int off, byte[] src) {
            try {
                Clear(gw);
                File sprFolder = new File(this.folderPath);
                if (!sprFolder.exists()) return false;

                File[] files = sprFolder.listFiles();
                if (files == null) return false;
                Arrays.sort(files, new Comparator<File>() {
                    @Override public int compare(File a, File b) {
                        return a.getName().compareTo(b.getName());
                    }
                });

                // Prepara o acesso ao método loadTexture via Reflection
                Method loadTextureMethod = AndroidGLTexture.class.getDeclaredMethod("loadTexture", 
                    javax.microedition.khronos.opengles.GL10.class, byte[].class, int.class, int.class, boolean.class);
                loadTextureMethod.setAccessible(true);

                for (File f : files) {
                    String name = f.getName().toLowerCase();
                    byte[] fData = null;
                    
                    // Lendo o arquivo
                    try (FileInputStream in = new FileInputStream(f)) {
                        fData = new byte[(int) f.length()];
                        in.read(fData);
                    }

                    if (name.endsWith(".png")) {
                        AndroidGLTexture tex = new AndroidGLTexture();
                        // Invocação via Reflection para ignorar a restrição de visibilidade
                        boolean success = (boolean) loadTextureMethod.invoke(tex, gw.gl, fData, 0, fData.length, true);
                        if (success) {
                            this._imageList.add(tex);
                        }
                    } else if (name.endsWith(".bin")) {
                        this.pData[0] = fData;
                    }
                }
                return true;
            } catch (Exception e) {
                e.printStackTrace();
                return false;
            }
        }
    }
}
