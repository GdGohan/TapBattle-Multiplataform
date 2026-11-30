#!/usr/bin/env python3
"""j2c.py v2 — tradutor Java -> C (subconjunto) para o port do TCBManajer.

Uso:  python3 j2c.py <Arquivo.java> <saida_dir> [--class NomeClasse] [--known-dir DIR]

Gera, por classe: <Cls>.h (struct com campos de instancia + prototipos) e <Cls>.c (corpos).
Tudo que o tradutor nao sabe fazer vira  J2C_TODO("motivo")  em C (nao compila de proposito),
e e contado em j2c_report.txt. Metodos sem nenhum TODO sao 'completos'.

v2 (v019): cada expressao tem tipo estimado (expr_ct). Chamadas e campos encadeados
(a.b().c, a.x[i].y(), this.m().f) sao resolvidos com um INDICE de todas as classes do
--known-dir (campos, metodos, estaticos e tipos de retorno). Quando o tipo nao e conhecido,
o trecho continua marcado como TODO com o motivo exato.

Limites (de proposito): sem try/catch real, sem lambdas/classes anonimas, sem strings
(concatenacao fica TODO), sem acesso a APIs Android. Objetos externos ao projeto viram TODO.
"""
import sys, os, re, javalang
from javalang.tree import *
from collections import Counter

PRIM = {'int': 'int32_t', 'long': 'int64_t', 'short': 'int16_t', 'byte': 'int8_t', 'char': 'uint16_t',
        'boolean': 'bool', 'double': 'double', 'float': 'float', 'void': 'void'}
TODOS = Counter()
TODO_MARK = 'J2C_TODO'
REVIEW = [0]
INDEX = {}      # classe -> {'fields', 'static_fields', 'methods', 'static_methods'} (todo o --known-dir)
KNOWN = set()
LIT = {'true': 'true', 'false': 'false', 'null': 'NULL'}
MATH = {'abs': 'fabs', 'min': 'fmin', 'max': 'fmax', 'sqrt': 'sqrt', 'floor': 'floor', 'ceil': 'ceil',
        'sin': 'sin', 'cos': 'cos', 'pow': 'pow', 'round': 'lround'}


class Ctx:
    def __init__(self, cls, own_static, own_inst, own_methods, own_types, classes_known):
        self.review = 0
        self.cls = cls; self.own_static = own_static; self.own_inst = own_inst
        self.own_methods = own_methods; self.own_types = own_types; self.known = classes_known
        self.scopes = [dict()]; self.todo = []
        self.is_static_ctx = False
        self.statics = {}
        self.labels = []          # pilha (rotulo Java, uid C) dos statements rotulados
        self.uid = 0
        self.pending_uid = None   # uid do loop rotulado que esta sendo emitido

    def new_uid(self):
        self.uid += 1; return self.uid

    def find_label(self, name):
        for lb, uid in reversed(self.labels):
            if lb == name: return uid
        return None

    def push(self): self.scopes.append({})
    def pop(self): self.scopes.pop()
    def declare(self, name, tname_): self.scopes[-1][name] = tname_
    def static_field(self, name, tname_): self.statics[name] = tname_
    def is_local(self, name): return any(name in s for s in self.scopes)
    def lookup(self, name):
        for s in reversed(self.scopes):
            if name in s: return s[name]
        return self.statics.get(name)


def todo(ctx, why, text=''):
    ctx.todo.append(why); TODOS[why] += 1
    return f'{TODO_MARK}("{why}"{(", " + repr_c(text)) if text else ""})'


def repr_c(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"').replace('\n', ' ')[:60] + '"'


def ctype(t):
    """Tipo Java -> tipo C (string). Arrays viram ponteiro."""
    if t is None: return 'void'
    if isinstance(t, BasicType):
        base = PRIM.get(t.name, 'void')
        dims = len(t.dimensions) if getattr(t, 'dimensions', None) else 0
        return base + (' *' * dims if dims else '')
    if isinstance(t, ReferenceType):
        name = simple_name(t)
        dims = len(t.dimensions) if getattr(t, 'dimensions', None) else 0
        if name == 'String': base = 'const char *'
        elif name in PRIM: base = PRIM[name]
        else: base = f'{name} *'
        return base + (' *' * dims if dims else '')
    return 'void *'


def simple_name(t):
    """java.util.HashMap -> HashMap (javalang guarda o caminho em sub_type)."""
    while isinstance(t, ReferenceType) and getattr(t, 'sub_type', None) is not None:
        t = t.sub_type
    return t.name


def tname(t):
    """Nome Java simples do tipo, com '[]' por dimensao (usado para inferir donos de chamadas)."""
    if t is None: return None
    if isinstance(t, ReferenceType):
        return simple_name(t) + ('[]' * len(getattr(t, 'dimensions', None) or []))
    if isinstance(t, BasicType):
        return t.name + ('[]' * len(getattr(t, 'dimensions', None) or []))
    return None


def index_file(path):
    """Acrescenta ao INDEX campos e assinaturas de metodos (sobrecargas incluidas) das classes do arquivo."""
    try:
        tree = javalang.parse.parse(open(path, encoding='utf-8', errors='replace').read())
    except Exception:
        return
    for _, c in tree.filter(ClassDeclaration):
        if path in INDEX.get(c.name, {}).get('srcs', ()):
            continue                       # mesmo arquivo ja indexado (main + --known-dir)
        ent = INDEX.setdefault(c.name, {'fields': {}, 'static_fields': set(), 'sigs': {}, 'srcs': set()})
        ent['srcs'].add(path)
        for f in c.fields:
            for d in f.declarators:
                ent['fields'][d.name] = tname(f.type)
                if 'static' in (f.modifiers or []): ent['static_fields'].add(d.name)
        for m in c.methods:
            ent['sigs'].setdefault(m.name, []).append({
                'p': [tname(q.type) for q in m.parameters],
                'rt': tname(m.return_type) or 'void',
                'static': 'static' in (m.modifiers or [])})


def expr_full(e, ctx):
    """(codigo C com prefixos/sufixos, tipo)."""
    if e is None: return '', None
    code, t = expr_ct(e, ctx)
    pre = getattr(e, 'prefix_operators', None) or []
    post = getattr(e, 'postfix_operators', None) or []
    if pre or post: code = f'({"".join(pre)}{code}{"".join(post)})'
    return code, t


def expr(e, ctx):
    return expr_full(e, ctx)[0]


def args_full(args, ctx):
    pairs = [expr_full(a, ctx) for a in (args or [])]
    return [c for c, _ in pairs], [t for _, t in pairs]


def method_base(cls, name):
    """Prefixo C de metodo; se a classe tem campo static com o mesmo nome, evita o clash."""
    if name in INDEX.get(cls, {}).get('static_fields', ()):
        return f'{cls}_m_{name}'
    return f'{cls}_{name}'


def sym_of(cls, name, cands, sig):
    """Nome C de um metodo: Cls_nome, ou Cls_nome__k quando ha sobrecarga."""
    base = method_base(cls, name)
    if len(cands) == 1: return base
    k = next(i for i, c in enumerate(cands) if c is sig)
    return f'{base}__{k}'


def pick_sig(cands, argtypes):
    """Escolhe o overload pela aridade e, em empate, pelo numero de tipos de argumento iguais."""
    ar = [c for c in cands if len(c['p']) == len(argtypes)]
    if not ar: return None
    if len(ar) == 1: return ar[0]
    def score(c): return sum(1 for pt, at in zip(c['p'], argtypes) if at is not None and pt == at)
    return max(ar, key=score)


def expr_ct(e, ctx):
    if isinstance(e, Literal):
        v = e.value
        if v in LIT: return LIT[v], None
        if v.startswith('"'): return v, 'String'
        if v.startswith("'"): return v, 'char'
        return re.sub(r'[lLfF]$', lambda m: m.group(0) if v.lower().startswith('0x') else '', v), None
    if isinstance(e, This):
        if ctx.is_static_ctx: return todo(ctx, 'this em estatico'), None
        return apply_chain('self', ctx.cls, e.selectors, ctx)
    if isinstance(e, MemberReference):
        code, t = member_ct(e, ctx)
        return apply_chain(code, t, e.selectors, ctx)
    if isinstance(e, MethodInvocation):
        code, t = call_ct(e, ctx)
        return apply_chain(code, t, e.selectors, ctx)
    if isinstance(e, Assignment):
        lc, _ = expr_ct(e.expressionl, ctx); rc, _ = expr_ct(e.value, ctx)
        return f'({lc} {e.type} {rc})', None
    if isinstance(e, BinaryOperation):
        lc, lt = expr_ct(e.operandl, ctx); rc, rt = expr_ct(e.operandr, ctx)
        if e.operator == '+' and (lt == 'String' or rt == 'String'):
            INTS = ('int', 'short', 'byte', 'long')
            if lt == 'String' and rt == 'String':
                return f'J2C_CONCAT({lc}, {rc})', 'String'
            if lt == 'String' and rt in INTS:
                return f'J2C_CONCAT_I({lc}, (int32_t)({rc}))', 'String'
            if lt is None or rt is None:
                return todo(ctx, 'concatenacao com tipo desconhecido', e.operator), 'String'
            return todo(ctx, 'concatenacao de String (tipo nao suportado)', f'{lt}+{rt}'), 'String'
        if e.operator == '>>>': return f'((uint32_t)({lc}) >> ({rc}))', None
        return f'({lc} {e.operator} {rc})', None
    if isinstance(e, TernaryExpression):
        return f'({expr(e.condition, ctx)} ? {expr(e.if_true, ctx)} : {expr(e.if_false, ctx)})', None
    if isinstance(e, Cast):
        return f'(({ctype(e.type)})({expr(e.expression, ctx)}))', tname(e.type)
    if isinstance(e, ArrayCreator):
        if e.initializer is not None:
            return todo(ctx, 'array initializer em expressao'), tname(e.type)
        dims = e.dimensions or []
        d = expr(dims[0], ctx) if dims and dims[0] is not None else '0'
        base = ctype(e.type).replace(' *', '')
        return f'(({base} *)calloc({d}, sizeof({base})))', (tname(e.type) or 'void') + '[]'
    if isinstance(e, ClassCreator):
        return todo(ctx, 'new de classe', e.type.name), e.type.name
    return todo(ctx, f'expr {type(e).__name__}'), None


def member_ct(e, ctx):
    """MemberReference: campo local, static, de instancia ou com qualificador (a.b.c)."""
    name = e.member; q = e.qualifier
    if not q:
        if ctx.is_local(name): return name, ctx.lookup(name)
        if name in ctx.statics or name in ctx.own_static:
            return f'{ctx.cls}_{name}', ctx.statics.get(name) or ctx.own_types.get(name)
        if name in ctx.own_inst:
            if ctx.is_static_ctx: return todo(ctx, 'campo de instancia em estatico', name), None
            return f'self->{name}', ctx.own_types.get(name)
        return todo(ctx, 'campo desconhecido', name), None
    parts = q.split('.')
    code, t = name_ct(parts[0], ctx)
    for p in parts[1:]:
        code, t = field_ct(code, t, p, ctx)
    return field_ct(code, t, name, ctx)


def name_ct(n, ctx):
    """Primeiro nome de uma cadeia: local, campo, classe do projeto ou 'this'."""
    if n == 'this':
        if ctx.is_static_ctx: return todo(ctx, 'this em estatico'), None
        return 'self', ctx.cls
    if ctx.is_local(n): return n, ctx.lookup(n)
    if n in ctx.statics or n in ctx.own_static:
        return f'{ctx.cls}_{n}', ctx.statics.get(n) or ctx.own_types.get(n)
    if n in ctx.own_inst:
        if ctx.is_static_ctx: return todo(ctx, 'campo de instancia em estatico', n), None
        return f'self->{n}', ctx.own_types.get(n)
    if n in ctx.known: return n, ('class', n)
    return todo(ctx, 'campo de objeto externo', n), None


def field_ct(code, t, name, ctx):
    """Acesso a campo name sobre o valor (code, t)."""
    if isinstance(t, tuple) and t[0] == 'class':          # Classe.campo (estatico)
        cls = t[1]; info = INDEX.get(cls)
        ft = info['fields'].get(name) if info else None
        return f'{cls}_{name}', ft
    if t is None or t == 'void':
        return todo(ctx, 'campo de objeto sem tipo', name), None
    if t in PRIM:
        return todo(ctx, 'campo de primitivo', name), None
    if t.endswith('[]'):
        if name == 'length':
            return todo(ctx, 'length de array (precisa struct de array)'), 'int'
        return todo(ctx, 'campo de array', name), None
    info = INDEX.get(t)
    if info is None:
        return todo(ctx, 'campo de objeto externo', f'{t}.{name}'), None
    if name in info['static_fields']:
        return f'{t}_{name}', info['fields'].get(name)
    if name not in info['fields']:
        return todo(ctx, 'campo inexistente no indice', f'{t}.{name}'), None
    return f'{code}->{name}', info['fields'][name]


def call_ct(e, ctx):
    codes, types = args_full(e.arguments, ctx)
    m = e.member; q = e.qualifier
    if not q:
        info = INDEX.get(ctx.cls, {})
        cands = info.get('sigs', {}).get(m)
        if not cands:
            return todo(ctx, 'metodo desconhecido', m), None
        sig = pick_sig(cands, types)
        if sig is None:
            return todo(ctx, 'sobrecarga sem aridade compativel', m), None
        sym = sym_of(ctx.cls, m, cands, sig)
        a = ', '.join(codes)
        if sig['static']: return f'{sym}({a})', sig['rt']
        if ctx.is_static_ctx: return todo(ctx, 'chamada de instancia em estatico', m), sig['rt']
        return f'{sym}({", ".join(["self"] + codes)})', sig['rt']
    parts = q.split('.')
    if parts == ['Math']:
        return f'{MATH.get(m, "J2C_MATH_" + m)}({", ".join(codes)})', 'double'
    code, t = name_ct(parts[0], ctx)
    for p_ in parts[1:]:
        code, t = field_ct(code, t, p_, ctx)
    return method_ct(code, t, m, codes, types, ctx)


def method_ct(code, t, m, codes, types, ctx):
    """Chamada de metodo m sobre o valor (code, t); codes/types = argumentos ja traduzidos."""
    if isinstance(t, tuple) and t[0] == 'class':          # Classe.metodo() (estatico)
        cls = t[1]; info = INDEX.get(cls)
        cands = info.get('sigs', {}).get(m) if info else None
        if not cands: return todo(ctx, 'metodo estatico desconhecido', f'{cls}.{m}'), None
        sig = pick_sig(cands, types)
        if sig is None: return todo(ctx, 'sobrecarga sem aridade compativel', f'{cls}.{m}'), None
        return f'{sym_of(cls, m, cands, sig)}({", ".join(codes)})', sig['rt']
    if t is None or t == 'void':
        return todo(ctx, 'metodo de objeto sem tipo', m), None
    if t in PRIM:
        return todo(ctx, 'metodo de primitivo', m), None
    if t.endswith('[]'):
        return todo(ctx, 'metodo de array', m), None
    info = INDEX.get(t)
    if info is None:
        return todo(ctx, 'metodo de objeto externo', f'{t}.{m}'), None
    cands = info.get('sigs', {}).get(m)
    if not cands:
        return todo(ctx, 'metodo inexistente no indice', f'{t}.{m}'), None
    sig = pick_sig(cands, types)
    if sig is None: return todo(ctx, 'sobrecarga sem aridade compativel', f'{t}.{m}'), None
    sym = sym_of(t, m, cands, sig)
    if sig['static']: return f'{sym}({", ".join(codes)})', sig['rt']
    return f'{sym}({", ".join([code] + codes)})', sig['rt']


def apply_chain(code, t, selectors, ctx):
    """Aplica os seletores (.campo, .metodo(), [i]) que seguem uma expressao."""
    for s in selectors or []:
        if isinstance(s, ArraySelector):
            code = f'{code}[{expr(s.index, ctx)}]'
            t = t[:-2] if (t and t.endswith('[]')) else None
        elif isinstance(s, MemberReference):
            code, t = field_ct(code, t, s.member, ctx)
        elif isinstance(s, MethodInvocation):
            codes, types = args_full(s.arguments, ctx)
            code, t = method_ct(code, t, s.member, codes, types, ctx)
        else:
            code = todo(ctx, f'seletor {type(s).__name__}'); t = None
    return code, t


# ---------- comandos ----------

LOOPS = (WhileStatement, DoStatement, ForStatement)

def stmt(s, ctx, ind):
    if s is None: return ''
    if isinstance(s, list): return ''.join(stmt(x, ctx, ind) for x in s)
    lbl = getattr(s, 'label', None)
    if not lbl:
        return stmt_plain(s, ctx, ind)
    # Java 'rotulo: comando' -> C: goto J2C_BRK_<uid> depois do comando;
    # se for laco, 'continue rotulo' vai para J2C_CONT_<uid> no fim do corpo.
    uid = ctx.new_uid()
    ctx.labels.append((lbl, uid))
    if isinstance(s, LOOPS): ctx.pending_uid = uid
    try:
        out = stmt_plain(s, ctx, ind)
    finally:
        ctx.pending_uid = None
        ctx.labels.pop()
    return out + '    ' * ind + f'J2C_BRK_{uid}:;\n'


def stmt_plain(s, ctx, ind):
    p = '    ' * ind
    if s is None: return ''
    if isinstance(s, list): return ''.join(stmt(x, ctx, ind) for x in s)
    if isinstance(s, BlockStatement):
        ctx.push(); out = ''.join(stmt(x, ctx, ind) for x in (s.statements or [])); ctx.pop(); return out
    if isinstance(s, LocalVariableDeclaration):
        out = ''
        for d in s.declarators:
            ctx.declare(d.name, tname(s.type))
            init = f' = {expr(d.initializer, ctx)}' if d.initializer is not None else ''
            if isinstance(d.initializer, ArrayInitializer): init = ' = ' + todo(ctx, 'array initializer')
            out += f'{p}{ctype(s.type)} {d.name}{init};\n'
        return out
    if isinstance(s, StatementExpression):
        return f'{p}{expr(s.expression, ctx)};\n'
    if isinstance(s, IfStatement):
        out = f'{p}if ({expr(s.condition, ctx)}) {{\n' + stmt_body(s.then_statement, ctx, ind + 1) + f'{p}}}'
        if s.else_statement is not None:
            if isinstance(s.else_statement, IfStatement):
                out += ' else ' + stmt(s.else_statement, ctx, ind).lstrip()
            else:
                out += ' else {\n' + stmt_body(s.else_statement, ctx, ind + 1) + f'{p}}}\n'
            return out
        return out + '\n'
    if isinstance(s, WhileStatement):
        uid = take_uid(ctx)
        return f'{p}while ({expr(s.condition, ctx)}) {{\n' + stmt_body(s.body, ctx, ind + 1) + cont_label(uid, ind) + f'{p}}}\n'
    if isinstance(s, DoStatement):
        uid = take_uid(ctx)
        return f'{p}do {{\n' + stmt_body(s.body, ctx, ind + 1) + cont_label(uid, ind) + f'{p}}} while ({expr(s.condition, ctx)});\n'
    if isinstance(s, ForStatement):
        uid = take_uid(ctx)
        c = s.control
        if isinstance(c, EnhancedForControl):
            return f'{p}{{ /* J2C_TODO: for-each */ }}\n' + todo_line(ctx, ind, 'for-each')
        ctx.push()
        init = ''
        if isinstance(c.init, VariableDeclaration):
            parts = []
            for d in c.init.declarators:
                ctx.declare(d.name, tname(c.init.type))
                parts.append(f'{ctype(c.init.type)} {d.name} = {expr(d.initializer, ctx)}')
            init = ', '.join(parts)
        elif c.init is not None:
            init = ', '.join(expr(x, ctx) for x in (c.init if isinstance(c.init, list) else [c.init]))
        cond = expr(c.condition, ctx) if c.condition is not None else ''
        upd = ', '.join(expr(x, ctx) for x in (c.update or []))
        body = stmt_body(s.body, ctx, ind + 1) + cont_label(uid, ind)
        ctx.pop()
        return f'{p}for ({init}; {cond}; {upd}) {{\n' + body + f'{p}}}\n'
    if isinstance(s, ReturnStatement):
        return f'{p}return {expr(s.expression, ctx)};\n' if s.expression is not None else f'{p}return;\n'
    if isinstance(s, BreakStatement):
        if not s.goto: return f'{p}break;\n'
        uid = ctx.find_label(s.goto)
        return f'{p}goto J2C_BRK_{uid};\n' if uid else todo_line(ctx, ind, 'break rotulado sem alvo')
    if isinstance(s, ContinueStatement):
        if not s.goto: return f'{p}continue;\n'
        uid = ctx.find_label(s.goto)
        return f'{p}goto J2C_CONT_{uid};\n' if uid else todo_line(ctx, ind, 'continue rotulado sem alvo')
    if isinstance(s, SwitchStatement):
        out = f'{p}switch ({expr(s.expression, ctx)}) {{\n'
        for case in s.cases:
            labels = case.case or []
            if not labels: out += f'{p}default:\n'
            for lb in labels: out += f'{p}case {expr(lb, ctx)}:\n'
            for st in case.statements or []: out += stmt(st, ctx, ind + 1)
        return out + f'{p}}}\n'
    if isinstance(s, TryStatement):
        # try/catch nao existe em C: corpo inline, catch descartado. APROXIMACAO marcada J2C_REVIEW.
        ctx.review += 1; REVIEW[0] += 1
        return '    ' * ind + '/* J2C_REVIEW: try/catch aproximado (catch ignorado) */\n' + stmt(s.block, ctx, ind)
    if isinstance(s, ThrowStatement): return todo_line(ctx, ind, 'throw')
    if isinstance(s, SynchronizedStatement): return todo_line(ctx, ind, 'synchronized')
    return todo_line(ctx, ind, type(s).__name__)


def take_uid(ctx):
    """uid do loop rotulado em emissao (consumido uma vez, para que loops internos nao o herdem)."""
    uid = ctx.pending_uid; ctx.pending_uid = None
    return uid


def cont_label(uid, ind):
    return ('    ' * (ind)) + f'J2C_CONT_{uid}:;\n' if uid else ''


def todo_line(ctx, ind, why):
    return '    ' * ind + todo(ctx, 'comando ' + why) + ';\n'


def stmt_body(s, ctx, ind):
    if s is None: return ''
    return stmt(s, ctx, ind)


def translate_class(cls, outdir, report):
    name = cls.name
    own_static = set(); own_inst = set(); own_methods = {}; own_types = {}
    fields = {}
    for f in cls.fields:
        for d in f.declarators:
            ftype = tname(f.type)
            fields[d.name] = (ctype(f.type), ftype)
            own_types[d.name] = ftype
            if 'static' in (f.modifiers or []): own_static.add(d.name)
            else: own_inst.add(d.name)
    for m in cls.methods:
        if 'static' in (m.modifiers or []): own_static.add(m.name)
    hdr = [f'/* gerado por j2c.py v2 a partir de {name}.java — revisar antes de compilar */',
           f'#ifndef J2C_{name.upper()}_H', f'#define J2C_{name.upper()}_H',
           '#include <stdint.h>', '#include <stdbool.h>', '#include "j2c_runtime.h"', '#include "j2c_types.h"', '']
    hdr.append(f'typedef struct {name} {{')
    for fname, (ct, _) in fields.items():
        if fname not in own_static: hdr.append(f'    {ct} {fname};')
    hdr.append(f'}} {name};'); hdr.append('')
    for fname, (ct, _) in fields.items():
        if fname in own_static: hdr.append(f'extern {ct} {name}_{fname};')
    hdr.append('')
    src = [f'/* gerado por j2c.py v2 — {name} */', '#include "j2c_all.h"', '']
    counts = Counter()
    for m in cls.methods:
        ctx = Ctx(name, own_static, own_inst, own_methods, own_types, KNOWN)
        ctx.is_static_ctx = 'static' in (m.modifiers or [])
        for fname, (ct, ftype) in fields.items():
            if fname in own_static: ctx.static_field(fname, ftype)
        params = []
        for p_ in m.parameters:
            ctx.declare(p_.name, tname(p_.type)); params.append(f'{ctype(p_.type)} {p_.name}')
        if not ctx.is_static_ctx: params.insert(0, f'{name} *self')
        rt = ctype(m.return_type)
        overloads = [x for x in cls.methods if x.name == m.name]
        k = overloads.index(m)
        base_m = method_base(name, m.name)
        msym = base_m if len(overloads) == 1 else f'{base_m}__{k}'
        sig = f'{rt} {msym}({", ".join(params) if params else "void"})'
        try:
            body = stmt(m.body, ctx, 1) if m.body else ''
        except Exception as ex:
            body = todo_line(ctx, 1, f'erro do tradutor: {type(ex).__name__}: {str(ex)[:60]}')
        status = 'parcial' if ctx.todo else ('revisar' if ctx.review else 'completo')
        counts[status] += 1
        report.append((name, m.name, status, len(ctx.todo)))
        hdr.append(sig + ';')
        src.append(f'/* {status}: {len(ctx.todo)} TODO */')
        src.append(sig + ' {\n' + body + '}\n')
    hdr.append('#endif')
    os.makedirs(outdir, exist_ok=True)
    open(os.path.join(outdir, f'{name}.h'), 'w').write('\n'.join(hdr) + '\n')
    open(os.path.join(outdir, f'{name}.c'), 'w').write('\n'.join(src) + '\n')
    return counts


def write_types(outdir, known, classes):
    """j2c_types.h: 'typedef struct X X;' para classes do projeto e 'typedef void X;' para externos."""
    # tipos vem do AST (indice Java), nao de regex sobre o C: 'a * b' em C nao e declaracao de tipo.
    used = set()
    for info in INDEX.values():
        for tn in list(info['fields'].values()) + [x for sl in info['sigs'].values() for sg in sl for x in sg['p'] + [sg['rt']]]:
            if not tn: continue
            base = tn.replace('[]', '')
            if base in PRIM or base in ('String', 'void'): continue
            used.add(base)
    used -= {'J2C_TODO'}
    lines = ['/* gerado por j2c.py: tipos do projeto (struct) e externos (void, ponteiro opaco) */',
             '#ifndef J2C_TYPES_H', '#define J2C_TYPES_H']
    for n in sorted(used):
        lines.append(f'typedef struct {n} {n};' if n in known else f'typedef void {n};')
    lines.append('#endif')
    open(os.path.join(outdir, 'j2c_types.h'), 'w').write('\n'.join(lines) + '\n')


def tname_c(t):
    """nome Java simples (com '[]') -> tipo C de declaracao."""
    if t is None or t == 'void': return 'void'
    if t.endswith('[]'): return tname_c(t[:-2]) + ' *'
    if t == 'String': return 'const char *'
    if t in PRIM: return PRIM[t]
    return f'{t} *'


def write_externs(outdir, translated):
    """j2c_externs.h: 'extern' dos campos estaticos de classes do projeto que NAO foram traduzidas
    nesta rodada (ex.: ExtraModes_mode). Assim o C reconhece o nome; o valor fica no modulo dono."""
    lines = ['/* gerado por j2c.py: campos estaticos de classes nao traduzidas nesta rodada */',
             '#ifndef J2C_EXTERNS_H', '#define J2C_EXTERNS_H']
    for cls in sorted(INDEX):
        if cls in translated: continue
        info = INDEX[cls]
        for f in sorted(info['static_fields']):
            lines.append(f'extern {tname_c(info["fields"].get(f))} {cls}_{f};')
    lines.append('#endif')
    open(os.path.join(outdir, 'j2c_externs.h'), 'w').write('\n'.join(lines) + '\n')


def write_all(outdir, names):
    lines = ['#ifndef J2C_ALL_H', '#define J2C_ALL_H', '#include "j2c_runtime.h"', '#include "j2c_types.h"',
             '#include "j2c_externs.h"']
    allnames = set(names) | {f[:-2] for f in os.listdir(outdir) if f.endswith('.h') and not f.startswith('j2c_')}
    for n in sorted(allnames): lines.append(f'#include "{n}.h"')
    lines.append('#endif')
    open(os.path.join(outdir, 'j2c_all.h'), 'w').write('\n'.join(lines) + '\n')


def main():
    global KNOWN
    if len(sys.argv) < 3:
        print(__doc__); sys.exit(1)
    path, outdir = sys.argv[1], sys.argv[2]
    only = sys.argv[sys.argv.index('--class') + 1] if '--class' in sys.argv else None
    src = open(path, encoding='utf-8', errors='replace').read()
    tree = javalang.parse.parse(src)
    classes = [c for _, c in tree.filter(ClassDeclaration)]
    top = [c for c in classes if (only is None or c.name == only)]
    KNOWN = {c.name for c in classes}
    index_file(path)
    if '--known-dir' in sys.argv:
        kd = sys.argv[sys.argv.index('--known-dir') + 1]
        for root, _, files in os.walk(kd):
            for fn in files:
                if fn.endswith('.java'):
                    fp = os.path.join(root, fn)
                    KNOWN |= set(re.findall(r'\b(?:class|interface|enum)\s+([A-Za-z_][A-Za-z0-9_]*)',
                                            open(fp, encoding='utf-8', errors='replace').read()))
                    index_file(fp)
    KNOWN |= set(INDEX)
    report = []; total = Counter()
    for c in top:
        total += translate_class(c, outdir, report)
    write_externs(outdir, {c.name for c in top})
    write_types(outdir, KNOWN, classes)
    write_all(outdir, [c.name for c in top])
    rep = os.path.join(outdir, 'j2c_report.txt')
    with open(rep, 'w') as f:
        f.write(f'metodos: {sum(total.values())}  completos: {total["completo"]}  revisar (try/catch aproximado): {total["revisar"]}  parciais (TODO): {total["parcial"]}\n\n')
        f.write('TODOs por motivo:\n')
        for k, v in TODOS.most_common(): f.write(f'  {v:5d}  {k}\n')
        f.write('\nPor metodo:\n')
        for cls_, m, st, n in report: f.write(f'  {cls_}.{m}: {st} ({n} TODO)\n')
    print(open(rep).read().split('\n\n')[0])
    print('TODOs por motivo (top 12):')
    for k, v in TODOS.most_common(12): print(f'  {v:5d}  {k}')


if __name__ == '__main__':
    main()
