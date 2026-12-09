#!/usr/bin/env python3
"""PacTool para os montadores: compila a pasta Dump (modo Dump do jogo) em .pac.

O jogo e o app empacotam o Dump textual (.bin.txt/.cnv.txt/.dac.txt e pastas
.spr/*.bin.txt) com o PacBuilder + RealPacBuilder. Aqui a mesma lógica roda no
PacTool.jar (compilado de java/builder + java/extractor por
projeto/Tools/pac_tool/build.py), para os montadores JavaME (e qualquer script)
tratarem mods que só trazem a pasta Dump, sem depender de .pac pronto.

Fluxo típico nos montadores:

    from pac_tool import prepare_assets
    assets, cleanup = prepare_assets(pasta_assets)   # gera os .pac numa "vista" temporária
    try:
        ...gera os recursos lendo de assets...
    finally:
        cleanup()

Sem Dump na pasta, prepare_assets devolve a própria pasta (custo zero).
"""
import os
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
# Relativo a este arquivo (Tools/): vale no layout git (repo > projeto/) e no ZIP.
DEFAULT_JAR = os.path.join(HERE, 'pac_tool', 'build', 'PacTool.jar')

TEXT_SOURCES = ('.bin.txt', '.cnv.txt', '.dac.txt')
BIN_TYPES = {
    '.png': b'png\0', '.act': b'act\0', '.bin': b'bin\0', '.cnv': b'cnv\0',
    '.dac': b'dac\0', '.gdt': b'gdt\0', '.wav': b'wav\0', '.mp4': b'vid\0', '.webp': b'web\0',
}
SPR_TYPES = {'.bin': b'bin\0', '.png': b'png\0', '.webp': b'web\0'}


class PacToolError(RuntimeError):
    pass


# --------------------------------------------------------------------- jar

def find_jar(explicit=''):
    """PacTool.jar: --pac-tool, $PAC_TOOL ou o build do repositório."""
    for c in (explicit, os.environ.get('PAC_TOOL', ''), DEFAULT_JAR):
        if c and os.path.isfile(c):
            return os.path.abspath(c)
    return ''


def java_exe():
    return os.environ.get('JAVA', '') or shutil.which('java') or 'java'


def run(jar, *args, check=True, quiet=False):
    cmd = [java_exe(), '-jar', jar] + [str(a) for a in args]
    if not quiet:
        print('  ' + ' '.join(cmd[1:]))
    proc = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                          universal_newlines=True, encoding='utf-8', errors='replace')
    if proc.stdout and not quiet:
        sys.stdout.write(proc.stdout)
    if check and proc.returncode != 0:
        msg = (proc.stderr or proc.stdout or '').strip()
        raise PacToolError('PacTool falhou (%d): %s' % (proc.returncode, msg or 'sem mensagem'))
    return proc


def build(pack_dir, out_pac, jar):
    """Compila os textos de UMA pasta de pack e grava out_pac."""
    run(jar, 'build', pack_dir, out_pac)


def is_textual_bin(path):
    """True se o .bin é texto-fonte BIN_CNV_ (mesmo critério do PacBuilder.isTextualBin)."""
    try:
        with open(path, 'rb') as src:
            head = src.read(64)
    except OSError:
        return False
    p = 3 if head.startswith(b'\xef\xbb\xbf') else 0
    while p < len(head) and head[p:p + 1] in (b' ', b'\t', b'\r', b'\n'):
        p += 1
    return head[p:p + 8] == b'BIN_CNV_'


def fill_from_base(dump_root, base_assets, jar):
    """Completa cada pack do Dump com os segmentos que faltam, vindos do .pac de mesmo nome
    em base_assets (mesma regra do Compiler.loadSpecial do jogo: so os ausentes sao criados)."""
    if not base_assets or not os.path.isdir(base_assets):
        return
    pacs = {f.lower(): f for f in os.listdir(base_assets) if f.lower().endswith('.pac')}
    for name in sorted(os.listdir(dump_root)):
        if not os.path.isdir(os.path.join(dump_root, name)):
            continue
        src = pacs.get(name.lower() + '.pac')
        if not src:
            continue
        with tempfile.TemporaryDirectory(prefix='tcb-fill-') as t:
            tmp_pac = os.path.join(t, name + '.pac')   # o nome do pac tem de bater com a pasta do pack
            shutil.copyfile(os.path.join(base_assets, src), tmp_pac)
            run(jar, 'fill', tmp_pac, dump_root)


def build_all(dump_dir, out_dir, jar, base_assets=''):
    """Compila cada subpasta de Dump (gamedata, char00, ...) para out_dir/<nome>.pac.

    base_assets: pasta com os .pac do jogo base. Um Dump de mod costuma ter so o que foi
    editado; o que falta (imagens, por exemplo) vem do .pac base, como no jogo."""
    # PacBuilder compila texto quando o arquivo termina em .bin.txt. Alguns
    # mods distribuem o mesmo BIN_CNV_ textual como *.bin. Regra (igual ao Java):
    #  - .bin textual sem .bin.txt ao lado: vira .bin.txt (é a fonte);
    #  - .bin textual com .bin.txt: o .bin.txt é a fonte e o .bin textual é descartado.
    # Tudo acontece numa cópia; a árvore de origem não muda.
    with tempfile.TemporaryDirectory(prefix='tcb-pac-normalize-') as work:
        normalized = os.path.join(work, 'Dump')
        shutil.copytree(dump_dir, normalized)
        for root, dirs, files in os.walk(normalized):
            for name in files:
                if not name.lower().endswith('.bin'):
                    continue
                path = os.path.join(root, name)
                if not is_textual_bin(path):
                    continue
                target = path + '.txt'
                if os.path.exists(target) or any(
                        n.lower() == (name + '.txt').lower() for n in files):
                    os.remove(path)
                else:
                    os.replace(path, target)
        fill_from_base(normalized, base_assets, jar)
        run(jar, 'buildall', normalized, out_dir)


def dump_pac(pac, out_dir, jar):
    """Extrai um .pac para out_dir/<nome>/ no formato do Dump do jogo."""
    run(jar, 'dump', pac, out_dir)


def check_pac(pac, jar):
    """dump + build + comparação byte a byte; True se o round-trip é idêntico."""
    proc = run(jar, 'check', pac, check=False, quiet=True)
    sys.stdout.write(proc.stdout)
    sys.stderr.write(proc.stderr)
    return proc.returncode == 0


# --------------------------------------------------------------------- Dump

def dump_dir_of(assets):
    """Pasta Dump dentro de assets/ (o jogo grava em <assets>/Dump, às vezes em minúsculo)."""
    for name in ('Dump', 'dump'):
        d = os.path.join(assets, name)
        if os.path.isdir(d):
            return d
    return ''


def has_text_sources(folder):
    for root, dirs, files in os.walk(folder):
        for f in files:
            low = f.lower()
            if low.endswith(TEXT_SOURCES):
                return True
            # O Dump pode manter o nome binário apesar de conter texto-fonte.
            if low.endswith('.bin'):
                try:
                    if is_textual_bin(os.path.join(root, f)):
                        return True
                except OSError:
                    pass
    return False


# ------------------------------------------------------- fallback só-python

def pack_folder(folder, is_spr=False):
    """Empacota uma pasta já binária (sem textos) no formato PAC. Usado só quando
    o PacTool.jar não está disponível e a pasta não tem fonte textual."""
    import struct
    entries = []
    for p in sorted(os.listdir(folder)):
        full = os.path.join(folder, p)
        low = p.lower()
        if low in ('readme.txt', 'help') or low == '.dumpfmt':
            continue
        if os.path.isdir(full):
            if low.endswith('.spr') and not is_spr:
                entries.append((b'spr\0', pack_folder(full, True)))
            continue
        if not os.path.isfile(full):
            continue
        ext = os.path.splitext(low)[1]
        if low.endswith(TEXT_SOURCES):
            raise PacToolError('fonte textual do PacBuilder: ' + full)
        typ = (SPR_TYPES if is_spr else BIN_TYPES).get(ext)
        if typ == b'bin\0' and is_textual_bin(full):
            raise PacToolError('BIN textual sem compilação (rode o PacTool antes): ' + full)
        if typ:
            with open(full, 'rb') as f:
                entries.append((typ, f.read()))
    if len(entries) > 65535:
        raise PacToolError('PAC com mais de 65535 segmentos: ' + folder)
    offset = 0
    headers, payload = [], []
    for typ, data in entries:
        headers.append(struct.pack('<II8s', offset, len(data), typ.ljust(8, b'\0')))
        payload.append(data)
        offset += len(data)
    return struct.pack('<H', len(entries)) + b''.join(headers) + b''.join(payload)


def pack_dump_fallback(dump, out_dir):
    """Empacota cada pasta do Dump sem compilar textos (pasta que já está binária)."""
    os.makedirs(out_dir, exist_ok=True)
    made = 0
    for name in sorted(os.listdir(dump)):
        pack = os.path.join(dump, name)
        if not os.path.isdir(pack) or name.lower().endswith('.spr') or name == '#HELP':
            continue
        data = pack_folder(pack)
        with open(os.path.join(out_dir, name + '.pac'), 'wb') as f:
            f.write(data)
        made += 1
    return made


# ------------------------------------------------------------ vista (overlay)

def _link_or_copy(src, dst):
    try:
        os.link(src, dst)
    except OSError:
        shutil.copy2(src, dst)


def make_overlay(assets, extra_pacs, work):
    """Vista temporária de assets/ com links para os arquivos e os .pac gerados.

    Não copia os dados (os .ogg e .pac somam centenas de MB): usa hardlink e,
    quando não dá (outro volume/sistema de arquivos), copia só aquele arquivo.
    """
    view = os.path.join(work, 'assets')
    os.makedirs(view, exist_ok=True)
    for name in os.listdir(assets):
        src = os.path.join(assets, name)
        dst = os.path.join(view, name)
        if os.path.isdir(src):
            if name.lower() == 'dump':
                continue  # o Dump vira .pac; não vai para o JAR
            shutil.copytree(src, dst, copy_function=_link_or_copy, dirs_exist_ok=True)
        elif os.path.isfile(src):
            _link_or_copy(src, dst)
    for name, path in extra_pacs.items():
        if os.path.exists(os.path.join(view, name)):
            # Mesma regra do jogo: com a pasta Dump, o pac compilado dela é o
            # que vale; o .pac de mesmo nome que veio em assets/ é ignorado.
            print('[dump] %s do Dump substitui o .pac de assets/' % name)
        shutil.copy2(path, os.path.join(view, name))
    return view


def prepare_assets(assets, jar='', verbose=True):
    """Devolve (pasta_para_ler, cleanup).

    Com Dump em assets/: compila cada pack em .pac e devolve uma vista temporária
    com esses .pac no lugar. Sem Dump: devolve a própria pasta e cleanup vazio.
    """
    assets = os.path.abspath(assets)
    if not os.path.isdir(assets):
        raise PacToolError('pasta de assets nao encontrada: ' + assets)
    dump = dump_dir_of(assets)
    if not dump:
        return assets, lambda: None

    tool = find_jar(jar)
    work = tempfile.mkdtemp(prefix='tcb-dump-')
    pacs = os.path.join(work, 'pacs')
    os.makedirs(pacs, exist_ok=True)
    if verbose:
        print('[dump] compilando', dump, '->', pacs)
    if tool:
        build_all(dump, pacs, tool)
    else:
        if has_text_sources(dump):
            shutil.rmtree(work, ignore_errors=True)
            raise PacToolError(
                'o Dump tem fonte textual (.bin.txt/.cnv.txt/.dac.txt) e o PacTool.jar nao foi '
                'encontrado. Compile com "python projeto/Tools/pac_tool/build.py" ou passe '
                '--pac-tool caminho/PacTool.jar')
        pack_dump_fallback(dump, pacs)
    extra = {os.path.basename(p): p for p in sorted(_pac_files(pacs))}
    if verbose:
        print('[dump] %d PAC(s): %s' % (len(extra), ', '.join(sorted(extra))))
    view = make_overlay(assets, extra, work)
    return view, lambda: shutil.rmtree(work, ignore_errors=True)


def _pac_files(folder):
    return [os.path.join(folder, f) for f in sorted(os.listdir(folder))
            if f.lower().endswith('.pac')]
