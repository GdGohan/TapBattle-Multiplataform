#!/usr/bin/env python3
"""Jogo original (motor de 2013) para celulares com MIDP 2.0, CLDC 1.1 e M3G (JSR-184).
Uso: python montar.py <pasta assets> [--chars auto|0,1,2...] [--cartas] [--escala 2] [--jdk pasta]
Se a pasta tiver Dump/ (modo Dump do jogo), os .pac sao compilados antes pelo PacTool.jar (--pac-tool)."""
import argparse, glob, os, re, shutil, struct, subprocess, sys, zipfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'javame')]
import importlib.util
sp = importlib.util.spec_from_file_location('base', os.path.join(HERE, '..', 'javame', 'montar.py'))
base = importlib.util.module_from_spec(sp)
sp.loader.exec_module(base)
ROOT = base.ROOT
sys.path.insert(0, os.path.join(ROOT, 'projeto', 'Tools'))
import pac_tool
# Metodos de java.* que o CLDC 1.1 tem (so os usados aqui); qualquer outro interrompe a montagem.
CLDC = {'Hashtable': 'get', 'Random': '<init> nextInt', 'Object': '<init> getClass equals hashCode', 'Math': 'abs min max sin cos sqrt ceil floor', 'System': 'getProperty arraycopy currentTimeMillis gc', 'Thread': '<init> start sleep join',
        'String': '<init> length charAt equals substring indexOf startsWith toCharArray valueOf getBytes trim compareTo', 'Class': 'getResourceAsStream',
        'StringBuffer': '<init> append toString length', 'Integer': '<init> parseInt intValue toString', 'Throwable': 'printStackTrace getMessage', 'Exception': '<init> printStackTrace',
        'RuntimeException': '<init>', 'Vector': '<init> copyInto addElement elementAt size removeAllElements', 'InputStream': 'read close available', 'DataInputStream': '<init> readShort readFully close',
        'ByteArrayInputStream': '<init>', 'IOException': '<init> getMessage', 'OutputStream': 'write flush close'}


def check(name, d):
    n, p, pool, i = struct.unpack_from('>H', d, 8)[0], 10, {}, 1
    while i < n:
        t = d[p]
        ln = 3 + struct.unpack_from('>H', d, p + 1)[0] if t == 1 else base.SIZES[t]
        pool[i] = d[p:p + ln]
        p, i = p + ln, i + (2 if t in (5, 6) else 1)
    u = lambda k: pool[k][3:].decode('utf-8', 'replace')
    bad = set()
    for e in pool.values():
        if e[0] in (10, 11):
            c, nt = struct.unpack('>HH', e[1:])
            cls, m = u(struct.unpack('>H', pool[c][1:])[0]), u(struct.unpack('>H', pool[nt][1:3])[0])
            if cls.startswith('java/') and m not in CLDC.get(cls.split('/')[-1], '').split():
                bad.add(cls + '.' + m)
    return ['%s: %s' % (name, b) for b in sorted(bad)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('assets')
    ap.add_argument('--chars', default='auto', help="lutadores: 'auto' (todo char*.pac da pasta, sem limite) ou lista 0,1,2,...")
    ap.add_argument('--cartas', action='store_true', help='inclui as imagens das cartas')
    ap.add_argument('--escala', type=int, default=2, help='1: texturas inteiras (512); 2: metade, que todo celular aceita')
    ap.add_argument('--saida', default=os.path.join(ROOT, 'build-javame-m3g'))
    ap.add_argument('--jdk', default=os.environ.get('JAVA_HOME', ''))
    ap.add_argument('--gcc', default=next(iter(glob.glob(os.path.join(ROOT, 'toolchain/w64devkit/bin/gcc.exe'))), shutil.which('gcc')))
    ap.add_argument('--so-codigo', action='store_true')
    ap.add_argument('--mod-assets', default='', help='pasta de assets do mod; gera também o JAR -mod')
    ap.add_argument('--pac-tool', default='', help='PacTool.jar para compilar a pasta Dump (padrao: $PAC_TOOL ou projeto/Tools/pac_tool/build/PacTool.jar)')
    o = ap.parse_args()
    javac = os.path.join(o.jdk, 'bin', 'javac') if o.jdk else 'javac'
    pc, app, res = (os.path.join(o.saida, x) for x in ('pc', 'app', 'res'))
    for x in (pc, app):
        shutil.rmtree(x, ignore_errors=True)
        os.makedirs(x)

    def compile(*a):
        subprocess.run([javac, '--release', '8', '-g:none', '-encoding', 'UTF-8', '-nowarn', '-Xlint:-options', *a], check=True)
    g = lambda *x: glob.glob(os.path.join(HERE, *x))
    compile('-d', pc, *g('..', 'javame', 'pc', '*.java'), *g('..', 'rede-jme', 'pc', '*.java'), *g('pc', '*.java'))
    compile('-cp', pc, '-d', app, *g('motor', '*.java'), *g('src', '*.java'), *g('..', 'rede-jme', '*.java'))
    variants = [('base', o.assets)]
    if o.mod_assets and os.path.isdir(o.mod_assets): variants.append(('mod', o.mod_assets))
    # Dump/ (texto do modo Dump do jogo) vira .pac antes de gerar os recursos;
    # sem Dump, a pasta devolvida e a propria.
    prepared, cleanups = {}, []
    for label, asset_root in variants:
        # Sem a pasta (--so-codigo com um nome qualquer) nao ha Dump para compilar.
        view, cleanup = (pac_tool.prepare_assets(asset_root, o.pac_tool)
                         if os.path.isdir(asset_root) else (asset_root, lambda: None))
        prepared[label] = view
        cleanups.append(cleanup)
    try:
        for label, _ in variants:
            asset_root = prepared[label]
            res = os.path.join(o.saida, 'res-' + label)
            if not o.so_codigo:
                shutil.rmtree(res, ignore_errors=True)
                import dados
                chars = set(base.parse_chars(o.chars, asset_root))
                names = []
                for f in sorted(os.listdir(asset_root)):
                    m = re.fullmatch(r'([a-z_]+)(\d*)\.(pac|bin|png)', f)
                    if not m or m[3] == 'png' and f != 'loading.png' or m[3] == 'bin' and m[1] not in ('save', 'text', 'info', 'update', 'send'):
                        continue
                    if m[1] in ('char', 'chardemo') and int(m[2]) not in chars or m[1] == 'charf' and int(m[2][:2]) not in chars or m[1] == 'card' and not o.cartas:
                        continue
                    names.append(f)
                d = dados.Data(asset_root, res, o.escala)
                d.run(names)
                d.icon(o.assets if label != 'base' else None)
                if o.gcc: d.sounds(o.gcc)
            jar, bad = os.path.join(o.saida, 'TapBattle-M3G-%s.jar' % label), []
            man = 'MIDlet-Name: Tap Battle M3G\nMIDlet-Version: 1.0.0\nMIDlet-Vendor: GdGohan\nMIDlet-Icon: /icon.png\nMIDlet-1: Tap Battle, /icon.png, Jogo\nMicroEdition-Configuration: CLDC-1.1\nMicroEdition-Profile: MIDP-2.0\n' + base.PERMISSOES
            with zipfile.ZipFile(jar, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
                z.writestr('META-INF/MANIFEST.MF', 'Manifest-Version: 1.0\n' + man)
                for f in sorted(glob.glob(os.path.join(app, '*.class'))):
                    with open(f, 'rb') as h:
                        c = base.cldc(h.read())
                    bad += check(os.path.basename(f), c)
                    z.writestr(os.path.basename(f), c, zipfile.ZIP_DEFLATED)
                for r, _, fs in os.walk(res):
                    for f in sorted(fs):
                        z.write(os.path.join(r, f), os.path.relpath(os.path.join(r, f), res).replace('\\', '/'))
            with open(jar[:-1] + 'd', 'w', newline='\n') as f:
                f.write(man + 'MIDlet-Jar-URL: %s\nMIDlet-Jar-Size: %d\n' % (os.path.basename(jar), os.path.getsize(jar)))
            print(jar, os.path.getsize(jar) // 1024, 'KB')
            if bad:
                sys.exit('Funcoes que o CLDC nao tem:\n' + '\n'.join(bad))
    finally:
        for cleanup in cleanups:
            cleanup()


if __name__ == '__main__':
    main()
