#!/usr/bin/env python3
"""Compare Java declarations with generated C artifacts class by class.

Run from the project root with the translator's Python environment:
  J2C_VENV=/path/to/venv python Tools/compare_java_c.py
"""
from __future__ import annotations

import argparse
from collections import Counter
import os
from pathlib import Path
import re
import sys

TOOLS_DIR = Path(__file__).resolve().parent
PROJECT_DIR = TOOLS_DIR.parent
sys.path.insert(0, str(TOOLS_DIR))
import j2c  # noqa: E402

STATUS_RE = re.compile(r"/\*\s*(completo|revisar|parcial):\s*(\d+)\s+TODO\s*\*/")


def count_function(source: str, symbol: str) -> int:
    """Count generated definitions by symbol, allowing documented type rewrites."""
    marker = f"{symbol}("
    count = 0
    for line in source.splitlines():
        line = line.strip()
        if marker not in line:
            continue
        tail = line.split(marker, 1)[1]
        if ") {" not in tail:
            continue
        prefix = line.split(marker, 1)[0].strip()
        # Generated functions have a simple C return type before the symbol.
        # Calls in control expressions contain parentheses in this prefix and
        # are excluded. This also handles pointer-spacing and normalization
        # changes without mistaking them for missing Java methods.
        if prefix and all(ch.isalnum() or ch in "_$ \t*" for ch in prefix):
            count += 1
    return count


def field_is_generated(key: str, name: str, field, header: str, source: str) -> bool:
    java_type, c_type, is_static, _initializer = field
    del java_type
    # normalize_generated disambiguates the legacy Elem.img Entry type because
    # the Java sources contain two different classes named Entry.
    if key == "Elem" and name == "img" and c_type == "Entry *":
        c_type = "Entry_2 *"
    if is_static:
        symbol = f"{key}_{name}"
        pattern = re.compile(
            rf"(?m)^\s*{re.escape(c_type)}\s+{re.escape(symbol)}\s*;"
        )
        return bool(pattern.search(source))

    struct = re.search(
        rf"typedef\s+struct\s+{re.escape(key)}\s*\{{(.*?)\}}\s*{re.escape(key)}\s*;",
        header,
        re.S,
    )
    if not struct:
        return False
    c_name = j2c.c_ident(name)
    pattern = re.compile(
        rf"(?m)^\s*{re.escape(c_type)}\s+{re.escape(c_name)}\s*;"
    )
    return bool(pattern.search(struct.group(1)))


def audit(java_dir: Path, port_dir: Path) -> tuple[str, dict]:
    java_dir = java_dir.resolve()
    port_dir = port_dir.resolve()

    # Use the translator's own parser/indexer so nested classes, enums, and
    # duplicate simple names follow exactly the same naming rules as generation.
    j2c.index_java(str(java_dir))
    class_rows = []
    missing_c = []
    missing_headers = []
    source_files_used = set()
    totals = Counter()
    expected_c_files = set()

    for key, info in sorted(j2c.CLS.items()):
        source_path = Path(info.file).resolve()
        source_files_used.add(source_path)
        try:
            java_rel = source_path.relative_to(java_dir).as_posix()
        except ValueError:
            java_rel = str(source_path)

        c_path = port_dir / f"{key}.c"
        h_path = port_dir / j2c.class_header_name(key)
        expected_c_files.add(c_path.name)
        has_c = c_path.is_file()
        has_h = h_path.is_file()
        if not has_c:
            missing_c.append(key)
        if not has_h:
            missing_headers.append(key)

        c_text = c_path.read_text(encoding="utf-8", errors="replace") if has_c else ""
        h_text = h_path.read_text(encoding="utf-8", errors="replace") if has_h else ""

        method_total = 0
        method_definitions = 0
        for method_name, candidates in info.methods.items():
            for sig in candidates:
                method_total += 1
                symbol = j2c.sym_of(info, method_name, candidates, sig)
                method_definitions += min(count_function(c_text, symbol), 1)

        status_counts = Counter()
        for status, _todo_count in STATUS_RE.findall(c_text):
            status_counts[status] += 1

        fields_total = len(info.fields)
        fields_present = sum(
            field_is_generated(key, name, field, h_text, c_text)
            for name, field in info.fields.items()
        )

        declared_ctors = len(info.ctors) or 1  # Java's implicit no-arg constructor
        ctor_symbols = (
            [f"{key}_new"] if declared_ctors == 1
            else [f"{key}_new__{i}" for i in range(declared_ctors)]
        )
        ctor_definitions = sum(
            count_function(c_text, symbol) > 0 for symbol in ctor_symbols
        )
        todo_markers = c_text.count("J2C_TODO(")

        totals["classes"] += 1
        totals["methods_java"] += method_total
        totals["methods_c"] += method_definitions
        totals["methods_missing"] += max(method_total - method_definitions, 0)
        totals["fields_java"] += fields_total
        totals["fields_c"] += fields_present
        totals["constructors_java"] += declared_ctors
        totals["constructors_c"] += ctor_definitions
        totals["todo_markers"] += todo_markers
        for status in ("completo", "revisar", "parcial"):
            totals[f"status_{status}"] += status_counts[status]

        method_status = (
            f"{status_counts['completo']}/{status_counts['revisar']}/"
            f"{status_counts['parcial']}"
        )
        flags = []
        if not has_c:
            flags.append("C ausente")
        if not has_h:
            flags.append("header ausente")
        if method_total != method_definitions:
            flags.append(f"{method_total - method_definitions} método(s) sem definição")
        if fields_total != fields_present:
            flags.append(f"{fields_total - fields_present} campo(s) sem declaração")
        if declared_ctors != ctor_definitions:
            flags.append(f"{declared_ctors - ctor_definitions} construtor(es) sem definição")

        class_rows.append({
            "key": key,
            "java_rel": java_rel,
            "c_name": c_path.name,
            "has_c": has_c,
            "has_h": has_h,
            "methods_java": method_total,
            "methods_c": method_definitions,
            "method_status": method_status,
            "fields_java": fields_total,
            "fields_c": fields_present,
            "ctors_java": declared_ctors,
            "ctors_c": ctor_definitions,
            "todo_markers": todo_markers,
            "flags": "; ".join(flags) if flags else "—",
        })

    all_java_files = {p.resolve() for p in java_dir.rglob("*.java")}
    unused_java_files = sorted(
        p.relative_to(java_dir).as_posix() for p in all_java_files - source_files_used
    )
    actual_class_c_files = {p.name for p in port_dir.glob("*.c")}
    helper_c_files = sorted(actual_class_c_files - expected_c_files)

    lines = [
        "# Auditoria comparativa Java → C por classe",
        "",
        f"Fontes Java: **{len(all_java_files)}**; classes/tipos indexados: **{totals['classes']}**; arquivos C de classe esperados: **{len(expected_c_files)}**.",
        "",
        "A contagem de métodos Java vem do AST usado pelo tradutor. A coluna `métodos C` conta definições encontradas no `.c` correspondente pelo símbolo C que o próprio tradutor calcula. `completo/revisar/parcial` vem dos comentários de status emitidos por método durante a tradução (na ordem completo/revisar/parcial); `TODO C` conta marcadores `J2C_TODO(` realmente presentes no arquivo após a normalização. Esses indicadores medem cobertura estrutural, não equivalência funcional.",
        "",
        f"Resumo: **{totals['methods_c']}/{totals['methods_java']}** métodos com definição C; **{totals['methods_missing']}** métodos sem definição; **{totals['fields_c']}/{totals['fields_java']}** campos verificados no C; **{totals['constructors_c']}/{totals['constructors_java']}** construtores; **{totals['todo_markers']}** marcadores `J2C_TODO(`.",
        f"Status de métodos: **{totals['status_completo']} completos**, **{totals['status_revisar']} para revisar**, **{totals['status_parcial']} parciais**.",
        f"Arquivos C de classe ausentes: **{len(missing_c)}**; headers de classe ausentes: **{len(missing_headers)}**.",
        "",
        "| Classe C | Fonte Java | C/H | Métodos Java/C | Completo/Revisar/Parcial | Campos Java/C | Construtores Java/C | TODO C | Pendências estruturais |",
        "|---|---|:---:|---:|---:|---:|---:|---:|---|",
    ]
    for row in class_rows:
        presence = ("C" if row["has_c"] else "—") + "/" + ("H" if row["has_h"] else "—")
        lines.append(
            f"| `{row['key']}` | `{row['java_rel']}` | {presence} | "
            f"{row['methods_java']}/{row['methods_c']} | {row['method_status']} | "
            f"{row['fields_java']}/{row['fields_c']} | "
            f"{row['ctors_java']}/{row['ctors_c']} | {row['todo_markers']} | {row['flags']} |"
        )

    lines.extend(["", "## Arquivos sem correspondência", ""])
    lines.append("- Classes sem arquivo C: " + (", ".join(f"`{x}`" for x in missing_c) if missing_c else "nenhuma"))
    lines.append("- Classes sem header: " + (", ".join(f"`{x}`" for x in missing_headers) if missing_headers else "nenhuma"))
    lines.append("- Arquivos `.c` auxiliares sem classe Java correspondente: " + (", ".join(f"`{x}`" for x in helper_c_files) if helper_c_files else "nenhum"))
    lines.append("- Fontes Java sem tipo indexado: " + (", ".join(f"`{x}`" for x in unused_java_files) if unused_java_files else "nenhuma"))
    lines.append("")
    lines.append("## Limite da auditoria")
    lines.append("")
    lines.append("A presença de função/campo e os rótulos do tradutor não garantem que a lógica C reproduza o comportamento Java. TODOs são substitutos explícitos ou marcadores de funcionalidade incompleta; por isso, uma build bem-sucedida confirma compilabilidade, não completude do port nem jogabilidade. A auditoria não executa PPSSPP.")
    lines.append("")

    summary = {
        **dict(totals),
        "java_files": len(all_java_files),
        "missing_c_classes": missing_c,
        "missing_headers": missing_headers,
        "helper_c_files": helper_c_files,
        "unused_java_files": unused_java_files,
    }
    return "\n".join(lines), summary


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--java-dir", type=Path, default=Path(os.environ.get("JAVA_DIR", PROJECT_DIR.parent / "java")))
    parser.add_argument("--port-dir", type=Path, default=Path(os.environ.get("OUT", PROJECT_DIR / "PORT_C")))
    parser.add_argument("--out", type=Path, default=None)
    args = parser.parse_args()

    report, summary = audit(args.java_dir, args.port_dir)
    output = args.out or (args.port_dir / "java_c_class_audit.md")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(report, encoding="utf-8")
    print(f"Relatório: {output}")
    print(
        f"Classes: {summary['classes']}; métodos com definição C: "
        f"{summary['methods_c']}/{summary['methods_java']}; "
        f"TODO C: {summary['todo_markers']}; classes sem C: "
        f"{len(summary['missing_c_classes'])}; headers ausentes: "
        f"{len(summary['missing_headers'])}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
