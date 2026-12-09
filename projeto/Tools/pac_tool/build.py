#!/usr/bin/env python3
"""Compila o PacTool (PacTool.jar) a partir das classes do jogo.

O PacTool é o PacBuilder + RealPacBuilder + PacExtractor do jogo sem o Android:
usa os MESMOS arquivos de java/builder, java/extractor, java/util, java/Extras,
java/ExtractBinChar, java/legacy e java/DumpMigrator, com quatro stubs mínimos
(GameData.isZip, DbExtractor sem Apache POI, LogUtil e BitmapFactory). Assim o
Dump compilado pelos montadores JavaME sai idêntico ao que o jogo/app geraria.

Uso:
    python projeto/Tools/pac_tool/build.py [--jdk PASTA] [--out arquivo.jar]

Precisa de um JDK (javac 8 a 25). Sem --jdk, usa o javac do PATH ou o JAVA_HOME.
"""
import argparse
import glob
import os
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
# java/ fica dentro de projeto/ (HERE = projeto/Tools/pac_tool). Caminho relativo a
# esta pasta: funciona no layout do repositório git (raiz > projeto/) e no ZIP do projeto.
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))


def find_java_dir():
    """Acha a pasta java/: projeto/java (ZIP do projeto) ou <raiz do repo>/java (git)."""
    for base in (ROOT, os.path.dirname(ROOT)):
        cand = os.path.join(base, 'java')
        if os.path.isdir(os.path.join(cand, 'builder')):
            return cand
    sys.exit('pasta java/ (com builder/) nao encontrada em %s nem em %s'
             % (ROOT, os.path.dirname(ROOT)))


JAVA = find_java_dir()
DEFAULT_JAR = os.path.join(HERE, 'build', 'PacTool.jar')

PACKAGE_RE = re.compile(r'^\s*package\s+([\w.]+)\s*;', re.M)

STUBS = {
    'com/gdgohan/tapbattle/apk/GameData.java': '''package com.gdgohan.tapbattle.apk;

import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;

/** Stub do GameData do app: só o que o PacExtractor usa (detecção de PAC em ZIP). */
public final class GameData {
    private GameData() {}

    public static boolean isZip(byte[] data) {
        return data != null && data.length > 4
                && data[0] == 0x50 && data[1] == 0x4B && data[2] == 0x03 && data[3] == 0x04;
    }

    public static boolean isZipFast(File file) {
        try (FileInputStream fis = new FileInputStream(file)) {
            byte[] h = new byte[4];
            if (fis.read(h) != 4) return false;
            return h[0] == 0x50 && h[1] == 0x4B && h[2] == 0x03 && h[3] == 0x04;
        } catch (IOException e) {
            return false;
        }
    }
}
''',
    'com/gdgohan/tapbattle/apk/LogUtil.java': '''package com.gdgohan.tapbattle.apk;

/** Stub do LogUtil do app (o DumpMigrator loga por aqui). */
public final class LogUtil {
    private LogUtil() {}

    public static void log(String msg) {
        if (System.getenv("PACTOOL_LOG") != null) System.err.println(msg);
    }
}
''',
    'com/zue/gd/util/DbExtractor.java': '''package com.zue.gd.util;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;

/**
 * Stub do DbExtractor: o original usa Apache POI para abrir arquivos .db do
 * Office, que não fazem parte do .pac do jogo. Aqui o bloco é gravado cru, em
 * NN.db, para o dump não perder o dado (e o build ignora .db, como no jogo).
 */
public final class DbExtractor {
    private DbExtractor() {}

    public static void process(String pacName, String index, byte[] src,
                               int dataPos, int dataSize, File outDir) throws IOException {
        if (!outDir.exists()) outDir.mkdirs();
        FileOutputStream out = new FileOutputStream(new File(outDir, index + ".db"));
        try {
            out.write(src, dataPos, dataSize);
        } finally {
            out.close();
        }
    }
}
''',
    'android/graphics/BitmapFactory.java': '''package android.graphics;

import java.io.FileInputStream;
import java.io.IOException;

/**
 * Stub mínimo do BitmapFactory do Android: SprBuilder/SprExtractor só chamam
 * decodeFile com inJustDecodeBounds para pegar a largura/altura de um .webp
 * (para $CROP/$MID automáticos). Aqui as dimensões saem do cabeçalho RIFF/VP8
 * ou PNG, sem decodificar a imagem.
 */
public final class BitmapFactory {

    public static final class Options {
        public boolean inJustDecodeBounds;
        public int outWidth;
        public int outHeight;
    }

    private BitmapFactory() {}

    public static Object decodeFile(String path, Options opts) {
        try {
            byte[] h = head(path, 64 * 1024);
            int[] wh = webpSize(h);
            if (wh == null) wh = pngSize(h);
            if (wh != null) {
                opts.outWidth = wh[0];
                opts.outHeight = wh[1];
            }
        } catch (Throwable ignored) {
            // dimensões desconhecidas: quem chamou trata outWidth <= 0
        }
        return null;
    }

    private static byte[] head(String path, int max) throws IOException {
        FileInputStream in = new FileInputStream(path);
        try {
            byte[] b = new byte[max];
            int off = 0, r;
            while (off < max && (r = in.read(b, off, max - off)) > 0) off += r;
            if (off == max) return b;
            byte[] cut = new byte[off];
            System.arraycopy(b, 0, cut, 0, off);
            return cut;
        } finally {
            in.close();
        }
    }

    private static int le32(byte[] b, int p) {
        return (b[p] & 0xFF) | ((b[p + 1] & 0xFF) << 8) | ((b[p + 2] & 0xFF) << 16) | ((b[p + 3] & 0xFF) << 24);
    }

    private static int le24(byte[] b, int p) {
        return (b[p] & 0xFF) | ((b[p + 1] & 0xFF) << 8) | ((b[p + 2] & 0xFF) << 16);
    }

    private static int[] webpSize(byte[] b) {
        if (b.length < 30 || b[0] != 'R' || b[1] != 'I' || b[2] != 'F' || b[3] != 'F'
                || b[8] != 'W' || b[9] != 'E' || b[10] != 'B' || b[11] != 'P') {
            return null;
        }
        String chunk = new String(b, 12, 4, java.nio.charset.StandardCharsets.US_ASCII);
        if (chunk.equals("VP8X")) {
            return new int[]{le24(b, 24) + 1, le24(b, 27) + 1};
        }
        if (chunk.equals("VP8L")) {
            int bits = le32(b, 21);
            return new int[]{(bits & 0x3FFF) + 1, ((bits >> 14) & 0x3FFF) + 1};
        }
        if (chunk.equals("VP8 ")) {
            return new int[]{le32(b, 26) & 0x3FFF, le32(b, 28) & 0x3FFF};
        }
        return null;
    }

    private static int[] pngSize(byte[] b) {
        if (b.length < 24 || (b[0] & 0xFF) != 0x89 || b[1] != 'P' || b[2] != 'N' || b[3] != 'G') return null;
        int w = ((b[16] & 0xFF) << 24) | ((b[17] & 0xFF) << 16) | ((b[18] & 0xFF) << 8) | (b[19] & 0xFF);
        int h = ((b[20] & 0xFF) << 24) | ((b[21] & 0xFF) << 16) | ((b[22] & 0xFF) << 8) | (b[23] & 0xFF);
        return new int[]{w, h};
    }
}
''',
    'com/gdgohan/tapbattle/apk/Utility.java': '''package com.gdgohan.tapbattle.apk;

/** Stub da Utility do app: os builders "legacy" (usados pelo DumpMigrator) logam por aqui. */
public final class Utility {
    private Utility() {}

    public static boolean DebugMode2() {
        return false;
    }

    public static void showToast(String msg) {
    }
}
''',
}


def source_files():
    pats = [
        os.path.join(JAVA, 'builder', '*.java'),
        os.path.join(JAVA, 'builder', 'bin', '*.java'),
        os.path.join(JAVA, 'builder', 'dac', '*.java'),
        os.path.join(JAVA, 'util', '*.java'),
        os.path.join(JAVA, 'ExtractBinChar', '*.java'),
        os.path.join(JAVA, 'Extras', '*.java'),
        os.path.join(JAVA, 'extractor', '*.java'),
        os.path.join(JAVA, 'legacy', '*.java'),
        os.path.join(JAVA, 'DumpMigrator.java'),
        os.path.join(HERE, 'src', '*.java'),
    ]
    out = []
    for p in pats:
        out += sorted(glob.glob(p))
    # DbExtractor real depende de Apache POI; o stub entra no lugar dele.
    return [f for f in out if os.path.basename(f) != 'DbExtractor.java']


def package_of(path):
    with open(path, encoding='utf-8', errors='replace') as f:
        m = PACKAGE_RE.search(f.read())
    return m.group(1) if m else ''


def javac_of(jdk):
    if jdk:
        return os.path.join(jdk, 'bin', 'javac')
    return shutil.which('javac') or 'javac'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--jdk', default=os.environ.get('JAVA_HOME', ''))
    ap.add_argument('--out', default=DEFAULT_JAR)
    ap.add_argument('--release', default='8', help='versão do bytecode (8 roda em qualquer JDK)')
    a = ap.parse_args()

    javac = javac_of(a.jdk)
    if not (os.path.isfile(javac) or shutil.which(javac)):
        sys.exit('javac nao encontrado (%s). Instale um JDK ou passe --jdk PASTA.' % javac)

    work = tempfile.mkdtemp(prefix='pactool-')
    try:
        src = os.path.join(work, 'src')
        # O javac exige a pasta do pacote (java/util/CompileError.java seria
        # lido como java.util.CompileError): copia cada fonte para o caminho
        # certo antes de compilar.
        seen = {}
        for path in source_files():
            pkg = package_of(path)
            dst = os.path.join(src, pkg.replace('.', os.sep), os.path.basename(path))
            if dst in seen:
                sys.exit('duas classes com o mesmo nome no pacote %s: %s e %s'
                         % (pkg, seen[dst], path))
            seen[dst] = path
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copyfile(path, dst)
        for rel, text in STUBS.items():
            dst = os.path.join(src, rel.replace('/', os.sep))
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            with open(dst, 'w', encoding='utf-8') as f:
                f.write(text)

        classes = os.path.join(work, 'classes')
        os.makedirs(classes)
        files = []
        for root, _, fs in os.walk(src):
            files += [os.path.join(root, f) for f in fs if f.endswith('.java')]
        argfile = os.path.join(work, 'sources.txt')
        with open(argfile, 'w', encoding='utf-8') as f:
            for s in sorted(files):
                f.write('"%s"\n' % s.replace('\\', '\\\\'))
        # -sourcepath vazio: o javac nao deve procurar fontes sozinho (o cwd
        # tem java/util/..., que ele confundiria com o pacote java.util).
        cmd = [javac, '--release', a.release, '-encoding', 'UTF-8', '-nowarn',
               '-Xlint:-options', '-sourcepath', '', '-d', classes, '@' + argfile]
        print('javac %d arquivos...' % len(files))
        subprocess.run(cmd, check=True)

        out = os.path.abspath(a.out)
        os.makedirs(os.path.dirname(out), exist_ok=True)
        if os.path.exists(out):
            os.remove(out)
        with zipfile.ZipFile(out, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
            man = ('Manifest-Version: 1.0\r\nMain-Class: tcb.pactool.PacTool\r\n'
                   'Created-By: PacTool build.py\r\n\r\n')
            z.writestr('META-INF/MANIFEST.MF', man)
            for root, _, fs in os.walk(classes):
                for name in sorted(fs):
                    full = os.path.join(root, name)
                    z.write(full, os.path.relpath(full, classes).replace('\\', '/'))
        print('ok', out, os.path.getsize(out) // 1024, 'KB')
    finally:
        shutil.rmtree(work, ignore_errors=True)


if __name__ == '__main__':
    main()
