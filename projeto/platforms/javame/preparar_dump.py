#!/usr/bin/env python3
"""
Prepara assets de mods para os montadores JavaME.

Aceita:
  Mods/<id>/assets/Dump/<nome-do-pac>/<arquivos extraidos>
e também PACs já reconstruídos em assets/.

O formato PAC é o mesmo usado por RealPacBuilder:
  uint16 LE count; N * (uint32 LE offset, uint32 LE size,
  4 bytes type, uint32 LE reservado); payloads concatenados.

IMPORTANTE: arquivos *.bin.txt, *.cnv.txt e *.dac.txt são fontes textuais
do Builder do projeto, não são segmentos binários. Este script não os
renomeia nem os empacota incorretamente: interrompe com erro explícito
até que o compilador nativo PacBuilder seja executado.
"""
import argparse
import os
import shutil
import struct
import sys
from pathlib import Path

EXT_TYPES = {
    ".png": b"png\0", ".act": b"act\0", ".bin": b"bin\0",
    ".cnv": b"cnv\0", ".dac": b"dac\0", ".wav": b"wav\0",
    ".mp4": b"vid\0", ".webp": b"web\0",
}
SPR_TYPES = {".bin": b"bin\0", ".png": b"png\0", ".webp": b"web\0"}


def pack_folder(folder, is_spr=False):
    entries = []
    for p in sorted(folder.iterdir(), key=lambda x: x.name.lower()):
        if p.name == ".dumpfmt" or p.name.lower() in ("readme.txt", "help"):
            continue
        if p.is_dir():
            if p.name.lower().endswith(".spr") and not is_spr:
                entries.append((b"spr\0", pack_folder(p, True)))
            else:
                continue
        elif p.is_file():
            ext = p.suffix.lower()
            if ext == ".txt" and p.name.lower().endswith(
                    (".bin.txt", ".cnv.txt", ".dac.txt")):
                raise RuntimeError(
                    "fonte textual do PacBuilder ainda nao compilada: " + str(p))
            typ = (SPR_TYPES if is_spr else EXT_TYPES).get(ext)
            if typ:
                entries.append((typ, p.read_bytes()))
    if len(entries) > 65535:
        raise RuntimeError("PAC com mais de 65535 segmentos: " + str(folder))
    header_size = 2 + 16 * len(entries)
    offset = 0
    headers, payload = [], []
    for typ, data in entries:
        headers.append(struct.pack("<II8s", offset, len(data), typ.ljust(8, b"\0")))
        payload.append(data)
        offset += len(data)
    return struct.pack("<H", len(entries)) + b"".join(headers) + b"".join(payload)


def is_pack_dir(path):
    if not path.is_dir() or path.name.lower().endswith(".spr"):
        return False
    for child in path.iterdir():
        if child.is_file() and (
            child.suffix.lower() in EXT_TYPES or
            child.name.lower().endswith((".bin.txt", ".cnv.txt", ".dac.txt"))
        ):
            return True
        if child.is_dir() and child.name.lower().endswith(".spr"):
            return True
    return False


def find_pack_dirs(dump):
    found = []
    for root, dirs, files in os.walk(str(dump)):
        dirs[:] = [d for d in dirs if not d.lower().endswith(".spr")]
        p = Path(root)
        if p != dump and is_pack_dir(p):
            found.append(p)
    return found


def prepare_one(mod_dir, out_dir):
    assets = mod_dir / "assets"
    if not assets.is_dir():
        # Algumas distribuições já colocam o conteúdo diretamente em Mods/<id>.
        assets = mod_dir
    out_dir.mkdir(parents=True, exist_ok=True)

    # Copia os arquivos normais do mod, preservando subpastas e PACs já prontos.
    for item in assets.iterdir():
        if item.name.lower() == "dump":
            continue
        target = out_dir / item.name
        if item.is_dir():
            shutil.copytree(str(item), str(target), dirs_exist_ok=True)
        elif item.is_file():
            shutil.copy2(str(item), str(target))

    dump = assets / "Dump"
    if not dump.is_dir():
        # Compatibilidade com dump minúsculo.
        dump = assets / "dump"
    if not dump.is_dir():
        return 0

    packs = find_pack_dirs(dump)
    if not packs:
        raise RuntimeError("Dump existe, mas nao encontrei pastas de PAC com arquivos: " + str(dump))

    written = 0
    names = set()
    for folder in packs:
        pac_name = folder.name
        if pac_name.lower().endswith(".pac"):
            pac_name = pac_name[:-4]
        filename = pac_name + ".pac"
        if filename.lower() in names:
            raise RuntimeError("Dois PACs com o mesmo nome no Dump: " + filename)
        names.add(filename.lower())
        dest = out_dir / filename
        # Evita sobrescrever silenciosamente um PAC fornecido separadamente.
        if dest.exists():
            raise RuntimeError("PAC duplicado entre assets/ e Dump/: " + str(dest))
        data = pack_folder(folder)
        if len(data) < 2:
            raise RuntimeError("PAC vazio gerado a partir de " + str(folder))
        dest.write_bytes(data)
        written += 1
    return written


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--assets-root", required=True)
    ap.add_argument("--output-root", required=True)
    ap.add_argument("--report", default="")
    a = ap.parse_args()
    root, output = Path(a.assets_root), Path(a.output_root)
    if not root.is_dir():
        ap.error("pasta Mods nao encontrada: " + str(root))
    shutil.rmtree(str(output), ignore_errors=True)
    output.mkdir(parents=True)
    report = []
    count = 0
    for mod in sorted(root.iterdir(), key=lambda p: p.name.lower()):
        if not mod.is_dir():
            continue
        # A pasta base não é um mod instalável e já está no pacote de assets.
        if mod.name.lower() == "base":
            continue
        target = output / mod.name
        made = prepare_one(mod, target)
        if not any(target.iterdir()):
            shutil.rmtree(str(target))
            continue
        report.append("{}: {} PAC(s) reconstruido(s)".format(mod.name, made))
        count += 1
    if not count:
        report.append("Nenhum mod encontrado em " + str(root))
    content = "\n".join(report) + "\n"
    print(content, end="")
    if a.report:
        Path(a.report).write_text(content, encoding="utf-8")


if __name__ == "__main__":
    try:
        main()
    except Exception as exc:
        print("ERRO ao preparar Dump JavaME: " + str(exc), file=sys.stderr)
        sys.exit(2)
