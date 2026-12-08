"""Divide um .c gerado pelo j2c em funcoes de nivel superior.

Usado por j2c.py (aplicacao de overrides) e por Tools/port_drift.py (comparacao PORT_C x regeneracao).
O codigo gerado tem sempre a forma:

    <tipo> <Nome>(<params>) {
    ...
    }

com a chave de fechamento na coluna 0. Isso permite um corte simples e deterministico,
sem precisar de um parser de C.

Duas formas que o corte precisa reconhecer alem daquela:

    static bool wifi_back(const KeyEvent *e, void *u) {      /* comentario na assinatura */
        ...
    }
    int32_t Stereo_anchorMode(void) { return tcb_anchor_mode(); }     /* a funcao inteira numa linha */

Sem elas a funcao nao entra no indice: o override de mesmo nome nao a encontra no lugar e o
texto acaba empilhado no topo do arquivo a cada aplicacao (foi o que duplicou Stereo.c e NetFile.c).
"""
import re

# Assinatura de definicao: comeca na coluna 0, termina com ") {" (nao e prototipo nem macro).
_SIG = re.compile(r'^(?![#/ \t{}])[^;=]*?\b([A-Za-z_]\w*)\s*\([^;]*\)\s*\{\s*(?:/\*.*?\*/)?\s*$')
# A funcao inteira numa linha: ") { ... }" com chaves no mesmo nivel.
_ONE = re.compile(r'^(?![#/ \t{}])[^;=]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{[^{}]*\}\s*(?:/\*.*?\*/)?\s*$')


def split_functions(text):
    """Devolve (pedacos, indice) onde pedacos e uma lista de ('raw'|'fn', nome, texto)
    e indice mapeia nome -> posicao em pedacos. Comentarios imediatamente acima de
    uma funcao (/* completo: ... */) ficam no pedaco 'raw' anterior."""
    lines = text.splitlines(keepends=True)
    pieces, index = [], {}
    raw = []

    def add_fn(name, body):
        if raw:
            pieces.append(('raw', None, ''.join(raw)))
            raw.clear()
        index.setdefault(name, len(pieces))
        pieces.append(('fn', name, body))

    i = 0
    while i < len(lines):
        line = lines[i]
        m = _SIG.match(line)
        if m:
            name = m.group(1)
            j = i + 1
            while j < len(lines) and not lines[j].startswith('}'):
                j += 1
            add_fn(name, ''.join(lines[i:j + 1]))
            i = j + 1
            continue
        m = _ONE.match(line)
        if m:
            add_fn(m.group(1), line)
            i += 1
            continue
        raw.append(line)
        i += 1
    if raw:
        pieces.append(('raw', None, ''.join(raw)))
    return pieces, index


def join_pieces(pieces):
    return ''.join(p[2] for p in pieces)


def todo_count(text):
    return text.count('J2C_TODO(')
