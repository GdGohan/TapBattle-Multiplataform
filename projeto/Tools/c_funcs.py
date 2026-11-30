"""Divide um .c gerado pelo j2c em funcoes de nivel superior.

Usado por j2c.py (aplicacao de overrides) e por Tools/port_drift.py (comparacao PORT_C x regeneracao).
O codigo gerado tem sempre a forma:

    <tipo> <Nome>(<params>) {
    ...
    }

com a chave de fechamento na coluna 0. Isso permite um corte simples e deterministico,
sem precisar de um parser de C.
"""
import re

# Assinatura de definicao: comeca na coluna 0, termina com ") {" (nao e prototipo nem macro).
_SIG = re.compile(r'^(?![#/ \t{}])[^;=]*?\b([A-Za-z_]\w*)\s*\([^;]*\)\s*\{\s*$')


def split_functions(text):
    """Devolve (pedacos, indice) onde pedacos e uma lista de ('raw'|'fn', nome, texto)
    e indice mapeia nome -> posicao em pedacos. Comentarios imediatamente acima de
    uma funcao (/* completo: ... */) ficam no pedaco 'raw' anterior."""
    lines = text.splitlines(keepends=True)
    pieces, index = [], {}
    raw = []
    i = 0
    while i < len(lines):
        m = _SIG.match(lines[i])
        if not m:
            raw.append(lines[i])
            i += 1
            continue
        name = m.group(1)
        j = i + 1
        while j < len(lines) and not lines[j].startswith('}'):
            j += 1
        body = ''.join(lines[i:j + 1])
        if raw:
            pieces.append(('raw', None, ''.join(raw)))
            raw = []
        index.setdefault(name, len(pieces))
        pieces.append(('fn', name, body))
        i = j + 1
    if raw:
        pieces.append(('raw', None, ''.join(raw)))
    return pieces, index


def join_pieces(pieces):
    return ''.join(p[2] for p in pieces)


def todo_count(text):
    return text.count('J2C_TODO(')
