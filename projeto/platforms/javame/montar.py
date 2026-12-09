#!/usr/bin/env python3
"""Monta o jogo para celulares com Java (MIDP 2.0 / CLDC 1.1).
Uso: python montar.py <pasta assets do jogo> [--telas 240,176,128] [--chars auto|0,1,2...] [--saida build-javame] [--jdk pasta] [--gcc gcc]
Se a pasta tiver Dump/ (modo Dump do jogo), os .pac sao compilados antes pelo PacTool.jar (--pac-tool)."""
import argparse, glob, os, re, shutil, struct, subprocess, sys, tempfile, zipfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'projeto', 'Tools'))
import pac_tool
SIZES = {3: 5, 4: 5, 5: 9, 6: 9, 7: 3, 8: 3, 9: 5, 10: 5, 11: 5, 12: 5}


def cldc(d):
    """Classe do Java 8 -> classe que o celular aceita: versao antiga, StringBuffer no lugar de StringBuilder e StackMap no formato do CLDC."""
    n, pool, p = struct.unpack_from('>H', d, 8)[0], [None], 10
    while len(pool) < n:
        t = d[p]
        if t == 1:
            ln = struct.unpack_from('>H', d, p + 1)[0]
            pool.append((1, d[p + 3:p + 3 + ln].replace(b'java/lang/StringBuilder', b'java/lang/StringBuffer')))
            p += 3 + ln
        else:
            pool.append((t, d[p:p + SIZES[t]]))                 # KeyError: recurso que o CLDC nao tem (lambda, por exemplo)
            p += SIZES[t]
            if t in (5, 6):
                pool.append(None)
    utf = lambda k: pool[k][1]
    cls = lambda k: utf(struct.unpack('>H', pool[k][1][1:])[0])
    names = {e[1]: k for k, e in enumerate(pool) if e and e[0] == 1}
    this = struct.unpack_from('>H', d, p + 2)[0]

    def cp_class(name):
        for k, e in enumerate(pool):
            if e and e[0] == 7 and cls(k) == name:
                return k
        if name not in names:
            pool.append((1, name))
            names[name] = len(pool) - 1
        pool.append((7, struct.pack('>BH', 7, names[name])))
        return len(pool) - 1

    def vtype(b, q):                                            # um tipo do verificador
        size = 3 if b[q] in (7, 8) else 1
        return bytes(b[q:q + size]), q + size

    def arguments(desc, static, ctor):
        loc = [] if static else [b'\x06' if ctor else struct.pack('>BH', 7, this)]
        s, q = desc[1:desc.index(b')')], 0
        while q < len(s):
            a = q
            while s[q:q + 1] == b'[':
                q += 1
            q = s.index(b';', q) + 1 if s[q:q + 1] == b'L' else q + 1
            t = s[a:q]
            if t[:1] in (b'L', b'['):
                loc.append(struct.pack('>BH', 7, cp_class(t[1:-1] if t[:1] == b'L' else t)))
            else:
                loc.append({b'J': b'\x04', b'F': b'\x02', b'D': b'\x03'}.get(t, b'\x01'))
        return loc

    def frames(b, loc):
        cnt, q, off, o = struct.unpack_from('>H', b)[0], 2, -1, b''

        def many(q):
            k, q, r = struct.unpack_from('>H', b, q)[0], q + 2, []
            for _ in range(k):
                v, q = vtype(b, q)
                r.append(v)
            return r, q
        for _ in range(cnt):
            t, q, stack = b[q], q + 1, []
            if t < 128:
                delta = t & 63
                if t >= 64:
                    v, q = vtype(b, q)
                    stack = [v]
            else:
                delta, q = struct.unpack_from('>H', b, q)[0], q + 2
                if t == 247:
                    v, q = vtype(b, q)
                    stack = [v]
                elif 248 <= t <= 250:
                    loc = loc[:t - 251]
                elif 252 <= t <= 254:
                    loc = list(loc)
                    for _ in range(t - 251):
                        v, q = vtype(b, q)
                        loc.append(v)
                elif t == 255:
                    loc, q = many(q)
                    stack, q = many(q)
            off += delta + 1
            o += struct.pack('>HH', off, len(loc)) + b''.join(loc) + struct.pack('>H', len(stack)) + b''.join(stack)
        return struct.pack('>H', cnt) + o

    def attrs(src, q, loc):
        cnt, q, o, kept = struct.unpack_from('>H', src, q)[0], q + 2, b'', 0
        for _ in range(cnt):
            name, ln = struct.unpack_from('>HI', src, q)
            b, q = src[q + 6:q + 6 + ln], q + 6 + ln
            if utf(name) == b'Code':
                h = 8 + struct.unpack_from('>I', b, 4)[0]
                h += 2 + 8 * struct.unpack_from('>H', b, h)[0]
                b = b[:h] + attrs(b, h, loc)[0]
            elif utf(name) == b'StackMapTable':
                b = frames(b, loc)
            elif utf(name) not in (b'ConstantValue', b'Exceptions', b'InnerClasses'):
                continue
            kept += 1
            o += struct.pack('>HI', name, len(b)) + b
        return struct.pack('>H', kept) + o, q

    q = p + 6
    q += 2 + 2 * struct.unpack_from('>H', d, q)[0]
    out = d[p:q]
    for _ in range(2):                                          # campos e metodos
        k = struct.unpack_from('>H', d, q)[0]
        out, q = out + d[q:q + 2], q + 2
        for _ in range(k):
            acc, name, desc = struct.unpack_from('>HHH', d, q)
            a, e = attrs(d, q + 6, arguments(utf(desc), acc & 8, utf(name) == b'<init>') if utf(desc)[:1] == b'(' else [])
            out, q = out + d[q:q + 6] + a, e
    out += attrs(d, q, [])[0]
    if b'StackMapTable' in names:
        pool[names[b'StackMapTable']] = (1, b'StackMap')
    head = b''.join(struct.pack('>BH', 1, len(e[1])) + e[1] if e[0] == 1 else e[1] for e in pool if e)
    return struct.pack('>IHHH', 0xCAFEBABE, 0, 47, len(pool)) + head + out


def link_tree(src, dst):
    """Hardlinks (ou copia) de src dentro de dst; o arquivo ja existente em dst e removido antes,
    para nunca escrever atraves de um link que aponte para a origem."""
    for root, _, files in os.walk(src):
        out = os.path.normpath(os.path.join(dst, os.path.relpath(root, src)))
        os.makedirs(out, exist_ok=True)
        for f in files:
            d = os.path.join(out, f)
            if os.path.lexists(d):
                os.unlink(d)
            try:
                os.link(os.path.join(root, f), d)
            except OSError:
                shutil.copy2(os.path.join(root, f), d)


def merge_over(base_dir, mod_dir):
    """(pasta, cleanup): assets do jogo base com os do mod por cima. Como no jogo, o que o mod
    nao traz (back00.pac, char*.pac, sons...) vem da base."""
    work = tempfile.mkdtemp(prefix='tcb-javame-merge-')
    merged = os.path.join(work, 'assets')
    link_tree(base_dir, merged)
    link_tree(mod_dir, merged)
    return merged, lambda: shutil.rmtree(work, ignore_errors=True)


def discover_chars(asset_root):
    """Numeros dos lutadores que a pasta traz: todo charNN.pac (char01.pac, char13.pac, char100.pac...).
    Nao ha mais limite de 13; o unico teto e o da tela de escolha do celular (ids de 0 a 255)."""
    if not os.path.isdir(asset_root):
        return []
    found = {int(m[1]) for f in os.listdir(asset_root) for m in [re.fullmatch(r'char(\d+)\.pac', f, re.I)] if m}
    return sorted(found)


def parse_chars(spec, asset_root):
    """--chars: 'auto' (padrao, todos os char*.pac da pasta) ou lista 0,1,2,..."""
    spec = (spec or '').strip().lower()
    chars = discover_chars(asset_root) if spec in ('', 'auto', 'all', 'todos') else [int(c) for c in spec.split(',') if c.strip()]
    if any(c < 0 or c > 255 for c in chars):
        print('AVISO: o JavaME guarda o numero do lutador em 1 byte; ignorando ids fora de 0..255', file=sys.stderr)
        chars = [c for c in chars if 0 <= c <= 255]
    return chars


PERMISSOES = 'MIDlet-Permissions-Opt: ' + ', '.join('javax.microedition.io.Connector.' + p for p in ('bluetooth.client', 'bluetooth.server', 'socket', 'serversocket')) + '\n'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('assets')
    ap.add_argument('--telas', default='240,176,128')
    ap.add_argument('--chars', default='auto', help="lutadores: 'auto' (todo char*.pac da pasta, sem limite) ou lista 0,1,2,...")
    ap.add_argument('--saida', default=os.path.join(ROOT, 'build-javame'))
    ap.add_argument('--jdk', default=os.environ.get('JAVA_HOME', ''))
    ap.add_argument('--gcc', default=next(iter(glob.glob(os.path.join(ROOT, 'toolchain/w64devkit/bin/gcc.exe'))), shutil.which('gcc')))
    ap.add_argument('--font', default='')
    ap.add_argument('--so-codigo', action='store_true', help='usa os recursos ja gerados')
    ap.add_argument('--mod-assets', default='', help='pasta de assets do mod; gera também os JARs -mod')
    ap.add_argument('--pac-tool', default='', help='PacTool.jar para compilar a pasta Dump (padrao: $PAC_TOOL ou projeto/Tools/pac_tool/build/PacTool.jar)')
    o = ap.parse_args()
    javac = os.path.join(o.jdk, 'bin', 'javac') if o.jdk else 'javac'
    font = o.font or next((f for f in (os.path.join(o.assets, 'font.ttf'), os.path.join(o.assets, '..', 'font.ttf')) if os.path.exists(f)), '')
    pc, app = os.path.join(o.saida, 'pc'), os.path.join(o.saida, 'app')
    for x in (pc, app):
        shutil.rmtree(x, ignore_errors=True)
        os.makedirs(x)

    def compile(*a):
        subprocess.run([javac, '--release', '8', '-g:none', '-encoding', 'UTF-8', '-Xlint:-options', *a], check=True)
    compile('-d', pc, *glob.glob(os.path.join(HERE, 'pc', '*.java')), *glob.glob(os.path.join(HERE, '..', 'rede-jme', 'pc', '*.java')))                               # javax.microedition para o PC
    compile('-cp', pc, '-d', app, *glob.glob(os.path.join(HERE, 'src', '*.java')), *glob.glob(os.path.join(HERE, '..', 'rede-jme', '*.java')))
    import recursos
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
        if label == 'mod' and os.path.isdir(view):
            view, cleanup = merge_over(prepared['base'], view)
            prepared[label] = view
            cleanups.append(cleanup)
    try:
        for w in map(int, o.telas.split(',')):
            for label, _ in variants:
                asset_root = prepared[label]
                res = os.path.join(o.saida, 'res%d-%s' % (w, label))
                if not o.so_codigo:
                    shutil.rmtree(res, ignore_errors=True)
                    mod_font = font if label == 'base' else ''
                    chars = parse_chars(o.chars, asset_root)
                    if not chars:
                        sys.exit('Nenhum char*.pac em %s' % asset_root)
                    recursos.generate(asset_root, res, w, chars, mod_font, o.gcc)
                jar = os.path.join(o.saida, 'TapBattle-%d-%s.jar' % (w, label))
                midname = 'Tap Battle' + (' Mod' if label == 'mod' else '')
                man = 'MIDlet-Name: %s\nMIDlet-Version: 1.0.0\nMIDlet-Vendor: GdGohan\nMIDlet-Icon: /icon.png\nMIDlet-1: %s, /icon.png, Tcb\n' % (midname, midname) + 'MicroEdition-Configuration: CLDC-1.1\nMicroEdition-Profile: MIDP-2.0\n' + PERMISSOES
                with zipfile.ZipFile(jar, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
                    z.writestr('META-INF/MANIFEST.MF', 'Manifest-Version: 1.0\n' + man, zipfile.ZIP_DEFLATED)
                    for f in sorted(glob.glob(os.path.join(app, '*.class'))):
                        with open(f, 'rb') as h: z.writestr(os.path.basename(f), cldc(h.read()), zipfile.ZIP_DEFLATED)
                    for root, _, files in os.walk(res):
                        for f in sorted(files): z.write(os.path.join(root, f), os.path.relpath(os.path.join(root, f), res).replace('\\','/'))
                with open(jar[:-1] + 'd', 'w', newline='\n') as f:
                    f.write(man + 'MIDlet-Jar-URL: %s\nMIDlet-Jar-Size: %d\n' % (os.path.basename(jar), os.path.getsize(jar)))
                print(jar, os.path.getsize(jar) // 1024, 'KB')
    finally:
        for cleanup in cleanups:
            cleanup()


if __name__ == '__main__':
    main()
