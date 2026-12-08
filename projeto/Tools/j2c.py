#!/usr/bin/env python3
"""j2c.py v4 - tradutor Java -> C para o port do TCB (Android -> PSP).

Uso:  python3 j2c.py <dir_java> <saida_dir> [--compat <dir_include>] [--only Cls1,Cls2]

Novidades da v4 sobre a v3 (que traduzia 1 classe por vez, sem `new`):
  * indice global de TODAS as classes do diretorio (hierarquia `extends` incluida);
  * `new Cls(args)` -> Cls_new(args) (alocador + construtor gerados);
  * arrays com comprimento (cabecalho escondido) e `.length`;
  * String como `const char *` com runtime Str_*; concatenacao com qualquer tipo;
  * colecoes genericas (List/ArrayList/Map/HashMap/Set/Iterator) -> J2CList/J2CMap;
  * APIs Android resolvidas pelo indice dos headers da camada android_psp_compat
    (ex.: bmp.getWidth() -> Bitmap_getWidth(bmp));
  * `instanceof` com tag de classe; campos estaticos; inicializadores estaticos.

O que continua virando J2C_TODO (contado no relatorio):
  * lambdas e classes anonimas (precisam de conversao de closure);
  * reflexao, generics complexos, excecoes com try/catch real;
  * chamadas a APIs Android que a camada de compatibilidade nao implementa.
"""
import sys, os, re
import javalang

# AndroidGLRender_isDeviceSupportGLES2: no Android original consultava o aparelho. Aqui: ES 2 por padrao;
# TCB_GLES1=1 no ambiente (ou -DTCB_GLES1) forca o caminho ES 1.1 (funcao fixa, GL10_*).
ISDEVICEGLES2_C = r"""bool AndroidGLRender_isDeviceSupportGLES2(void) {
#ifdef TCB_GLES1
    return false;
#else
    static int es2 = -1;
    if (es2 < 0) { const char *e = getenv("TCB_GLES1"); es2 = !(e && *e && *e != '0'); }
    return es2 != 0;
#endif
}"""

from javalang.tree import *
from collections import Counter, OrderedDict


# --- correcao do javalang: expressao entre parenteses perdia os operadores unarios internos ---
# Em parse_expression_3 o javalang faz `primary.prefix_operators = prefix_operators` (e zera
# selectors/postfix) DEPOIS de parse_primary. Quando o primary e uma expressao entre parenteses,
# o no devolvido e a propria expressao interna, entao `(short)(-y)` virava `(short)(y)` e
# `(i++)` perdia o `++`. Aqui os operadores/seletores internos sao preservados.
def _j2c_patch_javalang():
    from javalang import parser as _jp, tree as _jt
    from javalang.tokenizer import Operator as _Op
    if getattr(_jp.Parser, '_j2c_paren_fix', False):
        return
    def parse_expression_3(self):
        prefix_operators = list()
        while self.tokens.look().value in _Op.PREFIX:
            prefix_operators.append(self.tokens.next().value)
        if self.would_accept('('):
            try:
                with self.tokens:
                    lambda_exp = self.parse_lambda_expression()
                    if lambda_exp:
                        return lambda_exp
            except _jp.JavaSyntaxError:
                pass
            try:
                with self.tokens:
                    self.accept('(')
                    cast_target = self.parse_type()
                    self.accept(')')
                    expression = self.parse_expression_3()
                    cast = _jt.Cast(type=cast_target, expression=expression)
                    if prefix_operators:
                        # -(T)x: o javalang descartava; preserva no no de cast
                        cast.prefix_operators = prefix_operators
                    return cast
            except _jp.JavaSyntaxError:
                pass
        primary = self.parse_primary()
        inner_prefix = list(getattr(primary, 'prefix_operators', None) or [])
        inner_sel = list(getattr(primary, 'selectors', None) or [])
        inner_post = list(getattr(primary, 'postfix_operators', None) or [])
        primary.prefix_operators = prefix_operators + inner_prefix
        primary.selectors = inner_sel
        primary.postfix_operators = inner_post
        token = self.tokens.look()
        while token.value in '[.':
            selector = self.parse_selector()
            selector._position = token.position
            primary.selectors.append(selector)
            token = self.tokens.look()
        while token.value in _Op.POSTFIX:
            primary.postfix_operators.append(self.tokens.next().value)
            token = self.tokens.look()
        return primary
    _jp.Parser.parse_expression_3 = parse_expression_3
    _jp.Parser._j2c_paren_fix = True

if not os.environ.get("J2C_NO_PAREN_FIX"):
    _j2c_patch_javalang()

# ---------------------------------------------------------------- tipos
PRIM = {'int': 'int32_t', 'long': 'int64_t', 'short': 'int16_t', 'byte': 'int8_t',
        'char': 'uint16_t', 'boolean': 'bool', 'double': 'double', 'float': 'float', 'void': 'void'}
CONTAINERS = {
    'List': 'J2CList', 'ArrayList': 'J2CList', 'Collection': 'J2CList', 'Vector': 'J2CList',
    'LinkedList': 'J2CList', 'ArrayDeque': 'J2CList', 'Deque': 'J2CList', 'Queue': 'J2CList', 'Stack': 'J2CList', 'Set': 'J2CList', 'HashSet': 'J2CList', 'LinkedHashSet': 'J2CList',
    'Map': 'J2CMap', 'HashMap': 'J2CMap', 'Hashtable': 'J2CMap', 'LinkedHashMap': 'J2CMap',
    'Iterator': 'J2CIter', 'StringBuilder': 'J2CSB', 'StringBuffer': 'J2CSB',
}
BOXES = {'Integer', 'Long', 'Float', 'Double', 'Boolean', 'Character', 'Byte', 'Short'}
C_KEYWORDS = {
    'auto', 'break', 'case', 'char', 'const', 'continue', 'default', 'do', 'double',
    'else', 'enum', 'extern', 'float', 'for', 'goto', 'if', 'inline', 'int', 'long',
    'register', 'restrict', 'return', 'short', 'signed', 'sizeof', 'static', 'struct',
    'switch', 'typedef', 'union', 'unsigned', 'void', 'volatile', 'while', '_Bool',
    '_Complex', '_Imaginary'
}


def c_ident(name):
    """Evita que identificadores Java virem palavras reservadas ao gerar C."""
    return f'j2c_{name}' if name in C_KEYWORDS else name


TODOS = Counter()
CLINIT_KEYS = []   # v030_1: classes com __clinit (campos static / blocos static)
REPORT = []
CLS = OrderedDict()      # chave C -> info
BYNAME = {}              # nome simples -> chave C
BYNAME_ALL = {}          # nome simples -> todas as chaves (classes aninhadas homonimas: MenuKit.Entry / NewMenu.Entry)
CUR_FILE = None          # arquivo Java em traducao: a classe homonima do mesmo arquivo tem preferencia


def resolve_ambiguous(jt):
    """Troca nomes simples ambiguos (classes aninhadas homonimas) pela chave da classe do arquivo em traducao."""
    if not jt or not CUR_FILE:
        return jt
    def one(m):
        n = m.group(0)
        ks = BYNAME_ALL.get(n)
        if ks and len(ks) > 1:
            for k in ks:
                if k in CLS and CLS[k].file == CUR_FILE:
                    return k
        return n
    return re.sub(r'\b[A-Z]\w*\b', one, jt)


def byname(n, default=None):
    ks = BYNAME_ALL.get(n)
    if ks and len(ks) > 1 and CUR_FILE:
        for k in ks:
            if k in CLS and CLS[k].file == CUR_FILE:
                return k
    return BYNAME.get(n, default)
EXT = {}                 # (Classe, metodo) -> {'rt','params','cname'}
EXTFIELD = {}            # (Classe, campo) -> ctype
EXTTYPES = set()
COMPAT_TYPES = set()
MARK = 'J2C_TODO'
SHIM_TYPES = {'File', 'InputStream', 'OutputStream', 'FileInputStream', 'FileOutputStream', 'BufferedReader', 'BufferedWriter', 'FileWriter', 'FileReader', 'ByteArrayOutputStream', 'DataInputStream', 'RandomAccessFile', 'ByteBuffer', 'FloatBuffer', 'IntBuffer', 'ShortBuffer', 'Pattern', 'Matcher', 'SparseBooleanArray', 'ArrayDeque', 'SimpleDateFormat', 'J2CList', 'J2CMap', 'J2CIter', 'J2CSB', 'J2CStrMap'}
RESOURCE_CLOSE = {
    'InputStream': 'InputStream_close', 'OutputStream': 'OutputStream_close',
    'FileInputStream': 'FileInputStream_close', 'FileOutputStream': 'FileOutputStream_close',
    'BufferedReader': 'BufferedReader_close', 'BufferedWriter': 'BufferedWriter_close',
    'FileReader': 'FileReader_close', 'FileWriter': 'FileWriter_close',
    'DataInputStream': 'DataInputStream_close', 'RandomAccessFile': 'RandomAccessFile_close',
    'ByteArrayOutputStream': 'ByteArrayOutputStream_close',
}
# Opaque Java classes used only by optional Android paths (network/video/zip,
# notifications and desktop-like helpers).  Declaring them keeps the generated
# C valid while their unsupported operations retain an explicit TODO/fallback.
OPTIONAL_STUB_TYPES = {
    'MediaFormat', 'BufferInfo', 'Image', 'Plane', 'UiModeManager',
    'ActivityManager', 'ConfigurationInfo', 'IntentFilter', 'GestureDetector',
    'NotificationManager', 'NetworkInfo', 'CRC32', 'Options', 'Window',
    'IOException', 'URL', 'HttpURLConnection', 'ZipEntry', 'ZipFile',
    'ZipOutputStream', 'MessageDigest', 'Cipher', 'Key', 'SecretKey',
    'Surface', 'SurfaceTexture', 'MediaCodec', 'ConnectivityManager',
    'WifiManager', 'BluetoothAdapter', 'BluetoothDevice', 'BluetoothSocket',
    'AssetManager', 'AssetFileDescriptor', 'Resources', 'Configuration',
    'DisplayMetrics', 'Intent', 'Bundle', 'Notification', 'ContextWrapper',
    'StringWriter', 'CharsetDecoder', 'CharsetDetector', 'CharsetMatch',
    'Method', 'BigDecimal', 'Calendar', 'ColorMatrix', 'DefaultHttpClient',
    'Document', 'DocumentBuilder', 'Editor', 'FontMetrics', 'HttpParams',
    'HttpPost', 'HttpResponse', 'InetSocketAddress', 'Layout', 'Locale',
    'LongBuffer', 'MotionRange', 'NodeList', 'NotificationChannel',
    'OnClickListener', 'PrintWriter', 'StackTraceElement', 'TextPaint',
    'Throwable', 'WindowManager', 'ZipInputStream', 'StateListDrawable',
    'RotateAnimation', 'InputMethodManager', 'MediaCodecInfo', 'DocumentFile',
    'InputManager', 'Enumeration', 'NetworkInterface', 'ScrollView', 'FilenameFilter',
    'FileFilter', 'Cursor', 'POIFSFileSystem', 'DocumentInputStream',
    'OutputStreamWriter', 'InflaterInputStream', 'BufferedOutputStream',
}

# hierarquia das classes Android implementadas na camada de compatibilidade
# (o C usa Class_metodo sem heranca; aqui replicamos o "extends" do Java)
ANDROID_PARENT = {
    'Button': 'TextView', 'EditText': 'TextView', 'ImageButton': 'ImageView', 'CheckBox': 'TextView',
    'TextView': 'View', 'ImageView': 'View', 'VideoView': 'View', 'SeekBar': 'View', 'ProgressBar': 'View', 'ViewGroup': 'View',
    'LinearLayout': 'ViewGroup', 'FrameLayout': 'ViewGroup', 'RelativeLayout': 'ViewGroup',
    'ScrollView': 'ViewGroup', 'HorizontalScrollView': 'ViewGroup', 'ListView': 'ViewGroup',
    'AdapterView': 'ViewGroup', 'View': None,
    'AlertDialog': 'Dialog', 'ProgressDialog': 'Dialog', 'Dialog': None,
    'BitmapDrawable': 'Drawable', 'GradientDrawable': 'Drawable', 'StateListDrawable': 'Drawable', 'Drawable': None,
    'AlphaAnimation': 'Animation', 'TranslateAnimation': 'Animation', 'RotateAnimation': 'Animation',
    'ScaleAnimation': 'Animation', 'AnimationSet': 'Animation', 'Animation': None,
    'ObjectAnimator': 'ValueAnimator', 'ValueAnimator': 'Animator', 'AnimatorSet': 'Animator', 'Animator': None,
    'ArrayAdapter': 'BaseAdapter', 'BaseAdapter': 'Adapter', 'Adapter': None,
    'Activity': 'Context', 'Service': 'Context', 'Context': None,
    'Handler': None, 'Thread': None, 'Timer': None,
    'AppCompatActivity': 'Activity',
    # Streams do JDK: FileOutputStream.write/flush e FileInputStream.read caem nas funcoes da classe-base
    # (antes viravam J2C_TODO e o arquivo era truncado sem gravar nada).
    'FileOutputStream': 'OutputStream', 'FileInputStream': 'InputStream',
}



def todo(why, text=''):
    TODOS[why] += 1
    return f'{MARK}("{why}"' + ((', ' + crepr(text)) if text else '') + ')'


def crepr(s):
    return '"' + str(s).replace('\\', '\\\\').replace('"', '\\"').replace('\n', ' ')[:60] + '"'


def strip_gen(t):
    return re.sub(r'<.*>', '', t).strip() if t else t


def gen_args(t):
    m = re.search(r'<(.*)>', t or '')
    if not m:
        return []
    inner, depth, cur = m.group(1), 0, ''
    out = []
    for ch in inner:
        if ch == '<':
            depth += 1
        elif ch == '>':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip()); cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def dims_of(t):
    # Conte apenas as dimensões do tipo externo. Em `List<byte[]>`, o `[]`
    # pertence ao parâmetro genérico e não deve virar `J2CList **`.
    s = (t or '').strip()
    m = re.search(r'(\[\])+$', s)
    return len(m.group(0)) // 2 if m else 0


def base_of(t):
    return strip_gen(re.sub(r'(\[\])+', '', t or '').strip())


def ctype(t):
    """Tipo Java (string) -> declaracao C."""
    if not t:
        return 'void'
    d = dims_of(t)
    b = base_of(t)
    if b in PRIM:
        c = PRIM[b]
    elif b == 'String':
        c = 'const char *'
    elif b == 'Options':
        c = 'BitmapFactory_Options *'      # BitmapFactory.Options
    elif b == 'AlertDialog.Builder':
        c = 'AlertDialogBuilder *'
    elif b in ('Notification.Builder', 'AudioAttributes.Builder'):
        c = 'void *'
    elif b in CONTAINERS:
        c = CONTAINERS[b] + ' *'
    elif b in ('Object',) or b in BOXES:
        c = 'void *'
    elif byname(b) in CLS and CLS[BYNAME[b]].is_enum:
        c = 'int32_t'
    else:
        c = f'{byname(b, b)} *'
    return c + (' *' * d)


def jt_of_node(t):
    """javalang Type -> string Java (com [] e generics)."""
    if t is None:
        return None
    if isinstance(t, BasicType):
        return t.name + ('[]' * len(t.dimensions or []))
    if isinstance(t, ReferenceType):
        name = t.name
        sub = t
        parts = [name] if name else []
        while getattr(sub, 'sub_type', None) is not None:
            sub = sub.sub_type
            parts.append(sub.name)
        name = sub.name
        full = '.'.join(parts)
        for nested in ('AlertDialog.Builder', 'Notification.Builder', 'AudioAttributes.Builder'):
            if full.endswith(nested):
                name = nested
                break
        args = getattr(sub, 'arguments', None) or []
        s = name
        if args:
            s += '<' + ','.join(jt_of_node(a.type) or 'Object' for a in args) + '>'
        return resolve_ambiguous(s + ('[]' * len(t.dimensions or [])))
    return None


# ---------------------------------------------------------------- indice
class Info:
    def __init__(self, key, node, simple, file):
        self.key = key; self.node = node; self.simple = simple; self.file = file
        self.extends = None
        self.outer_key = None
        self.inner_nonstatic = False
        self.fields = OrderedDict()      # nome -> (jt, ctype, static)
        self.methods = {}                # nome -> [sig]
        self.ctors = []
        self.static_inits = []
        self.static_field_inits = []   # v030_1: campos static com inicializador (antes ignorados)
        self.is_enum = isinstance(node, EnumDeclaration)
        self.abstract = 'abstract' in (getattr(node, 'modifiers', None) or [])

    def all_fields(self, seen=None):
        """campos de instancia da raiz para a folha (ordem de layout); sombreamento e ignorado."""
        out = []
        if self.extends and self.extends in CLS:
            out += CLS[self.extends].all_fields()
        names = {n for n, _, _ in out}
        for n, v in self.fields.items():
            if not v[2] and n not in names:
                out.append((n, v[0], v[1]))
        return out

    def find_method(self, name):
        if name in self.methods:
            return self, self.methods[name]
        if self.extends and self.extends in CLS:
            return CLS[self.extends].find_method(name)
        return None, None

    def find_field(self, name):
        if name in self.fields:
            return self, self.fields[name]
        if self.extends and self.extends in CLS:
            return CLS[self.extends].find_field(name)
        return None, None


def add_class(node, outer, file):
    simple = node.name
    key = simple
    if key in CLS:
        k = 2
        cand = f'{simple}_{k}'
        while cand in CLS:
            k += 1; cand = f'{simple}_{k}'
        key = cand
    info = Info(key, node, simple, file)
    if outer is not None:
        outer_name = outer.name if hasattr(outer, 'name') else str(outer)
        info.outer_key = byname(outer_name, outer_name)
        info.inner_nonstatic = 'static' not in (getattr(node, 'modifiers', None) or [])
    ext = getattr(node, 'extends', None)
    if ext is not None:
        info.extends = jt_of_node(ext)
    CLS[key] = info
    NODE_KEY[id(node)] = key
    info.captures = []
    info.anon_super = None
    BYNAME.setdefault(simple, key)
    BYNAME_ALL.setdefault(simple, []).append(key)
    if isinstance(node, ClassDeclaration) or isinstance(node, EnumDeclaration):
        for f in (node.fields or []):
            for d in f.declarators:
                jt = jt_of_node(f.type) or 'Object'
                info.fields[d.name] = (jt, ctype(jt), 'static' in (f.modifiers or []), d.initializer)
                if 'static' in (f.modifiers or []) and d.initializer is not None:
                    info.static_field_inits.append((d.name, (jt or 'Object') + '[]' * len(getattr(d, 'dimensions', None) or []), d.initializer))
        for m in (node.methods or []):
            sig = {'name': m.name, 'p': [jt_of_node(q.type) or 'Object' for q in m.parameters],
                   'rt': jt_of_node(m.return_type) or 'void', 'static': 'static' in (m.modifiers or []),
                   'node': m, 'owner': key, 'params': [q.name for q in m.parameters]}
            info.methods.setdefault(m.name, []).append(sig)
        for c in (node.constructors or []):
            info.ctors.append({'p': [jt_of_node(q.type) or 'Object' for q in c.parameters], 'node': c,
                               'params': [q.name for q in c.parameters]})
        for b in (node.body or []):
            if isinstance(b, BlockStatement):
                info.static_inits.append(b)
    if info.is_enum:
        for ordinal, c in enumerate(node.body.constants or []):
            info.fields[c.name] = ('int', 'int32_t', True, ordinal)
    return info


def index_java(root):
    files = []
    for dp, dns, fns in os.walk(root):
        dns.sort()                       # ordem de varredura igual em todo SO (a numeracao Entry_2/anonimas depende dela)
        for fn in sorted(fns):
            if fn.endswith('.java'):
                files.append(os.path.join(dp, fn))
    trees = []
    for fp in files:
        try:
            with open(fp, encoding='utf-8', errors='replace') as source_file:
                source = source_file.read()
            tree = javalang.parse.parse(source)
        except Exception as ex:
            print(f'  ! parse falhou: {fp}: {type(ex).__name__}', file=sys.stderr)
            continue
        trees.append((fp, tree))
        for ntype in (ClassDeclaration, EnumDeclaration):
            for path, node in tree.filter(ntype):
                parents = [p for p in path if isinstance(p, (ClassDeclaration, EnumDeclaration))]
                add_class(node, parents[-1] if parents else None, fp)
    # Segunda passada: classes anonimas e lambdas viram classes geradas (precisam das nomeadas indexadas).
    for fp, tree in trees:
        index_anonymous(tree, fp)
    # heranca por nome simples
    global CUR_FILE
    for info in CLS.values():
        CUR_FILE = info.file
        for name, (jt, _c, st, init) in list(info.fields.items()):
            info.fields[name] = (resolve_ambiguous(jt), _c, st, init)
        for sigs in info.methods.values():
            for sg in sigs:
                sg['rt'] = resolve_ambiguous(sg.get('rt'))
                sg['p'] = [resolve_ambiguous(x) for x in sg.get('p', [])]
        for sg in info.ctors:
            sg['p'] = [resolve_ambiguous(x) for x in sg.get('p', [])]
    CUR_FILE = None
    for info in CLS.values():
        if info.extends:
            info.extends = byname(info.extends, info.extends)
        # Tipos de campos podem referenciar enums ainda nao indexados.
        for name, (jt, _ct, static, init) in list(info.fields.items()):
            info.fields[name] = (jt, ctype(jt), static, init)
    return files


# Permit the normal C spelling `Type *func(...)` as well as `Type func(...)`.
# The previous mandatory whitespace before the function name missed pointer
# return types when the `*` was adjacent to the name (the common style in the
# jdk shim), leaving overloads such as File_new2 invisible to the resolver.
HDR_RE = re.compile(r'^\s*(?:static\s+inline\s+|extern\s+)?([A-Za-z_][A-Za-z0-9_ \*]*?\*?)\s*([A-Za-z_][A-Za-z0-9_]*)\((.*?)\)\s*[;{]')


COMPAT_MISSING = []   # diretórios de headers pedidos e ausentes


def index_compat(incdir):
    """Indexa prototipos e structs da camada android_psp_compat."""
    if not incdir:
        return
    # Separadores: ';' (Windows) ou ':' (POSIX). Um ':' seguido de barra e a letra de
    # unidade do Windows (C:\...), nao um separador.
    # POSIX: ':' separa (e o caminho absoluto comeca com '/', entao o ':' vem seguido de barra: a regra antiga nao separava e NENHUM
    # header era indexado no CI Linux). Windows: so ';' (':' e a letra de unidade).
    pieces = incdir.split(';')
    if os.name != 'nt':
        pieces = [q for piece in pieces for q in piece.split(':')]
    dirs = [d for d in pieces if d and os.path.isdir(d)]
    missing = [d for d in pieces if d and not os.path.isdir(d)]
    if missing:
        # Sem a camada android_psp_compat, APIs Android/GL viram J2C_TODO: o aviso evita drift silencioso.
        COMPAT_MISSING.extend(missing)
        import sys as _sys
        print('aviso: diretorio de headers ausente (APIs externas nao indexadas): ' + ', '.join(missing), file=_sys.stderr)
    for d in dirs:
        index_compat_dir(d)


def index_compat_dir(incdir):
    for fn in sorted(os.listdir(incdir)):
        if not fn.endswith('.h'):
            continue
        with open(os.path.join(incdir, fn), encoding='utf-8', errors='replace') as header_file:
            txt = header_file.read()
        for m in re.finditer(r'typedef\s+struct\s*([A-Za-z_][A-Za-z0-9_]*)?\s*\{(.*?)\}\s*([A-Za-z_][A-Za-z0-9_]*)\s*;', txt, re.S):
            body, tname = m.group(2), m.group(3)
            EXTTYPES.add(tname)
            for line in body.split(';'):
                line = line.strip()
                if not line or line.startswith('/*') or line.startswith('//'):
                    continue
                # `int width, height, ml;` (varios campos por declaracao)
                m3 = re.match(r'^([A-Za-z_][A-Za-z0-9_ \*]*?)\s+([A-Za-z_][A-Za-z0-9_]*(?:\s*,\s*[A-Za-z_][A-Za-z0-9_]*)+)$', line)
                if m3:
                    for nm in [x.strip() for x in m3.group(2).split(',')]:
                        EXT_FIELD_TMP.setdefault(tname, {})[nm] = (m3.group(1).strip(), False)
                    continue
                mm = re.match(r'^([A-Za-z_][A-Za-z0-9_ \*]*?)\s+([A-Za-z_][A-Za-z0-9_]*)\s*(\[[^\]]*\])?$', line)
                if mm:
                    EXT_FIELD_TMP.setdefault(tname, {})[mm.group(2)] = (mm.group(1).strip(), mm.group(3) is not None)
        for tm in re.finditer(r'\}\s*([A-Za-z_]\w*)\s*;', txt):
            COMPAT_TYPES.add(tm.group(1))
        for tm in re.finditer(r'typedef\s+[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\s*;', txt):
            COMPAT_TYPES.add(tm.group(1))
        for tm in re.finditer(r'typedef\s+[^;]*?\(\s*\*\s*([A-Za-z_]\w*)\s*\)\s*\([^;]*\)\s*;', txt):
            COMPAT_TYPES.add(tm.group(1))
        # Assinatura dos callbacks (para os trampolins objeto Java -> funcao C com `void *user` no fim).
        for tm in re.finditer(r'typedef\s+([^;(]*?)\s*\(\s*\*\s*([A-Za-z_]\w*)\s*\)\s*\(([^;)]*)\)\s*;', txt):
            ps = [p.strip() for p in tm.group(3).split(',') if p.strip() and p.strip() != 'void']
            if ps and re.search(r'void\s*\*\s*\w*$', ps[-1]):
                CALLBACK_SIG[tm.group(2)] = (tm.group(1).strip(), ps)
        index_compat_constants(txt)
        # varios prototipos na mesma linha (ex.: `void SeekBar_setMax(...); void SeekBar_setProgress(...);`): indexa todos
        lines_ = []
        for line in txt.split('\n'):
            if line.count(');') >= 2:
                parts_ = re.split(r'(?<=\));\s+', line)
                lines_.extend(x if x.rstrip().endswith((';', '{')) else x + ';' for x in parts_ if x.strip())
            else:
                lines_.append(line)
        for line in lines_:
            mm = HDR_RE.match(line)
            if not mm:
                continue
            ret, cname, params = mm.group(1).strip(), mm.group(2), mm.group(3)
            # The headers contain static-inline function bodies.  A permissive
            # prototype regex also sees statements such as `return File_new(b)`
            # and used to overwrite the real declaration with the bogus
            # signature (return type "return", parameter name "b").  Keep only
            # declarations/definitions that have a C type as their return
            # portion; body keywords are never API return types.
            if ret in {'return', 'if', 'while', 'for', 'switch', 'sizeof'}:
                continue
            if cname in ('if', 'while', 'for', 'switch', 'return'):
                continue
            parts = cname.split('_')
            if len(parts) < 2:
                # Funcoes GL "puras" (glEnable, glBlendFunc...) da camada PSP: GL10.glX(...) cai nelas.
                if re.match(r'^gl[A-Z]\w*$', cname):
                    plist = [p.strip() for p in params.split(',') if p.strip() and p.strip() != 'void']
                    GLPLAIN[cname] = {'rt': ret, 'params': plist, 'cname': cname}
                continue
            cls, meth = parts[0], '_'.join(parts[1:])
            plist = [p.strip() for p in params.split(',') if p.strip() and p.strip() != 'void']
            EXT[(cls, meth)] = {'rt': ret, 'params': plist, 'cname': cname}
            BYCNAME[cname] = EXT[(cls, meth)]
            # v030_1: AssetManager.open() devolve InputStream em Java; o compat C devolve FILE*.
            if (cls, meth) == ('AssetManager', 'open'):
                EXT[(cls, meth)] = {'rt': 'InputStream *', 'params': plist, 'cname': 'AssetManager_openIS'}
                BYCNAME['AssetManager_openIS'] = EXT[(cls, meth)]


EXT_FIELD_TMP = {}
BYCNAME = {}
GLPLAIN = {}
# Constantes estaticas das classes Java/Android, indexadas dos headers da camada e do jdk_shim:
# `#define Classe_NOME valor` e membros de enum `Classe_NOME`. Ex.: AudioFormat_CHANNEL_OUT_MONO,
# Paint_Style_STROKE (classe aninhada Paint.Style), Integer_MAX_VALUE, Math_PI.
EXT_CONSTS = {}        # nome C -> tipo Java ('int', 'long', 'float', 'double', 'String', 'boolean')
CONST_CLASSES = {'WindowManager', 'Build'}  # prefixos que funcionam como classe: 'AudioFormat', 'Paint', 'Paint_Style'
_CONST_NAME = re.compile(r'^([A-Z][A-Za-z0-9]*)((?:_[A-Z][a-z][A-Za-z0-9]*)*)_([A-Z][A-Z0-9_]*)$')


def _const_type(val):
    v = val.strip()
    v = re.sub(r'/\*.*?\*/|//.*$', '', v).strip()
    if v.startswith('"'):
        return 'String'
    if v in ('true', 'false'):
        return 'boolean'
    if re.search(r'\bFLT_|\d[fF]\b|\(float\)', v):
        return 'float'
    if re.search(r'\bDBL_|\(double\)', v) or re.search(r'\d\.\d|\d[eE][-+]?\d', v):
        return 'double'
    if re.search(r'INT64_|LL\b|\(int64_t\)', v):
        return 'long'
    return 'int'


def _register_const(cname, jtype):
    m = _CONST_NAME.match(cname)
    if not m:
        return
    EXT_CONSTS[cname] = jtype
    cls = m.group(1)
    CONST_CLASSES.add(cls)
    for nested in re.findall(r'_([A-Z][a-z][A-Za-z0-9]*)', m.group(2) or ''):
        cls = f'{cls}_{nested}'
        CONST_CLASSES.add(cls)


EXT_CONST_ALIAS = {}   # ('o', 'a') -> ('ext_o_a', 'boolean'): campos que nao seguem Classe_NOME


def index_compat_constants(txt):
    # Mapeamento explicito: `#define macro valor /* j2c: Classe.campo tipo */`
    for m in re.finditer(r'^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)[ \t]+[^\n]*?/\*\s*j2c:\s*([A-Za-z_]\w*)\.([A-Za-z_]\w*)\s+(\w+)\s*\*/', txt, re.M):
        EXT_CONST_ALIAS[(m.group(2), m.group(3))] = (m.group(1), m.group(4))
        CONST_CLASSES.add(m.group(2))
    for m in re.finditer(r'^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)[ \t]+([^\n]+)$', txt, re.M):
        name, val = m.group(1), m.group(2)
        if name.endswith('_H') or val.lstrip().startswith('('+name):
            continue
        # Macros de funcao tem '(' colado no nome e nao entram aqui (o regex exige espaco).
        _register_const(name, _const_type(val))
    for body in re.findall(r'\benum\b[^{;]*\{([^}]*)\}', txt):
        for item in body.split(','):
            item = re.sub(r'/\*.*?\*/', '', item).strip()
            if not item:
                continue
            name = item.split('=')[0].strip()
            if re.fullmatch(r'[A-Za-z_]\w*', name):
                _register_const(name, 'int')


# nomes Java -> campo da struct da camada C
EXT_TYPE_ALIAS = {'Options': 'BitmapFactory_Options'}   # BitmapFactory.Options
EXT_FIELD_ALIAS = {('LayoutParams', 'leftMargin'): 'ml', ('LayoutParams', 'topMargin'): 'mt',
                   ('LayoutParams', 'rightMargin'): 'mr', ('LayoutParams', 'bottomMargin'): 'mb'}


def ext_field(cls, name):
    cls = EXT_TYPE_ALIAS.get(cls, cls)
    f = EXT_FIELD_TMP.get(cls, {})
    if (cls, name) in EXT_FIELD_ALIAS:
        return f.get(EXT_FIELD_ALIAS[(cls, name)])
    return f.get(name)


# ---------------------------------------------------------------- excecoes
# Hierarquia espelhada de Tools/templates/j2c_except.c (IDs J2C_EX_*).
EXC_PARENT = {
    'Throwable': None, 'Exception': 'Throwable', 'RuntimeException': 'Exception',
    'IllegalArgumentException': 'RuntimeException', 'NumberFormatException': 'IllegalArgumentException',
    'IllegalStateException': 'RuntimeException', 'IndexOutOfBoundsException': 'RuntimeException',
    'NullPointerException': 'RuntimeException', 'UnsupportedOperationException': 'RuntimeException',
    'ActivityNotFoundException': 'RuntimeException',
    'IOException': 'Exception', 'FileNotFoundException': 'IOException', 'EOFException': 'IOException',
    'CharacterCodingException': 'IOException', 'UnsupportedEncodingException': 'IOException',
    'SocketException': 'IOException',
    'InterruptedException': 'Exception', 'IllegalAccessException': 'Exception', 'NameNotFoundException': 'Exception',
    'Error': 'Throwable', 'OutOfMemoryError': 'Error',
}
GENERIC_EXC = '*'          # excecao de tipo desconhecido (chamada a metodo do jogo que pode lancar, `throw e`)


def exc_simple(name):
    return (name or 'Throwable').split('.')[-1]


def exc_id(name):
    n = exc_simple(name)
    return f'J2C_EX_{n}' if n in EXC_PARENT else 'J2C_EX_Exception'


def exc_covers(catch_types, exc):
    """Algum dos tipos capturados pega `exc`? Tipo desconhecido so e coberto por Exception/Throwable."""
    for c in catch_types:
        c = exc_simple(c)
        if c in ('Throwable', 'Exception'):
            if exc != GENERIC_EXC and exc in ('Error', 'OutOfMemoryError') and c == 'Exception':
                continue
            return True
        if exc == GENERIC_EXC:
            continue
        e = exc
        while e:
            if e == c:
                return True
            e = EXC_PARENT.get(e)
    return False


# Operacoes que lancam no runtime C (j2c_except.c / shims): o resto nunca lanca em C.
THROWING_CALLS = {'parseInt': 'NumberFormatException', 'parseLong': 'NumberFormatException',
                  'parseFloat': 'NumberFormatException', 'parseDouble': 'NumberFormatException',
                  'parseShort': 'NumberFormatException', 'parseByte': 'NumberFormatException',
                  'open': 'FileNotFoundException', 'openFd': 'FileNotFoundException'}
THROWING_NEW = {'FileInputStream': 'FileNotFoundException', 'FileReader': 'FileNotFoundException',
                'RandomAccessFile': 'FileNotFoundException'}
MAY_THROW = set()          # nomes simples de metodos do jogo dos quais uma excecao pode escapar


def _catch_types(t):
    out = []
    for c in (t.catches or []):
        out += list(getattr(c.parameter, 'types', None) or []) or [jt_of_node(getattr(c.parameter, 'type', None)) or 'Throwable']
    return [exc_simple(x) for x in out]


def throw_sites(node, caught=()):
    """Tipos de excecao que podem escapar de `node` (lista; GENERIC_EXC = desconhecido)."""
    out = []
    if node is None:
        return out
    if isinstance(node, (list, tuple)):
        for n in node:
            out += throw_sites(n, caught)
        return out
    if not isinstance(node, javalang.ast.Node):
        return out
    if isinstance(node, (ClassCreator,)) and node.body is not None:
        # classe anonima: o corpo roda em outro contexto; so os argumentos contam
        return throw_sites(node.arguments, caught)
    if isinstance(node, (LambdaExpression, MethodReference)):
        return out
    if isinstance(node, TryStatement):
        cts = _catch_types(node)
        inner = tuple(caught) + tuple(cts)
        out += throw_sites(getattr(node, 'resources', None), inner)
        out += throw_sites(node.block, inner)
        for c in (node.catches or []):
            out += throw_sites(c.block, caught)
        out += throw_sites(getattr(node, 'finally_block', None), caught)
        return out
    here = None
    if isinstance(node, ThrowStatement):
        ex = node.expression
        here = exc_simple(jt_of_node(ex.type)) if isinstance(ex, ClassCreator) else GENERIC_EXC
        if here not in EXC_PARENT and here != GENERIC_EXC:
            here = 'Exception'
    elif isinstance(node, MethodInvocation):
        if node.member in THROWING_CALLS:
            here = THROWING_CALLS[node.member]
        elif node.member in MAY_THROW:
            here = GENERIC_EXC
    elif isinstance(node, ClassCreator):
        b = base_of(jt_of_node(node.type) or '')
        if b in THROWING_NEW:
            here = THROWING_NEW[b]
    if here and not exc_covers(caught, here):
        out.append(here)
    for child in node.children:
        out += throw_sites(child, caught)
    return out


def analyze_throws():
    """Ponto fixo: quais metodos (por nome simples) deixam escapar excecoes no runtime C."""
    MAY_THROW.clear()
    methods = []
    for info in CLS.values():
        for name, cands in info.methods.items():
            for sig in cands:
                if sig['node'].body:
                    methods.append((name, sig['node']))
    changed = True
    while changed:
        changed = False
        for name, node in methods:
            if name not in MAY_THROW and throw_sites(node.body):
                MAY_THROW.add(name)
                changed = True


def try_is_real(t):
    """O try precisa de setjmp? Sim se algo no corpo pode lancar um tipo que ele captura (ou se tem finally)."""
    sites = throw_sites(getattr(t, 'resources', None)) + throw_sites(t.block)
    if not sites:
        return False
    if getattr(t, 'finally_block', None) is not None:
        return True
    cts = _catch_types(t)
    return any(s == GENERIC_EXC or exc_covers(cts, s) for s in sites)


def try_modified_locals(body):
    """Nomes simples atribuidos (=, op=, ++/--) dentro do corpo de try reais de um metodo.
    Pela regra do setjmp (C11 7.13.2.1) so essas variaveis precisam ser volatile; as demais ficam em
    registrador (importante nas funcoes grandes do laco principal, TCBManajer_GameN)."""
    names = set()
    if not body:
        return names
    for n in (body if isinstance(body, list) else [body]):
        if not hasattr(n, 'filter'):
            continue
        for _, t in n.filter(TryStatement):
            if not try_is_real(t):
                continue
            for part in [t.block, getattr(t, 'resources', None)]:
                if not part:
                    continue
                for m in (part if isinstance(part, list) else [part]):
                    if not hasattr(m, 'filter'):
                        continue
                    for _, a in m.filter(Assignment):
                        lhs = a.expressionl
                        if isinstance(lhs, MemberReference) and not lhs.qualifier:
                            names.add(lhs.member)
                    for _, r in m.filter(MemberReference):
                        ops = (getattr(r, 'prefix_operators', None) or []) + (getattr(r, 'postfix_operators', None) or [])
                        if not r.qualifier and any(o in ('++', '--') for o in ops):
                            names.add(r.member)
    return names


def has_real_try(node):
    if node is None:
        return False
    for _, t in node.filter(TryStatement) if hasattr(node, 'filter') else []:
        if try_is_real(t):
            return True
    if isinstance(node, list):
        return any(has_real_try(n) for n in node)
    return False


# ---------------------------------------------------------------- classes anonimas, lambdas e despacho
ANON_KEY = {}            # id(ClassCreator com corpo | LambdaExpression) -> chave C da classe gerada
NODE_KEY = {}            # id(ClassDeclaration) -> chave C (nomes repetidos ganham sufixo)
VIRT_REQ = {}            # (metodo, aridade) -> True: despachante j2c_virt_<m>_<n> pedido
TRAMP_REQ = {}           # (typedef C, metodo, aridade) -> True: trampolim de callback pedido
CALLBACK_SIG = {}        # typedef de ponteiro de funcao da camada -> (retorno, [tipos dos params])
OVERRIDDEN = set()       # (chave da classe, metodo, aridade) sobrescritos em alguma subclasse
# Metodo funcional de cada interface/superclasse externa usada em classes anonimas e lambdas.
EXT_IFACE_METHOD = {
    'Runnable': 'run', 'Thread': 'run', 'TimerTask': 'run', 'Callable': 'call',
    'OnClickListener': 'onClick', 'OnTouchListener': 'onTouch', 'OnKeyListener': 'onKey',
    'OnLongClickListener': 'onLongClick', 'OnItemClickListener': 'onItemClick',
    'OnCompletionListener': 'onCompletion', 'OnPreparedListener': 'onPrepared', 'OnErrorListener': 'onError',
    'OnSeekCompleteListener': 'onSeekComplete', 'OnSeekBarChangeListener': 'onProgressChanged',
    'OnGenericMotionListener': 'onGenericMotion', 'AnimatorUpdateListener': 'onAnimationUpdate',
    'Comparator': 'compare', 'FilenameFilter': 'accept', 'OnFrameAvailableListener': 'onFrameAvailable',
}
# Lambda: (metodo, retorno, tipos dos params) pelo metodo/construtor que a recebe.
LAMBDA_TARGET = {
    'post': ('run', 'void', []), 'postDelayed': ('run', 'void', []), 'runOnUiThread': ('run', 'void', []),
    'execute': ('run', 'void', []), 'submit': ('run', 'void', []), 'Thread': ('run', 'void', []),
    'schedule': ('run', 'void', []), 'scheduleAtFixedRate': ('run', 'void', []), 'runOnUi': ('run', 'void', []),
    'setOnClickListener': ('onClick', 'void', ['View']),
    'setPositiveButton': ('onClick', 'void', ['DialogInterface', 'int']),
    'setNegativeButton': ('onClick', 'void', ['DialogInterface', 'int']),
    'setNeutralButton': ('onClick', 'void', ['DialogInterface', 'int']),
    'setItems': ('onClick', 'void', ['DialogInterface', 'int']),
    'sort': ('compare', 'int', ['Object', 'Object']),
    'setOnCompletionListener': ('onCompletion', 'void', ['MediaPlayer']),
    'setOnPreparedListener': ('onPrepared', 'void', ['MediaPlayer']),
    'setOnErrorListener': ('onError', 'boolean', ['MediaPlayer', 'int', 'int']),
    'setOnTouchListener': ('onTouch', 'boolean', ['View', 'MotionEvent']),
    'setOnKeyListener': ('onKey', 'boolean', ['View', 'int', 'KeyEvent']),
    'setOnItemClickListener': ('onItemClick', 'void', ['AdapterView', 'View', 'int', 'long']),
    'addUpdateListener': ('onAnimationUpdate', 'void', ['ValueAnimator']),
    'forEach': ('accept', 'void', ['Object']), 'removeIf': ('test', 'boolean', ['Object']),
}


def _locals_of(node):
    """Nomes declarados (params, locais, for, catch, params de lambda) dentro de um no -> tipo Java."""
    out = {}
    for q in (getattr(node, 'parameters', None) or []):
        t = getattr(q, 'type', None)
        out[q.name] = (jt_of_node(t) if t is not None else None) or 'Object'
    body = getattr(node, 'body', None)
    for n in (body if isinstance(body, list) else ([body] if body is not None else [])):
        if not hasattr(n, 'filter'):
            continue
        for _, d in n.filter(VariableDeclaration):
            for dd in d.declarators:
                out.setdefault(dd.name, jt_of_node(d.type) or 'Object')
        for _, c in n.filter(CatchClauseParameter):
            out.setdefault(c.name, 'Throwable')
    return out


def _referenced_names(body):
    names = set()
    for n in (body if isinstance(body, list) else [body]):
        if n is None or not hasattr(n, 'filter'):
            continue
        for _, r in n.filter(MemberReference):
            if r.qualifier:
                names.add(r.qualifier.split('.')[0])
            else:
                names.add(r.member)
        for _, mi in n.filter(MethodInvocation):
            if mi.qualifier:
                names.add(mi.qualifier.split('.')[0])
    return names


def _anon_context(path, node):
    """(chave da classe que envolve, contexto estatico?, locais visiveis do(s) metodo(s) que envolvem)."""
    locs, static = {}, False
    for p in reversed(path):
        if p is node or isinstance(p, list):
            continue
        if isinstance(p, (MethodDeclaration, ConstructorDeclaration)):
            for k, v in _locals_of(p).items():
                locs.setdefault(k, v)
            if isinstance(p, MethodDeclaration) and 'static' in (p.modifiers or []):
                static = True
        elif isinstance(p, LambdaExpression):
            for k, v in _locals_of(p).items():
                locs.setdefault(k, v)
        elif isinstance(p, FieldDeclaration) and 'static' in (p.modifiers or []):
            static = True
        elif isinstance(p, (ClassDeclaration, EnumDeclaration)):
            return NODE_KEY.get(id(p)), static, locs
        elif isinstance(p, ClassCreator) and id(p) in ANON_KEY:
            return ANON_KEY[id(p)], static, locs
        elif isinstance(p, LambdaExpression) and id(p) in ANON_KEY:
            return ANON_KEY[id(p)], static, locs
    return None, static, locs


class _Named:
    def __init__(self, name):
        self.name = name


def _register_anon(decl, node, outer_key, static, locs, sup, file):
    """Cria a Info da classe gerada; capturas = locais do metodo que o corpo referencia."""
    own = _locals_of(decl)
    for m in decl.methods:
        own.update(_locals_of(m))
    for f in decl.fields:
        for d in f.declarators:
            own[d.name] = 'field'
    caps = [(n, locs[n]) for n in sorted(_referenced_names(decl.body)) if n in locs and n not in own]
    info = add_class(decl, _Named(outer_key) if outer_key else None, file)
    if static:
        info.inner_nonstatic = False
    info.captures = caps
    info.anon_super = sup
    for n, jt in caps:
        info.fields[n] = (jt, ctype(jt), False, None)
    ANON_KEY[id(node)] = info.key
    return info


def index_anonymous(tree, fp):
    counter = {}
    for path, node in tree.filter(ClassCreator):
        if node.body is None:
            continue
        outer_key, static, locs = _anon_context(path, node)
        base = outer_key or os.path.splitext(os.path.basename(fp))[0]
        counter[base] = counter.get(base, 0) + 1
        key = f'{base}_anon{counter[base]}'
        sup = base_of(jt_of_node(node.type) or 'Object').split('.')[-1]
        ext = node.type if byname(sup) in CLS else None
        decl = ClassDeclaration(name=key, body=node.body, modifiers=set(), annotations=[], documentation=None,
                                type_parameters=None, extends=ext, implements=None)
        _register_anon(decl, node, outer_key, static, locs, sup, fp)
    for path, node in tree.filter(LambdaExpression):
        outer_key, static, locs = _anon_context(path, node)
        parent = next((p for p in reversed(path) if isinstance(p, (MethodInvocation, ClassCreator))), None)
        hint = (parent.member if isinstance(parent, MethodInvocation) else
                base_of(jt_of_node(parent.type) or '').split('.')[-1] if parent is not None else '')
        nparams = len(node.parameters or [])
        mname, rt, ptypes = LAMBDA_TARGET.get(hint, (None, None, None))
        if mname is None or len(ptypes) != nparams:
            mname, rt, ptypes = {0: ('run', 'void', []), 1: ('accept', 'void', ['Object']),
                                 2: ('compare', 'int', ['Object', 'Object'])}.get(nparams, ('apply', 'Object', ['Object'] * nparams))
        params = []
        for i, q in enumerate(node.parameters or []):
            qt = getattr(q, 'type', None) or ReferenceType(name=ptypes[i] if i < len(ptypes) else 'Object', dimensions=[])
            params.append(FormalParameter(name=q.name, type=qt, modifiers=set(), annotations=[], varargs=False))
        body = node.body
        if not isinstance(body, list):
            body = [StatementExpression(expression=body)] if rt == 'void' else [ReturnStatement(expression=body)]
        rtype = None if rt == 'void' else (BasicType(name=rt, dimensions=[]) if rt in PRIM else ReferenceType(name=rt, dimensions=[]))
        meth = MethodDeclaration(name=mname, parameters=params, return_type=rtype, body=body, modifiers={'public'},
                                 annotations=[], documentation=None, type_parameters=None, throws=None)
        base = outer_key or os.path.splitext(os.path.basename(fp))[0]
        counter[base] = counter.get(base, 0) + 1
        key = f'{base}_lambda{counter[base]}'
        decl = ClassDeclaration(name=key, body=[meth], modifiers=set(), annotations=[], documentation=None,
                                type_parameters=None, extends=None, implements=None)
        _register_anon(decl, node, outer_key, static, locs, {'run': 'Runnable', 'compare': 'Comparator'}.get(mname), fp)


def compute_overrides():
    OVERRIDDEN.clear()
    for info in CLS.values():
        mine = {(m, len(s['p'])) for m, cands in info.methods.items() for s in cands if not s['static']}
        anc = info.extends
        seen = set()
        while anc and anc in CLS and anc not in seen:
            seen.add(anc)
            for m, n in mine:
                if any(len(s['p']) == n and not s['static'] for s in CLS[anc].methods.get(m, [])):
                    OVERRIDDEN.add((anc, m, n))
            anc = CLS[anc].extends


def implementers(m, n, ptypes=None):
    """Classes (concretas) com metodo de instancia m/n proprio ou herdado: [(info, owner, sig)].
    Com ptypes, so a sobrecarga com esses tipos de parametro (Init(gw, String, int, int) x Init(gw, byte[], int, int))."""
    out = []
    for info in CLS.values():
        owner, cands = info.find_method(m)
        if not cands:
            continue
        sigs = [s for s in cands if not s['static'] and len(s['p']) == n]
        if ptypes is not None:
            sigs = [s for s in sigs if list(s['p']) == list(ptypes)]
        if sigs:
            out.append((info, owner, sigs[0], cands))
    return out


def same_arity_overloaded(m, n):
    """True se alguma classe tem duas sobrecargas de instancia de m com n parametros de tipos diferentes."""
    for info in CLS.values():
        _, cands = info.find_method(m)
        ps = {tuple(s['p']) for s in (cands or []) if not s['static'] and len(s['p']) == n}
        if len(ps) > 1:
            return True
    return False


def virt_name(key):
    m, n = key[0], key[1]
    if len(key) == 2:
        return f'j2c_virt_{c_ident(m)}_{n}'
    suf = '_'.join(re.sub(r'\W', '', t.split('.')[-1].replace('[]', 'Arr')) for t in key[2])
    return f'j2c_virt_{c_ident(m)}_{n}_{suf}'


def virt_call(m, n, recv, codes, ptypes=None):
    # despachante por aridade junta sobrecargas: GameData.Init(gw, String, ..) caia em Init(gw, byte[], ..) (nome do pac lido como
    # bytes -> crash no versus 2v2 ao pre-carregar o reserva). Com a sobrecarga conhecida, usa um despachante por tipos.
    key = (m, n, tuple(ptypes)) if ptypes is not None and same_arity_overloaded(m, n) else (m, n)
    VIRT_REQ[key] = True
    impls = [x for x in implementers(m, n, key[2] if len(key) == 3 else None) if not x[0].abstract]
    rt = impls[0][2]['rt'] if impls else 'long'
    return f'{virt_name(key)}((void *)({recv}){", " if codes else ""}{", ".join(codes)})', rt


def callback_method_for(typedef, cmeth, jtype):
    """Nome do metodo Java que um callback C chama: interface do objeto, nome do setter, padrao."""
    k = len(CALLBACK_SIG.get(typedef, ('', ['']))[1]) - 1
    b = base_of(jtype or '').split('.')[-1]
    info = CLS.get(byname(b, b))
    if info is not None:
        sup = getattr(info, 'anon_super', None)
        if sup in EXT_IFACE_METHOD:
            return EXT_IFACE_METHOD[sup], k
        cands = [m for m, ss in info.methods.items() if any(len(s['p']) == k and not s['static'] for s in ss)]
        if len(cands) == 1:
            return cands[0], k
    if b in EXT_IFACE_METHOD:
        return EXT_IFACE_METHOD[b], k
    mm = re.match(r'setOn(\w+)Listener', cmeth or '')
    if mm:
        return 'on' + mm.group(1), k
    return {'Task': 'run', 'Runnable': 'run', 'OnClickCb': 'onClick', 'DialogClickCb': 'onClick'}.get(typedef, 'run'), k


# ---------------------------------------------------------------- contexto
class Ctx:
    def __init__(self, info, static_ctx=False):
        self.info = info
        self.cls = info.key
        self.static_ctx = static_ctx
        self.scopes = [{}]
        self.todo = []
        self.review = 0
        self.labels = []
        self.uid = 0
        self.pending_uid = None
        self.active_resources = []
        self.return_type = 'void'
        # try/catch real: quadros abertos (para return/break/continue desempilharem e rodarem finally)
        self.try_stack = []        # dicts: frame (nome C ou None), fin (bloco finally ou None), bdepth, cdepth
        self.break_depth = 0       # lacos + switch abertos
        self.cont_depth = 0        # lacos abertos
        self.label_depth = {}      # uid do rotulo -> break_depth no ponto do rotulo
        self.volatile_locals = False
        self.volatile_names = None   # None = todas (quando ligado); set = so estas

    def push(self):
        self.scopes.append({})

    def pop(self):
        self.scopes.pop()

    def declare(self, n, t):
        self.scopes[-1][n] = t

    def is_local(self, n):
        return any(n in s for s in self.scopes)

    def lookup(self, n):
        for s in reversed(self.scopes):
            if n in s:
                return s[n]
        return None

    def new_uid(self):
        self.uid += 1
        return self.uid

    def find_label(self, n):
        for lb, uid in reversed(self.labels):
            if lb == n:
                return uid
        return None


def t_todo(ctx, why, text=''):
    ctx.todo.append(why)
    return todo(why, text)


# ---------------------------------------------------------------- expressoes
def expr(e, ctx):
    return expr_ct(e, ctx)[0]


def expr_ct(e, ctx):
    """Traduz uma expressao e aplica operadores prefixados/posfixados do AST."""
    if e is None:
        return '', None
    code, typ = _expr_ct(e, ctx)
    return apply_java_operators(e, code, typ, ctx)


def apply_java_operators(node, code, typ, ctx):
    """javalang guarda unarios em prefix_operators/postfix_operators do proprio no."""
    for op in getattr(node, 'postfix_operators', []) or []:
        if op in ('++', '--'):
            code = f'({code}{op})'
        else:
            code = t_todo(ctx, f'operador posfixado {op}')
    # Os operadores prefixados sao aplicados de dentro para fora: -~x -> -(~x).
    for op in reversed(getattr(node, 'prefix_operators', []) or []):
        if op in ('!', '+', '-', '~', '++', '--'):
            code = f'({op}{code})'
            if op == '!':
                typ = 'boolean'
        else:
            code = t_todo(ctx, f'operador prefixado {op}')
    return code, typ


def java_char_literal(v):
    """'x' do Java -> C. Caracteres nao-ASCII e \\uXXXX viram numero: em C, 'ꀀ' ou '\\ua000'
    sao constantes multi-caractere (bytes UTF-8), com valor errado (ex.: 0xEA8080 em vez de 0xA000)."""
    body = v[1:-1]
    m = re.fullmatch(r'\\u+([0-9a-fA-F]{4})', body)
    if m:
        cp = int(m.group(1), 16)
        return f"'{chr(cp)}'" if cp < 0x80 and chr(cp).isalnum() else hex(cp)
    if len(body) == 1 and ord(body) > 0x7F:
        return hex(ord(body))
    return v


def _expr_ct(e, ctx):
    if isinstance(e, ReferenceType):
        name = getattr(e, 'name', None) or 'Object'
        return (f'{name}_CLSID' if name in CLS else '0'), 'int'
    if isinstance(e, SuperConstructorInvocation):
        return '0', 'int'
    if isinstance(e, Literal):
        v = e.value
        if v in ('true', 'false'):
            return v, 'boolean'
        if v == 'null':
            return 'NULL', 'null'
        if v.startswith('"'):
            # "abc".getBytes(...) / "abc".length() etc.: aplica os seletores sobre o literal.
            if getattr(e, 'selectors', None):
                return chain(v, 'String', e.selectors, ctx)
            return v, 'String'
        if v.startswith("'"):
            return java_char_literal(v), 'char'
        if v.lower().startswith('0x'):
            return v.rstrip('lL'), 'int'
        if v.lower().endswith('l'):
            return v[:-1] + 'LL', 'long'
        if v.lower().endswith('f'):
            body = v[:-1]
            if '.' not in body and 'e' not in body.lower():
                body += '.0'
            return body + 'f', 'float'
        if v.lower().endswith('d'):
            body = v[:-1]
            if '.' not in body and 'e' not in body.lower():
                body += '.0'
            return body, 'double'
        if '.' in v or 'e' in v.lower():
            return v, 'double'
        return v, 'int'
    if isinstance(e, This):
        qualifier = getattr(e, 'qualifier', None)
        if qualifier:
            outer_name = qualifier.split('.')[-1]
            outer_key = byname(outer_name, outer_name)
            info = CLS.get(ctx.cls)
            # Outer.this.campo / Outer.this.metodo(...): os seletores precisam ser aplicados
            # sobre o ponteiro da instancia externa. Antes eram descartados e
            # `SoundEffect.this.audio_status[i] == 1` virava `self->j2c_outer == 1`.
            if info and info.inner_nonstatic and info.outer_key == outer_key:
                return chain('self->j2c_outer', outer_key, e.selectors, ctx)
            # `Cls.this` dentro da propria Cls equivale a `this`.
            if outer_key == ctx.cls and not ctx.static_ctx:
                return chain('self', ctx.cls, e.selectors, ctx)
        if ctx.static_ctx:
            return t_todo(ctx, 'this em metodo estatico'), None
        code, typ = chain('self', ctx.cls, e.selectors, ctx)
        return code, typ
    if isinstance(e, MemberReference):
        code, t = member_ct(e, ctx)
        code, t = chain(code, t, e.selectors, ctx)
        return code, t
    if isinstance(e, MethodInvocation):
        code, t = call_ct(e, ctx)
        return chain(code, t, e.selectors, ctx)
    if isinstance(e, SuperMethodInvocation):
        return super_call(e, ctx)
    if isinstance(e, SuperMemberReference):
        base = CLS[ctx.cls].extends
        if not base:
            return t_todo(ctx, 'super sem base'), None
        b, f = CLS[base].find_field(e.member)
        return f'self->{c_ident(e.member)}', (f[0] if f else None)
    if isinstance(e, Assignment):
        lc, lt = expr_ct(e.expressionl, ctx)
        rc, rt = expr_ct(e.value, ctx)
        lhs = e.expressionl
        # Destino que sobrevive ao quadro (campo, static, elemento de array): a String sai da arena.
        durable = not (isinstance(lhs, MemberReference) and not lhs.qualifier and ctx.is_local(lhs.member)
                       and not (getattr(lhs, 'selectors', None)))
        if e.type == '=' and isinstance(e.value, ArrayInitializer):
            return f'({lc} = {array_literal(e.value, lt, ctx)})', lt
        if e.type == '+=' and lt == 'String':
            val = f'J2C_concat({lc}, {str_arg(rc, rt)})'
            return f'({lc} = {keep_str(val, "String") if durable else val})', 'String'
        if e.type == '=' and lt == 'String' and durable:
            rc = keep_str(rc, rt or 'String')
        if lt in PRIM and lt != 'boolean' and (rt in BOX_PRIM or rt == 'Object'):
            rc = f'(({ctype(lt)})({list_unbox(PRIM_BOX[lt], rc)}))'      # auto-unboxing na atribuicao
        return f'({lc} {e.type} {rc})', lt
    if isinstance(e, BinaryOperation):
        return binop(e, ctx)
    if isinstance(e, TernaryExpression):
        c, ct = expr_ct(e.condition, ctx)
        a, at = expr_ct(e.if_true, ctx)
        b, bt = expr_ct(e.if_false, ctx)
        return f'({c} ? {a} : {b})', (at if at and at != 'null' else bt)
    if isinstance(e, Cast):
        t = jt_of_node(e.type)
        # javalang confunde `(variavel) + "texto"` com um cast se o nome local
        # também parece um tipo Java; recupere esse caso semântico conhecido.
        if (t and ctx.is_local(t) and isinstance(e.expression, Literal)
                and e.expression.value.startswith('"')
                and '+' in (getattr(e.expression, 'prefix_operators', None) or [])):
            return f'J2C_concat({str_arg(c_ident(t), ctx.lookup(t))}, {e.expression.value})', 'String'
        note_type(t)
        ic, it_ = expr_ct(e.expression, ctx)
        # (float) objeto / (int) Integer: desembrulha o valor boxed (antes era um cast de ponteiro para numero)
        if t in PRIM and t != 'boolean' and (it_ in BOXES or it_ == 'Object'):
            box = {'int': 'Integer', 'short': 'Short', 'byte': 'Byte', 'char': 'Character', 'long': 'Long',
                   'float': 'Float', 'double': 'Double'}.get(t)
            code = f'(({ctype(t)})({list_unbox(box, ic)}))'
        else:
            code = f'(({ctype(t)})({ic}))'
        # `((Integer) o).intValue()`, `((Foo) o).campo`: os seletores depois do cast eram descartados e sobrava so o
        # ponteiro (ex.: FormCache passava o endereco do Integer como numero do slot -> crash do versus 2v2+).
        if getattr(e, 'selectors', None):
            return chain(code, t, e.selectors, ctx)
        return code, t
    if isinstance(e, ArrayCreator):
        return array_creator(e, ctx)
    if isinstance(e, ClassCreator):
        code, t = class_creator(e, ctx)
        # `new File(dir, nome).exists()`: os seletores eram descartados e a condicao virava
        # `!File_new2(...)` (sempre falsa) -> nenhum arquivo de Extra/ era copiado (ball.png...).
        if getattr(e, 'selectors', None):
            return chain(code, t, e.selectors, ctx)
        return code, t
    if isinstance(e, ArrayInitializer):
        return array_literal(e, None, ctx), None
    if isinstance(e, ClassReference):
        t = jt_of_node(e.type)
        return '0', t
    if isinstance(e, LambdaExpression):
        return anon_new(e, ctx, None)
    if isinstance(e, MethodReference):
        return t_todo(ctx, 'referencia de metodo (Classe::metodo)'), None
    if isinstance(e, ExplicitConstructorInvocation):
        return t_todo(ctx, 'this(...)'), None
    if isinstance(e, StatementExpression):
        return expr_ct(e.expression, ctx)
    if isinstance(e, MemberReference):
        return member_ct(e, ctx)
    return t_todo(ctx, f'expr {type(e).__name__}'), None


def binop(e, ctx):
    lc, lt = expr_ct(e.operandl, ctx)
    rc, rt = expr_ct(e.operandr, ctx)
    op = e.operator
    if op == 'instanceof':
        if getattr(getattr(e.operandr, 'type', e.operandr), 'name', None) == 'Element' or getattr(e.operandr, 'name', None) == 'Element':
            return f'Element_isElement((const void *)({lc}))', 'boolean'
        return f'J2C_isinst((const void *)({lc}), (int32_t)({rc}))', 'boolean'
    if op == '+':
        if lt == 'String' or rt == 'String':
            return f'J2C_concat({str_arg(lc, lt)}, {str_arg(rc, rt)})', 'String'
        if lt == 'String':
            return f'J2C_concat({lc}, {str_arg(rc, rt)})', 'String'
        if rt == 'String':
            return f'J2C_concat({str_arg(lc, lt)}, {rc})', 'String'
    if op == '>>>':
        return f'((uint32_t)(intptr_t)({lc}) >> ({rc}))', 'int'
    if op == '%' and (lt in ('float', 'double') or rt in ('float', 'double')):
        fn = 'fmodf' if lt == 'float' and rt == 'float' else 'fmod'
        return f'{fn}({lc}, {rc})', ('float' if fn == 'fmodf' else 'double')
    # Auto-unboxing do Java: Float a - float b -> J2C_unboxf(a) - b
    if op in ('+', '-', '*', '/', '%', '<', '>', '<=', '>=') and (lt in BOX_PRIM or rt in BOX_PRIM):
        if lt in BOX_PRIM:
            lc, lt = list_unbox(lt, lc), BOX_PRIM[lt]
        if rt in BOX_PRIM:
            rc, rt = list_unbox(rt, rc), BOX_PRIM[rt]
        return binop_typed(lc, lt, rc, rt, op)
    unknown_numeric = {None, 'Object', 'void*'} | BOXES
    if op in ('&', '|', '^', '<<', '>>') and (lt in unknown_numeric or rt in unknown_numeric):
        return f'((intptr_t)({lc}) {op} (intptr_t)({rc}))', 'long'
    if op in ('/', '*', '-') and (lt in unknown_numeric or rt in unknown_numeric):
        # Com um lado sabidamente float/double, a conta e de ponto flutuante: converter os dois
        # lados para intptr_t truncava (ex.: atan2(...)*180/Math.PI virava divisao inteira).
        if lt in ('float', 'double') or rt in ('float', 'double'):
            ft = 'double' if 'double' in (lt, rt) else 'float'
            return f'({lc} {op} {rc})', ft
        return f'((intptr_t)({lc}) {op} (intptr_t)({rc}))', 'long'
    rt2 = lt
    if op in ('==', '!=', '<', '>', '<=', '>='):
        rt2 = 'boolean'
    elif op in ('&&', '||'):
        rt2 = 'boolean'
    elif op in ('+', '-', '*', '/', '%'):
        # Promocao numerica binaria do Java (JLS 5.6.2).
        for wide in ('double', 'float', 'long'):
            if wide in (lt, rt):
                rt2 = wide
                break
        else:
            if lt in ('byte', 'short', 'char') and rt in ('byte', 'short', 'char', 'int'):
                rt2 = 'int'
    return f'({lc} {op} {rc})', rt2


def binop_typed(lc, lt, rc, rt, op):
    if op in ('==', '!=', '<', '>', '<=', '>='):
        return f'({lc} {op} {rc})', 'boolean'
    if op == '%' and (lt in ('float', 'double') or rt in ('float', 'double')):
        return f'fmod({lc}, {rc})', 'double'
    for wide in ('double', 'float', 'long'):
        if wide in (lt, rt):
            return f'({lc} {op} {rc})', wide
    return f'({lc} {op} {rc})', 'int'


def str_arg(code, t):
    """Converte um valor para String dentro de uma concatenacao."""
    if t == 'String':
        return code
    if t in ('int', 'short', 'byte', None):
        return f'Str_valueOfI((int32_t)({code}))'
    if t == 'long':
        return f'Str_valueOfL((int64_t)({code}))'
    if t in ('float',):
        return f'Str_valueOfF((float)({code}))'
    if t == 'double':
        return f'Str_valueOfD((double)({code}))'
    if t == 'boolean':
        return f'Str_valueOfB((bool)({code}))'
    if t == 'char':
        return f'Str_valueOfC((int)({code}))'
    if t and exc_simple(t) in EXC_PARENT and t not in CLS:
        return f'J2C_ex_toString({code})'           # "erro: " + e
    return f'((const char *)({code}))'


def array_creator(e, ctx):
    t = jt_of_node(e.type) or 'Object'
    # javalang stores the dimensions of `new T[...]` on ArrayCreator, not on
    # the nested type node.  Keep the array type so callers can infer length
    # and, importantly, always return the (code, type) pair expected by
    # expr_ct().
    t += '[]' * len(e.dimensions or [])
    if e.initializer is not None:
        return array_literal(e.initializer, t, ctx), t
    dims = e.dimensions or []
    elem_t = t[:-2] if t.endswith('[]') else t
    c = ctype(elem_t)
    n = expr(dims[0], ctx) if dims else '0'
    if len(dims) > 1:
        m = expr(dims[1], ctx) or '0'
        return f'J2C_NEWARR2({c}, {n}, {m})', t
    return f'J2C_NEWARR({c}, {n})', t


def array_literal(init, t, ctx):
    # ctype(String[]) is `const char * *`; stripping every ` *` incorrectly
    # turns the element type into `const char`.  Remove exactly one array
    # dimension first, preserving the pointer that represents Java String.
    elem_t = (t[:-2] if t and t.endswith('[]') else (t or 'Object'))
    elem_c = ctype(elem_t)
    vals = [array_literal(v, elem_t, ctx) if isinstance(v, ArrayInitializer) else keep_str(expr(v, ctx), elem_t)
            for v in (init.initializers or [])]
    return f'J2C_ARRLIT({elem_c}, {len(vals)}, {", ".join(vals) if vals else "0"})'


def anon_new(e, ctx, jtype):
    """Instancia a classe gerada para `new X() {...}` ou lambda: Chave_new(externa?, capturas...)."""
    key = ANON_KEY.get(id(e))
    if not key or key not in CLS:
        return t_todo(ctx, 'classe anonima nao indexada', base_of(jtype or 'lambda')), jtype
    info = CLS[key]
    args = []
    if info.inner_nonstatic and info.outer_key:
        if ctx.static_ctx:
            return t_todo(ctx, 'classe anonima em contexto estatico', key), key
        if ctx.cls == info.outer_key:
            args.append('self')
        elif CLS.get(ctx.cls) and CLS[ctx.cls].inner_nonstatic and CLS[ctx.cls].outer_key == info.outer_key:
            args.append('self->j2c_outer')
        else:
            args.append('self')
    for n, jt in info.captures:
        code, _t = name_ct(n, ctx)
        args.append(code)
    code = f'{key}_new({", ".join(args)})'
    # Superclasse externa com objeto proprio na camada: Thread/TimerTask anonimos viram o objeto da camada
    # com o metodo run() da classe gerada como Task.
    if info.anon_super == 'Thread' and 'Thread_new' in BYCNAME:
        TRAMP_REQ[('Task', 'run', 0)] = True
        VIRT_REQ[('run', 0)] = True
        return f'Thread_new((Task)j2c_tramp_Task_run_0, {code})', 'Thread'
    return code, key


def class_creator(e, ctx):
    t = jt_of_node(e.type) or 'Object'
    if t == 'AlertDialog.Builder':
        # The PSP API expects UiRoot*, unavailable from Java Context in the
        # source-only port; NULL keeps the type and call ABI valid.
        return 'AlertDialogBuilder_new(NULL)', t
    if t in ('Notification.Builder', 'AudioAttributes.Builder'):
        return t_todo(ctx, 'builder Android externo', t), t
    key = byname(base_of(t), base_of(t))
    if e.body is None and exc_simple(base_of(t)) in EXC_PARENT and key not in CLS:
        # new IOException(msg[, causa]) -> objeto de excecao do runtime (j2c_except.h)
        conv = [expr_ct(a, ctx) for a in (e.arguments or [])]
        msg = 'NULL'
        if conv:
            c0, t0 = conv[0]
            msg = f'J2C_ex_toString({c0})' if t0 == 'Throwable' else (str_arg(c0, t0) if t0 else 'NULL')
        return f'J2C_ex_new({exc_id(base_of(t))}, (const char *)({msg}))', 'Throwable'
    if e.body is not None:
        return anon_new(e, ctx, t)
    if base_of(t) == 'Message' and key not in CLS:
        return 'Message_newJ()', 'Message'          # Message do Java e objeto; a camada usa valor
    converted = [expr_ct(a, ctx) for a in (e.arguments or [])]
    codes = [code for code, _ in converted]
    types = [typ for _, typ in converted]
    if base_of(t) == 'String' and e.body is None:
        # new String(...): bytes/chars -> C string (UTF-8). O charset e ignorado.
        t0 = types[0] if types else None
        if not codes:
            return '""', 'String'
        if t0 == 'byte[]' and (len(codes) in (2, 4)) and types[-1] == 'String':
            # new String(bytes, charset) / new String(bytes, off, len, charset): Shift_JIS e convertido
            if len(codes) == 2:
                return f'J2C_strFromBytesCS({codes[0]}, 0, 0x7FFFFFFF, {codes[1]})', 'String'
            return f'J2C_strFromBytesCS({codes[0]}, {codes[1]}, {codes[2]}, {codes[3]})', 'String'
        if t0 in ('byte[]', 'char[]'):
            fn_range = 'Str_fromBytesRange' if t0 == 'byte[]' else 'Str_fromCharArr'
            if len(codes) >= 3 and types[1] == 'int':
                return f'{fn_range}({codes[0]}, {codes[1]}, {codes[2]})', 'String'
            if t0 == 'byte[]':
                return f'Str_fromBytes({codes[0]})', 'String'
            return f'Str_fromCharArr({codes[0]}, 0, (int32_t)J2C_ALEN({codes[0]}))', 'String'
        if t0 == 'String' and len(codes) == 1:
            return f'Str_dup({codes[0]})', 'String'
    java_codes = list(codes)
    if key in CLS:
        info = CLS[key]
        if info.inner_nonstatic:
            current = CLS.get(ctx.cls)
            if ctx.cls == info.outer_key:
                outer_expr = 'self'
            elif current and current.inner_nonstatic and current.outer_key == info.outer_key:
                outer_expr = 'self->j2c_outer'
            else:
                return t_todo(ctx, 'instancia externa indisponivel', info.outer_key), t
            codes = [outer_expr] + codes
        if not info.ctors:
            return f'{key}_new({", ".join(codes)})', t
        if len(info.ctors) == 1:
            return f'{key}_new({", ".join(codes)})', t
        k = pick_ctor(info, java_codes)
        return f'{key}_new__{k}({", ".join(codes)})', t
    # As coleções Java são tipos de runtime, não classes externas.  Sem este
    # caso `new ArrayList<>()` acabava em J2C_TODO (int64_t), o que além de não
    # funcionar gerava atribuições inválidas para ponteiros no psp-gcc.
    container = CONTAINERS.get(base_of(t))
    if container == 'J2CList':
        return (f'J2CList_newCap({codes[0]})' if len(codes) == 1
                else 'J2CList_new()'), t
    if container == 'J2CMap':
        return 'J2CMap_new()', t
    if container == 'J2CSB':
        a0 = re.sub(r'\s', '', java_codes[0]) if java_codes else ''
        # new StringBuilder("texto"): o texto inicial nao pode se perder (new StringBuilder(64) e so capacidade)
        if a0.startswith('"'):
            return f'J2CSB_append(J2CSB_new(), {codes[0]})', t
        return 'J2CSB_new()', t
    if base_of(t) == 'RectF' and len(codes) in (0, 4):
        return ('RectF_newv(%s)' % ', '.join(codes) if codes else 'RectF_newv(0, 0, 0, 0)'), 'RectF'
    if base_of(t).split('.')[-1] == 'LayoutParams' and len(codes) in (2, 3):
        # new LayoutParams(w, h[, gravity | weight]) -> LayoutParams* no heap (android_ui.h)
        third = types[2] if len(types) > 2 else None
        fn = 'LayoutParams_newA' if len(codes) == 2 else ('LayoutParams_newW' if third in ('float', 'double', 'Float', 'Double') or codes[2].endswith(('f', 'F')) else 'LayoutParams_newG')
        return f'{fn}({", ".join(codes)})', 'LayoutParams'
    c = ext_new(base_of(t))
    if c:
        defaults = {'AccelerateInterpolator': '1.0f', 'DecelerateInterpolator': '1.0f',
                    'OvershootInterpolator': '2.0f', 'Paint': '0'}
        if not codes and base_of(t) in defaults:
            return f'{c["cname"]}({defaults[base_of(t)]})', t
        return ext_call(c, None, codes, True, base_of(t), 'new', types=types), t
    return t_todo(ctx, 'new de classe externa', base_of(t)), t


def pick_ctor(info, codes):
    n = len(codes)
    for i, c in enumerate(info.ctors):
        if len(c['p']) == n:
            return i
    return 0


def member_ct(e, ctx):
    name, q = e.member, e.qualifier
    if not q:
        if ctx.is_local(name):
            return c_ident(name), ctx.lookup(name)
        owner, f = CLS[ctx.cls].find_field(name)
        if f:
            if f[2]:
                return f'{owner.key}_{name}', f[0]
            if ctx.static_ctx:
                return t_todo(ctx, 'campo de instancia em estatico', name), f[0]
            return f'self->{c_ident(name)}', f[0]
        outer = enclosing_field(name, ctx)
        if outer:
            return outer
        return t_todo(ctx, 'campo desconhecido', name), None
    parts = q.split('.')
    # Nome totalmente qualificado (android.view.KeyEvent.KEYCODE_BUTTON_A, java.lang.Math.PI): descarta
    # os segmentos de pacote (minusculos) ate a primeira classe, se o 1o segmento nao for variavel/campo.
    if len(parts) > 1 and parts[0][:1].islower() and not ctx.is_local(parts[0]) \
            and not CLS[ctx.cls].find_field(parts[0])[1] and not enclosing_field(parts[0], ctx):
        k = next((i for i, p in enumerate(parts) if p[:1].isupper()), None)
        if k is not None:
            parts = parts[k:]
    code, t = name_ct(parts[0], ctx)
    for p in parts[1:]:
        code, t = field_ct(code, t, p, ctx)
    return field_ct(code, t, name, ctx)


def name_ct(n, ctx):
    if n == 'this':
        return ('self', ctx.cls) if not ctx.static_ctx else (t_todo(ctx, 'this em estatico'), None)
    if ctx.is_local(n):
        return c_ident(n), ctx.lookup(n)
    owner, f = CLS[ctx.cls].find_field(n)
    if f:
        if f[2]:
            return f'{owner.key}_{n}', f[0]
        if ctx.static_ctx:
            return t_todo(ctx, 'campo de instancia em estatico', n), f[0]
        return f'self->{c_ident(n)}', f[0]
    outer = enclosing_field(n, ctx)
    if outer:
        return outer
    if n in BYNAME:
        return n, ('class', byname(n))
    if n in BOXES:
        return n, ('class', n)
    if n in EXTTYPES or any(k[0] == n for k in EXT):
        return n, ('class', n)
    if n in CONST_CLASSES:              # AudioFormat, Math, Paint... (so constantes na camada)
        return n, ('class', n)
    return t_todo(ctx, 'nome desconhecido', n), None


def enclosing_field(name, ctx):
    """Campo de uma classe externa, em qualquer nivel (anonima dentro de anonima dentro da classe)."""
    info = CLS.get(ctx.cls)
    recv = 'self'
    for _ in range(8):
        if not info or not info.outer_key or info.outer_key not in CLS:
            return None
        nxt = f'{recv}->j2c_outer' if (info.inner_nonstatic and recv is not None) else None
        owner, f = CLS[info.outer_key].find_field(name)
        if f:
            if f[2]:
                return f'{owner.key}_{name}', f[0]
            if ctx.static_ctx or nxt is None:
                return None
            return f'{nxt}->{c_ident(name)}', f[0]
        info = CLS[info.outer_key]
        recv = nxt
    return None


def field_ct(code, t, name, ctx):
    if isinstance(t, tuple) and t[0] == 'class':
        cls = t[1]
        constants = {
            'GL_TEXTURE_2D': 0x0DE1, 'GL_BLEND': 0x0BE2, 'GL_SCISSOR_TEST': 0x0C11,
            'GL_DEPTH_TEST': 0x0B71, 'GL_CULL_FACE': 0x0B44, 'GL_LIGHTING': 0x0B50,
            'GL_LIGHT0': 0x4000, 'GL_ALPHA_TEST': 0x0BC0, 'GL_FOG': 0x0B60,
            'GL_DITHER': 0x0BD0, 'GL_STENCIL_TEST': 0x0B90, 'GL_POLYGON_OFFSET_FILL': 0x8037,
            'GL_SAMPLE_ALPHA_TO_COVERAGE': 0x809E, 'GL_SAMPLE_COVERAGE': 0x80A0,
            'GL_AMBIENT': 0x1200, 'GL_DIFFUSE': 0x1201, 'GL_SPECULAR': 0x1202, 'GL_SHININESS': 0x1601,
            'GL_POSITION': 0x1203, 'GL_EMISSION': 0x1600, 'GL_AMBIENT_AND_DIFFUSE': 0x1602,
            'GL_LIGHT_MODEL_AMBIENT': 0x0B53, 'GL_MODELVIEW': 0x1700, 'GL_PROJECTION': 0x1701,
            'GL_TRIANGLES': 0x0004, 'GL_FLOAT': 0x1406, 'GL_UNSIGNED_SHORT': 0x1403,
            'GL_VERTEX_ARRAY': 0x8074, 'GL_NORMAL_ARRAY': 0x8075, 'GL_COLOR_ARRAY': 0x8076,
            'GL_TEXTURE_COORD_ARRAY': 0x8078, 'GL_FIXED': 0x140C, 'GL_LINEAR': 0x2601,
            'GL_NEAREST': 0x2600, 'GL_ALWAYS': 0x0207, 'GL_NO_ERROR': 0,
            'GL_ZERO': 0, 'GL_ONE': 1, 'GL_SRC_COLOR': 0x0300, 'GL_ONE_MINUS_SRC_COLOR': 0x0301,
            'GL_SRC_ALPHA': 0x0302, 'GL_ONE_MINUS_SRC_ALPHA': 0x0303, 'GL_DST_ALPHA': 0x0304,
            'GL_ONE_MINUS_DST_ALPHA': 0x0305, 'GL_DST_COLOR': 0x0306, 'GL_ONE_MINUS_DST_COLOR': 0x0307,
            'GL_SHORT': 0x1402, 'GL_UNSIGNED_BYTE': 0x1401, 'GL_TRIANGLE_STRIP': 0x0005, 'GL_TRIANGLE_FAN': 0x0006,
            'GL_COLOR_BUFFER_BIT': 0x4000, 'GL_DEPTH_BUFFER_BIT': 0x0100, 'GL_SMOOTH': 0x1D01, 'GL_FLAT': 0x1D00,
            'GL_TEXTURE_MIN_FILTER': 0x2801, 'GL_TEXTURE_MAG_FILTER': 0x2800, 'GL_TEXTURE_WRAP_S': 0x2802,
            'GL_TEXTURE_WRAP_T': 0x2803, 'GL_CLAMP_TO_EDGE': 0x812F, 'GL_REPEAT': 0x2901, 'GL_RGBA': 0x1908,
        }
        if cls == 'GL10' and name in constants:
            return str(constants[name]), 'int'
        android_constants = {
            ('LinearLayout', 'HORIZONTAL'): 0, ('LinearLayout', 'VERTICAL'): 1,
            ('View', 'VISIBLE'): 0, ('View', 'INVISIBLE'): 4, ('View', 'GONE'): 8,
            ('Toast', 'LENGTH_SHORT'): 0, ('Toast', 'LENGTH_LONG'): 1,
            ('Base64', 'DEFAULT'): 0, ('Color', 'TRANSPARENT'): 0x00000000,
            ('Color', 'BLACK'): 0xFF000000, ('Color', 'WHITE'): 0xFFFFFFFF,
            ('Color', 'RED'): 0xFFFF0000, ('Color', 'GREEN'): 0xFF00FF00,
            ('Color', 'YELLOW'): 0xFFFFFF00, ('TypedValue', 'COMPLEX_UNIT_DIP'): 1,
            ('TypedValue', 'COMPLEX_UNIT_SP'): 2,
            ('MotionEvent', 'ACTION_DOWN'): 0, ('MotionEvent', 'ACTION_UP'): 1,
            ('MotionEvent', 'ACTION_MOVE'): 2, ('MotionEvent', 'ACTION_CANCEL'): 3,
            ('MotionEvent', 'AXIS_X'): 0, ('MotionEvent', 'AXIS_Y'): 1,
            ('MotionEvent', 'AXIS_Z'): 11, ('MotionEvent', 'AXIS_RZ'): 14,
            ('MotionEvent', 'AXIS_HAT_X'): 15, ('MotionEvent', 'AXIS_HAT_Y'): 16,
            ('InputDevice', 'SOURCE_JOYSTICK'): 0x01000010,
            ('Build_VERSION', 'SDK_INT'): 30, ('VERSION', 'SDK_INT'): 30,
            ('WindowManager_LayoutParams', 'FLAG_NOT_TOUCHABLE'): 16,
            ('WindowManager_LayoutParams', 'FLAG_NOT_FOCUSABLE'): 8,
            ('WindowManager_LayoutParams', 'FLAG_LAYOUT_NO_LIMITS'): 512,
            ('WindowManager_LayoutParams', 'FLAG_FULLSCREEN'): 1024,
            ('WindowManager_LayoutParams', 'FLAG_KEEP_SCREEN_ON'): 128,
            ('WindowManager_LayoutParams', 'FLAG_DIM_BEHIND'): 2,
            ('WindowManager_LayoutParams', 'FLAG_NOT_TOUCH_MODAL'): 32,
            ('WindowManager_LayoutParams', 'LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES'): 1,
            ('WindowManager_LayoutParams', 'LAYOUT_IN_DISPLAY_CUTOUT_MODE_DEFAULT'): 0,
            ('WindowManager_LayoutParams', 'LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS'): 3,
            ('WindowManager.LayoutParams', 'FLAG_NOT_TOUCHABLE'): 16,
            ('WindowManager.LayoutParams', 'FLAG_NOT_FOCUSABLE'): 8,
            ('WindowManager.LayoutParams', 'FLAG_LAYOUT_NO_LIMITS'): 512,
            ('WindowManager.LayoutParams', 'FLAG_FULLSCREEN'): 1024,
            ('WindowManager.LayoutParams', 'FLAG_KEEP_SCREEN_ON'): 128,
            ('WindowManager.LayoutParams', 'FLAG_DIM_BEHIND'): 2,
            ('WindowManager.LayoutParams', 'FLAG_NOT_TOUCH_MODAL'): 32,
            ('WindowManager.LayoutParams', 'LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES'): 1,
            ('WindowManager.LayoutParams', 'LAYOUT_IN_DISPLAY_CUTOUT_MODE_DEFAULT'): 0,
            ('WindowManager.LayoutParams', 'LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS'): 3,
            ('View', 'SYSTEM_UI_FLAG_LAYOUT_STABLE'): 256,
            ('View', 'SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION'): 512,
            ('View', 'SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN'): 1024,
            ('View', 'SYSTEM_UI_FLAG_HIDE_NAVIGATION'): 2,
            ('View', 'SYSTEM_UI_FLAG_FULLSCREEN'): 4,
            ('View', 'SYSTEM_UI_FLAG_IMMERSIVE_STICKY'): 4096,
            ('View', 'SYSTEM_UI_FLAG_IMMERSIVE'): 2048,
            ('View', 'SYSTEM_UI_FLAG_LOW_PROFILE'): 1,
            ('ScaleType', 'FIT_XY'): 0,
            ('ScaleType', 'FIT_CENTER'): 1,
            ('ScaleType', 'CENTER_CROP'): 2,
            ('ScaleType', 'CENTER'): 3,
            ('ScaleType', 'FIT_END'): 1,
            ('ScaleType', 'FIT_START'): 1,
            ('ScaleType', 'CENTER_INSIDE'): 1,
            ('ScaleType', 'MATRIX'): 0,
            ('ImageView_ScaleType', 'FIT_XY'): 0,
            ('ImageView_ScaleType', 'FIT_CENTER'): 1,
            ('ImageView_ScaleType', 'CENTER_CROP'): 2,
            ('ImageView_ScaleType', 'CENTER'): 3,
            ('ImageView_ScaleType', 'FIT_END'): 1,
            ('ImageView_ScaleType', 'FIT_START'): 1,
            ('ImageView_ScaleType', 'CENTER_INSIDE'): 1,
            ('ImageView_ScaleType', 'MATRIX'): 0,
            ('ImageView.ScaleType', 'FIT_XY'): 0,
            ('ImageView.ScaleType', 'FIT_CENTER'): 1,
            ('ImageView.ScaleType', 'CENTER_CROP'): 2,
            ('ImageView.ScaleType', 'CENTER'): 3,
            ('ImageView.ScaleType', 'FIT_END'): 1,
            ('ImageView.ScaleType', 'FIT_START'): 1,
            ('ImageView.ScaleType', 'CENTER_INSIDE'): 1,
            ('ImageView.ScaleType', 'MATRIX'): 0,
            ('ViewGroup_LayoutParams', 'MATCH_PARENT'): -1, ('ViewGroup_LayoutParams', 'WRAP_CONTENT'): -2,
            ('LinearLayout_LayoutParams', 'MATCH_PARENT'): -1, ('LinearLayout_LayoutParams', 'WRAP_CONTENT'): -2,
            ('FrameLayout_LayoutParams', 'MATCH_PARENT'): -1, ('FrameLayout_LayoutParams', 'WRAP_CONTENT'): -2,
            ('RelativeLayout_LayoutParams', 'MATCH_PARENT'): -1, ('RelativeLayout_LayoutParams', 'WRAP_CONTENT'): -2,
            ('ScrollView_LayoutParams', 'MATCH_PARENT'): -1, ('ScrollView_LayoutParams', 'WRAP_CONTENT'): -2,
            ('LayoutParams', 'MATCH_PARENT'): -1, ('LayoutParams', 'WRAP_CONTENT'): -2,
            ('ViewGroup.LayoutParams', 'MATCH_PARENT'): -1, ('ViewGroup.LayoutParams', 'WRAP_CONTENT'): -2,
            ('LinearLayout.LayoutParams', 'MATCH_PARENT'): -1, ('LinearLayout.LayoutParams', 'WRAP_CONTENT'): -2,
            ('FrameLayout.LayoutParams', 'MATCH_PARENT'): -1, ('FrameLayout.LayoutParams', 'WRAP_CONTENT'): -2,
            ('RelativeLayout.LayoutParams', 'MATCH_PARENT'): -1, ('RelativeLayout.LayoutParams', 'WRAP_CONTENT'): -2,
            ('ScrollView.LayoutParams', 'MATCH_PARENT'): -1, ('ScrollView.LayoutParams', 'WRAP_CONTENT'): -2,
        }
        if (cls, name) in android_constants:
            return str(android_constants[(cls, name)]), 'int'
        if cls not in CLS:
            ckey = f'{cls}_{name}'
            if (cls, name) in EXT_CONST_ALIAS:          # mapeamento explicito (ext_libs.h)
                return EXT_CONST_ALIAS[(cls, name)]
            if ckey in EXT_CONSTS:                      # constante declarada na camada/jdk_shim
                return ckey, EXT_CONSTS[ckey]
            if ckey in CONST_CLASSES:                   # classe aninhada: Paint.Style, Bitmap.Config
                return ckey, ('class', ckey)
            if name in ('LayoutParams', 'ScaleType', 'VERSION'):   # FrameLayout.LayoutParams.X, ImageView.ScaleType.X, Build.VERSION.X
                return ckey, ('class', ckey)
        if cls in CLS:
            owner, f = CLS[cls].find_field(name)
            if f and f[2]:
                return f'{owner.key}_{name}', f[0]
            return t_todo(ctx, 'campo estatico inexistente', f'{cls}.{name}'), None
        ef = ext_field(cls, name)
        if ef:
            return f'{cls}_{name}', None
        return t_todo(ctx, 'campo externo estatico', f'{cls}.{name}'), None
    if (t is None or t == 'void') and name.startswith('Theme_'):
        return '0', 'int'          # android.R.style.Theme_*: o PSP ignora o tema
    if t is None or t == 'void':
        return t_todo(ctx, 'campo de objeto sem tipo', name), None
    if t.endswith('[]'):
        if name == 'length':
            return f'J2C_ALEN({code})', 'int'
        return t_todo(ctx, 'campo de array', name), None
    b = base_of(t)
    if b in CLS:
        owner, f = CLS[b].find_field(name)
        if f:
            if f[2]:
                return f'{owner.key}_{name}', f[0]
            return f'{code}->{c_ident(name)}', f[0]
        return t_todo(ctx, 'campo inexistente', f'{b}.{name}'), None
    ef = ext_field(b, name)
    if ef:
        name = EXT_FIELD_ALIAS.get((b, name), name)
        return f'{code}->{c_ident(name)}', (ef[0] if ef[0] in ('int', 'float', 'double', 'bool', 'long') else None)
    return t_todo(ctx, 'campo de objeto externo', f'{b}.{name}'), None


def call_ct(e, ctx):
    # Converta cada argumento uma vez: expr_ct registra TODOs no contexto e
    # reavaliar o AST aqui duplicava os diagnósticos e podia repetir efeitos.
    converted = [expr_ct(a, ctx) for a in (e.arguments or [])]
    codes = [code for code, _ in converted]
    types = [typ for _, typ in converted]
    m, q = e.member, e.qualifier
    if not q:
        owner, cands = CLS[ctx.cls].find_method(m)
        outer_recv = None
        if not cands:
            # Sobe as classes externas (anonima dentro de anonima dentro da classe): self->j2c_outer->j2c_outer...
            info, recv = CLS[ctx.cls], 'self'
            for _ in range(6):
                if not info.outer_key or info.outer_key not in CLS:
                    break
                recv = f'{recv}->j2c_outer' if info.inner_nonstatic else None
                info = CLS[info.outer_key]
                owner, cands = info.find_method(m)
                if cands:
                    outer_recv = recv
                    break
                if recv is None:
                    break
        if not cands:
            if custom_view_class(ctx.cls) and not ctx.static_ctx:
                c_ = ext_lookup('View', m)    # getWidth/getHeight/invalidate/getContext... do View hospedeiro
                if c_:
                    return (ext_call(c_, 'ui_custom_host(self)', codes, False, 'View', m, types),
                            jt_from_c_ret(c_.get('rt')))
            return t_todo(ctx, 'metodo desconhecido', m), None
        sig = pick_sig(cands, types)
        sym = sym_of(owner, m, cands, sig)
        if sig['static']:
            return f'{sym}({", ".join(codes)})', sig['rt']
        if ctx.static_ctx:
            return t_todo(ctx, 'chamada de instancia em estatico', m), sig['rt']
        current_key = ctx.cls
        inherited = False
        while current_key in CLS:
            if current_key == owner.key:
                inherited = True
                break
            current_key = CLS[current_key].extends
        receiver = 'self' if inherited else (outer_recv or 'self->j2c_outer')
        if not inherited and outer_recv is None and not CLS[ctx.cls].inner_nonstatic:
            return t_todo(ctx, 'metodo de instancia da classe externa sem instancia', m), sig['rt']
        if (owner.key, m, len(codes)) in OVERRIDDEN:
            return virt_call(m, len(codes), receiver, codes, sig['p'])   # this.metodo() sobrescrito numa subclasse
        return f'{sym}({receiver}{", " if codes else ""}{", ".join(codes)})', sig['rt']
    parts = q.split('.')
    if parts[0] == 'Math':
        return math_call_typed(m, codes, types)
    if parts[0] == 'System':
        return system_call(m, codes), None
    if parts == ['String']:
        return string_static_call(m, codes, types, ctx)
    if parts == ['Collections'] and m == 'sort' and codes:
        return sort_call(codes, types, 'list'), 'void'
    if parts == ['Arrays'] and m == 'sort' and codes:
        return sort_call(codes, types, 'array'), 'void'
    if parts[0] in ('Arrays',):
        return arrays_call(m, codes, types), None
    if parts[-1] in BOXES:
        return boxed_static_call(parts[-1], m, codes, ctx, types)
    if len(parts) >= 2 and parts[0] in CLS and parts[-1] in CLS and name_ct(parts[0], ctx)[1] == ('class', parts[0]):
        # Externa.Aninhada.metodoEstatico(...) (ex.: MenuKit.Overlay.create): chama a classe aninhada direto
        return method_ct('', ('class', parts[-1]), m, codes, types, ctx)
    code, t = name_ct(parts[0], ctx)
    for p in parts[1:]:
        code, t = field_ct(code, t, p, ctx)
    return method_ct(code, t, m, codes, types, ctx)


def string_static_call(m, codes, types, ctx):
    """String.valueOf / String.format / String.join estaticos."""
    types = types or []
    if m in ('valueOf', 'copyValueOf') and codes:
        t = base_of(types[0]) if types and types[0] else ''
        dims = dims_of(types[0]) if types and types[0] else 0
        if dims == 1 and t == 'char':
            return f'Str_fromCharArr({codes[0]}, 0, (int32_t)J2C_ALEN({codes[0]}))', 'String'
        fn = {'int': 'Str_valueOfI', 'short': 'Str_valueOfI', 'byte': 'Str_valueOfI', 'long': 'Str_valueOfL',
              'float': 'Str_valueOfF', 'double': 'Str_valueOfD', 'boolean': 'Str_valueOfB', 'char': 'Str_valueOfC'}.get(t)
        if fn and not dims:
            return f'{fn}({codes[0]})', 'String'
        if t in BOXES and not dims:
            u = {'Integer': 'J2C_unboxi', 'Short': 'J2C_unboxi', 'Byte': 'J2C_unboxi', 'Character': 'J2C_unboxi',
                 'Long': 'J2C_unboxl', 'Float': 'J2C_unboxf', 'Double': 'J2C_unboxd', 'Boolean': 'J2C_unboxb'}[t]
            f2 = {'Integer': 'Str_valueOfI', 'Short': 'Str_valueOfI', 'Byte': 'Str_valueOfI', 'Character': 'Str_valueOfC',
                  'Long': 'Str_valueOfL', 'Float': 'Str_valueOfF', 'Double': 'Str_valueOfD', 'Boolean': 'Str_valueOfB'}[t]
            return f'({codes[0]} ? {f2}({u}({codes[0]})) : "null")', 'String'
        return f'Str_valueOfObj((const void *)({codes[0]}))', 'String'
    if m == 'format' and codes:
        i0 = 1 if ((types and types[0] and base_of(types[0]) == 'Locale') or (len(codes) > 1 and not codes[0].startswith('"') and codes[1].startswith('"') and not (types and types[0] == 'String'))) else 0
        args = []
        for c, t in zip(codes[i0 + 1:], (types[i0 + 1:] if types else []) + [None] * len(codes)):
            b = base_of(t) if t else ''
            if b in BOXES and not dims_of(t):
                c = list_unbox(b, c) if b != 'Boolean' else f'(J2C_unboxb({c}) ? "true" : "false")'
                if b in ('Integer', 'Short', 'Byte', 'Long'):
                    c = f'(int64_t)({c})'
            elif b in ('int', 'short', 'byte', 'long'):
                c = f'(int64_t)({c})'
            elif b == 'char':
                c = f'(int)({c})'
            elif b == 'boolean':
                c = f'(({c}) ? "true" : "false")'
            args.append(c)
        return f'Str_format({codes[i0]}{"".join(", " + a for a in args)})', 'String'
    return t_todo(ctx, 'String estatico', m), None


def sort_call(codes, types, what):
    """Collections.sort(list[, cmp]) / Arrays.sort(arr[, cmp]): sort estavel; comparator anonimo -> funcao da classe."""
    types = types or []
    t0 = types[0] if types and types[0] else ''
    elem = (gen_args(t0)[0] if gen_args(t0) else (base_of(t0) if what == 'array' else 'Object'))
    kind = eq_kind(elem) if elem not in ('File',) else 'J2C_K_STR'
    cmp_fn, cmp_obj = 'NULL', 'NULL'
    if len(codes) > 1:
        ck = types[1] if len(types) > 1 else None
        info = CLS.get(ck) if ck else None
        if info:
            owner, cands = info.find_method('compare')
            if cands:
                sig = pick_sig(cands, [None, None])
                cmp_fn, cmp_obj = f'(J2CCmpFn){sym_of(owner, "compare", cands, sig)}', codes[1]
        if cmp_fn == 'NULL':
            return f'/* sort: comparator nao resolvido */ (void)({codes[1]})'
    if what == 'list':
        return f'J2CList_sortCmp({codes[0]}, {cmp_fn}, (void *){cmp_obj}, {kind})'
    if t0 and dims_of(t0) == 1 and base_of(t0) in PRIM:
        k = {'int': "'i'", 'long': "'l'", 'float': "'f'", 'double': "'d'", 'short': "'s'", 'byte': "'b'", 'char': "'c'"}.get(base_of(t0))
        if k:
            return f'J2C_sortPrim({codes[0]}, {k})'
    return f'J2C_sortPtrs((void **)({codes[0]}), (int32_t)J2C_ALEN({codes[0]}), {cmp_fn}, (void *){cmp_obj}, {kind})'


def boxed_static_call(cls, method, codes, ctx, types=None):
    value = codes[0] if codes else '""'
    radix = codes[1] if len(codes) > 1 else '10'
    # parseX/valueOf(String) lancam NumberFormatException como no Java (runtime j2c_except.c).
    parsers = {
        ('Integer', 'parseInt'): ('J2C_parseIntRadix', 'int', 'int32_t'),
        ('Byte', 'parseByte'): ('J2C_parseIntRadix', 'byte', 'int8_t'),
        ('Short', 'parseShort'): ('J2C_parseIntRadix', 'short', 'int16_t'),
        ('Long', 'parseLong'): ('J2C_parseLong', 'long', 'int64_t'),
        ('Float', 'parseFloat'): ('J2C_parseFloat', 'float', 'float'),
        ('Double', 'parseDouble'): ('J2C_parseDouble', 'double', 'double'),
    }
    spec = parsers.get((cls, method))
    if spec:
        fn, jt, cast = spec
        call = f'{fn}((const char *)({value})'
        if fn == 'J2C_parseIntRadix':
            call += f', (int32_t)({radix})'
        return f'(({cast})({call})))', jt
    if cls == 'Boolean' and method == 'parseBoolean':
        return f'Str_eqIC((const char *)({value}), "true")', 'boolean'
    if method == 'valueOf' and codes:
        # valueOf devolve o objeto (boxed), como no Java; valueOf(String) faz o parse.
        is_str = bool(types) and types[0] == 'String'
        boxer = {'Integer': 'J2C_box', 'Short': 'J2C_box', 'Byte': 'J2C_box', 'Character': 'J2C_box',
                 'Long': 'J2C_boxl', 'Float': 'J2C_boxf', 'Double': 'J2C_boxd', 'Boolean': 'J2C_boxb'}[cls]
        if cls == 'Boolean' and is_str:
            return f'J2C_boxb(Str_eqIC((const char *)({value}), "true"))', 'Boolean'
        if is_str and cls in ('Integer', 'Short', 'Byte', 'Long', 'Float', 'Double'):
            fn, _, cast = parsers[(cls, {'Integer': 'parseInt', 'Short': 'parseShort', 'Byte': 'parseByte',
                                          'Long': 'parseLong', 'Float': 'parseFloat', 'Double': 'parseDouble'}[cls])]
            call = f'{fn}((const char *)({value})' + (f', (int32_t)({radix})' if fn == 'J2C_parseIntRadix' else '') + ')'
            return f'{boxer}(({cast})({call}))', cls
        return f'{boxer}({value})', cls
    if method == 'toString' and codes:
        fmt = {'Integer': 'Str_valueOfI', 'Byte': 'Str_valueOfI', 'Short': 'Str_valueOfI',
               'Long': 'Str_valueOfL', 'Float': 'Str_valueOfF', 'Double': 'Str_valueOfD',
               'Boolean': 'Str_valueOfB'}.get(cls)
        if fmt:
            return f'{fmt}({value})', 'String'
    statics = {
        ('Character', 'isWhitespace'): ('J2C_isWhitespace', 'boolean'), ('Character', 'isDigit'): ('J2C_isDigit', 'boolean'),
        ('Character', 'isLetter'): ('J2C_isLetter', 'boolean'), ('Character', 'isLetterOrDigit'): ('J2C_isLetterOrDigit', 'boolean'),
        ('Character', 'isUpperCase'): ('J2C_isUpperCase', 'boolean'), ('Character', 'isLowerCase'): ('J2C_isLowerCase', 'boolean'),
        ('Character', 'toLowerCase'): ('J2C_charLower', 'char'), ('Character', 'toUpperCase'): ('J2C_charUpper', 'char'),
        ('Character', 'digit'): ('J2C_charDigit', 'int'), ('Character', 'getNumericValue'): ('J2C_charNumeric', 'int'),
        ('Integer', 'toHexString'): ('Str_hexI', 'String'), ('Integer', 'numberOfLeadingZeros'): ('J2C_nlz', 'int'),
        ('Integer', 'compare'): ('J2C_cmpI', 'int'), ('Long', 'compare'): ('J2C_cmpI', 'int'),
        ('Short', 'compare'): ('J2C_cmpI', 'int'), ('Byte', 'compare'): ('J2C_cmpI', 'int'), ('Character', 'compare'): ('J2C_cmpI', 'int'),
        ('Float', 'compare'): ('J2C_cmpD', 'int'), ('Double', 'compare'): ('J2C_cmpD', 'int'),
        ('Double', 'isNaN'): ('J2C_isNaN', 'boolean'), ('Float', 'isNaN'): ('J2C_isNaN', 'boolean'),
        ('Float', 'intBitsToFloat'): ('J2C_intBitsToFloat', 'float'), ('Float', 'floatToIntBits'): ('J2C_floatToIntBits', 'int'),
        ('Double', 'longBitsToDouble'): ('J2C_longBitsToDouble', 'double'), ('Double', 'doubleToLongBits'): ('J2C_doubleToLongBits', 'long'),
    }
    st = statics.get((cls, method))
    if st:
        return f'{st[0]}({", ".join(codes)})', st[1]
    return t_todo(ctx, 'Java boxed static API', f'{cls}.{method}'), None


_INTISH = ('int', 'short', 'byte', 'char')


def math_call_typed(m, codes, types):
    """Math.min/max/abs com o tipo do Java: int -> int (J2C_minI...), long -> long, float -> float; resto como antes (double).
    Antes tudo virava fmin/fmax/fabs em double: lento sem FPU de precisao dupla (PSP/PS2) e com divisao em double depois."""
    ts = list(types or [])
    if m in ('min', 'max', 'abs') and ts and len(ts) == len(codes) and all(t is not None for t in ts):
        if all(t in _INTISH for t in ts):
            return f'J2C_{m}I({", ".join(codes)})', 'int'
        if all(t in _INTISH + ('long',) for t in ts):
            return f'J2C_{m}L({", ".join(codes)})', 'long'
        if all(t in _INTISH + ('long', 'float') for t in ts) and 'float' in ts:
            f = {'min': 'fminf', 'max': 'fmaxf', 'abs': 'fabsf'}[m]
            return f'{f}({", ".join(codes)})', 'float'
    return math_call(m, codes), 'double'


def math_call(m, codes):
    mp = {'abs': 'fabs', 'min': 'fmin', 'max': 'fmax', 'sqrt': 'sqrt', 'floor': 'floor', 'ceil': 'ceil',
          'sin': 'sinf', 'cos': 'cosf', 'tan': 'tanf', 'atan2': 'atan2', 'pow': 'pow', 'round': 'lround',
          'toRadians': None, 'random': None}
    if m == 'toRadians':
        return f'(({codes[0]}) * 0.017453292519943295)'
    if m == 'random':
        return '((double)rand() / (double)RAND_MAX)'
    if m == 'abs' and len(codes) == 1:
        return f'fabs({codes[0]})'
    f = mp.get(m)
    return f'{f}({", ".join(codes)})' if f else todo('Math.' + m)


def system_call(m, codes):
    if m == 'arraycopy':
        # v030_1: a chamada tinha os argumentos descartados (virava 'J2C_arraycopy;' sem efeito).
        if len(codes) == 5:
            return f'J2C_arraycopy({codes[0]}, {codes[1]}, {codes[2]}, {codes[3]}, {codes[4]}, sizeof(*({codes[2]})))'
        return 'J2C_arraycopy'
    if m == 'currentTimeMillis':
        return 'J2C_millis()'
    if m == 'nanoTime':
        return 'J2C_nanos()'
    if m == 'gc':
        return 'J2C_UNUSED(0)'
    if m == 'identityHashCode':
        return '((int32_t)(intptr_t)' + (codes[0] if codes else '0') + ')'
    return todo('System.' + m)


def arrays_call(m, codes, types):
    if m == 'fill':
        # Antes virava so 'J2C_arrfill' (sem argumentos, sem efeito): Arrays.fill(x, -1) deixava o array em 0
        # (ex.: newMenuOrder da selecao, contador de personagens parado em 1/N).
        if len(codes) in (2, 4):
            arr = codes[0]
            frm, to, val = ('0', None, codes[1]) if len(codes) == 2 else (codes[1], codes[2], codes[3])
            to = to or 'J2C_ALEN(j2c_fa)'
            return ('({ __typeof__(' + arr + ') j2c_fa = (' + arr + '); __typeof__(*j2c_fa) j2c_fv = (' + val + '); '
                    'if (j2c_fa) J2C_arrfill(j2c_fa, sizeof(*j2c_fa), (' + frm + '), (' + to + '), &j2c_fv); })')
        return todo('Arrays.fill')
    if m == 'copyOf' and len(codes) == 2:   # v030_1: copia com tamanho novo (zera o resto)
        return f'J2C_arrcopyOf({codes[0]}, {codes[1]}, sizeof(*({codes[0]})))'
    if m == 'copyOfRange' and len(codes) == 3:
        return f'J2C_arrcopyRange({codes[0]}, {codes[1]}, {codes[2]}, sizeof(*({codes[0]})))'
    return todo('Arrays.' + m)


def pick_sig(cands, types):
    if not cands:
        return None
    ar = [c for c in cands if len(c['p']) == len(types)]
    if not ar:
        return cands[0]
    if len(ar) == 1:
        return ar[0]

    def score(c):
        return sum(1 for pt, at in zip(c['p'], types) if at is not None and strip_gen(pt) == strip_gen(at))
    return max(ar, key=score)


def sym_of(info, name, cands, sig):
    base = f'{info.key}_m_{name}' if name in {n for n, f in info.fields.items() if f[2]} else f'{info.key}_{name}'
    if len(cands) == 1:
        return base
    return f'{base}__{cands.index(sig)}'


def runnable_parts(code, jt):
    key = byname(base_of(jt or ''), base_of(jt or ''))
    if key not in CLS:
        if base_of(jt or '').split('.')[-1] in ('Runnable', 'TimerTask', 'Callable') and 'Runnable' in CALLBACK_SIG:
            # variavel do tipo interface: o objeto real e decidido em tempo de execucao (despachante)
            TRAMP_REQ[('Runnable', 'run', 0)] = True
            VIRT_REQ[('run', 0)] = True
            return '(Runnable)j2c_tramp_Runnable_run_0', code
        return None
    owner, cands = CLS[key].find_method('run')
    if not cands:
        return None
    sig = pick_sig(cands, [])
    return f'(Runnable){sym_of(owner, "run", cands, sig)}', code


def method_ct(code, t, m, codes, types, ctx):
    if isinstance(t, tuple) and t[0] == 'class':
        cls = t[1]
        if cls in CLS:
            owner, cands = CLS[cls].find_method(m)
            if not cands:
                return t_todo(ctx, 'metodo estatico desconhecido', f'{cls}.{m}'), None
            sig = pick_sig(cands, types)
            return f'{sym_of(owner, m, cands, sig)}({", ".join(codes)})', sig['rt']
        c = ext_lookup(cls, m)
        if c:
            return ext_call(c, None, codes, True, cls, m, types), jt_from_c_ret(c.get('rt'))
        return t_todo(ctx, 'API externa sem stub', f'{cls}.{m}'), None
    if t is None or t == 'void':
        if m == 'getDisplayMetrics' and not codes:
            return 'ap_displayMetrics()', 'DisplayMetrics'
        return t_todo(ctx, 'metodo de objeto sem tipo', m), None
    if t.endswith('[]'):
        if m == 'clone' and not codes:
            return f'J2C_arrcopyOf({code}, (int32_t)J2C_ALEN({code}), sizeof(*({code})))', t
        if m == 'length' and not codes:
            return f'J2C_ALEN({code})', 'int'
        return t_todo(ctx, 'metodo de array', m), None
    b = base_of(t)
    if exc_simple(b) in EXC_PARENT and b not in CLS:
        # metodos de Throwable sobre o objeto do runtime (j2c_except.h)
        ex = {'getMessage': ('J2C_ex_getMessage', 'String'), 'getLocalizedMessage': ('J2C_ex_getMessage', 'String'),
              'toString': ('J2C_ex_toString', 'String'), 'printStackTrace': ('J2C_ex_printStackTrace', 'void')}
        if m in ex:
            return f'{ex[m][0]}({code})', ex[m][1]
        if m == 'getCause':
            return f'((void *)((J2CException *)({code}))->cause)', 'Throwable'
        if m == 'getStackTrace':
            # Sem pilha de chamadas no C: array de 1 elemento nulo (indexar [0] nao derruba).
            return '((StackTraceElement **)J2C_ex_stackTrace(' + code + '))', 'StackTraceElement[]'
    if b == 'ContentResolver' and m == 'openInputStream' and len(codes) == 1:
        return f'ContentResolver_openInputStreamJava({code}, {codes[0]})', 'InputStream'
    if b == 'AlertDialog.Builder':
        c = ext_lookup('AlertDialogBuilder', m)
        if c:
            return ext_call(c, code, codes, False, 'AlertDialogBuilder', m, types), jt_from_c_ret(c.get('rt'))
    if b == 'File' and m == 'listFiles' and len(codes) == 1:
        return f'File_listFilesFiltered({code}, {codes[0]})', 'File[]'
    if b == 'InputManager' and m == 'getInputDeviceIds':
        return 'InputManager_getInputDeviceIdsJava()', 'int[]'
    if b == 'InputManager' and m == 'getInputDevice' and codes:
        return f'InputManager_getInputDeviceJava({codes[0]})', 'InputDevice'
    if b == 'Canvas' and m == 'drawBitmap' and len(codes) == 3:
        ats = [a or '' for a in (types or [])]
        if any('Matrix' in a for a in ats) and 'Canvas_drawBitmapMatrix' in BYCNAME:
            return f'Canvas_drawBitmapMatrix({code}, {", ".join(codes)})', 'void'
        if any('Rect' in a for a in ats) or codes[0] in ('NULL', 'src') or codes[1] in ('NULL', 'dst'):
            if 'Canvas_drawBitmapRects' in BYCNAME:
                return f'Canvas_drawBitmapRects({code}, {", ".join(codes)})', 'void'
            if 'Canvas_drawBitmapRect' in BYCNAME:
                return f'Canvas_drawBitmapRect({code}, {", ".join(codes)})', 'void'
    if b == 'Paint' and m == 'getFontMetrics' and len(codes) == 1 and codes[0] == 'NULL':
        return f'Paint_getFontMetricsObject({code})', 'FontMetrics'
    if b == 'AssetManager' and m == 'list' and len(codes) == 1:
        return f'AssetManager_listJ({code}, {codes[0]})', 'String[]'
    if b == 'AssetManager' and m == 'openFd' and len(codes) == 2 and codes[1] == 'NULL':
        return f'AssetManager_openFdObj({code}, {codes[0]}, NULL)', 'AssetFileDescriptor'
    if b == 'AssetManager' and m == 'openFd' and len(codes) == 1:
        return f'AssetManager_openFdJ({code}, {codes[0]})', 'AssetFileDescriptor'   # lanca FileNotFoundException
    if b == 'Handler' and m == 'sendMessage' and len(codes) == 1:
        return f'Handler_sendMessageJ({code}, {codes[0]})', 'boolean'
    if b == 'Handler' and m == 'postDelayed' and len(codes) == 2:
        runnable = runnable_parts(codes[0], types[0] if types else None)
        if runnable:
            return f'Handler_postDelayed({code}, {runnable[0]}, {runnable[1]}, (int64_t)({codes[1]}))', 'boolean'
        return f'Handler_postDelayedCompat({code}, {codes[0]}, {codes[1]}, NULL)', 'boolean'
    if b == 'Handler' and m == 'postDelayed' and len(codes) == 3:
        return f'Handler_postDelayedCompat({code}, {codes[0]}, {codes[1]}, {codes[2]})', 'boolean'
    if b == 'Handler' and m in ('post', 'removeCallbacks') and len(codes) == 1:
        runnable = runnable_parts(codes[0], types[0] if types else None)
        if runnable and m == 'post':
            return f'Handler_post({code}, {runnable[0]}, {runnable[1]})', 'boolean'
        if runnable:
            return f'Handler_removeCallbacks({code}, {runnable[0]}, {runnable[1]})', 'void'
    if b == 'String':
        if m == 'split':
            return string_call(code, m, codes, types), 'String[]'
        if m in ('substring', 'trim', 'toUpperCase', 'toLowerCase', 'replace', 'concat', 'valueOf', 'toString', 'intern'):
            result_type = 'String'
        elif m in ('equals', 'equalsIgnoreCase', 'startsWith', 'endsWith', 'contains', 'isEmpty'):
            result_type = 'boolean'
        elif m == 'getBytes':
            result_type = 'byte[]'
        else:
            result_type = 'int'
        return string_call(code, m, codes, types), result_type
    if b in CONTAINERS:
        return container_call(code, t, m, codes, types, ctx)
    if b in BOXES:
        return box_call(code, b, m, codes)
    if b in CLS:
        owner, cands = CLS[b].find_method(m)
        if not cands:
            if implementers(m, len(codes)):          # metodo de interface implementada por subclasses
                return virt_call(m, len(codes), code, codes)
            return t_todo(ctx, 'metodo inexistente', f'{b}.{m}'), None
        sig = pick_sig(cands, types)
        if sig['static']:
            return f'{sym_of(owner, m, cands, sig)}({", ".join(codes)})', sig['rt']
        if (b, m, len(codes)) in OVERRIDDEN or (owner.key, m, len(codes)) in OVERRIDDEN:
            return virt_call(m, len(codes), code, codes, sig['p'])   # despacho dinamico do Java
        return f'{sym_of(owner, m, cands, sig)}({code}{", " if codes else ""}{", ".join(codes)})', sig['rt']
    if b == 'FloatBuffer' and m == 'put' and types and types[0] and types[0].endswith('[]'):
        c_arr = BYCNAME.get('FloatBuffer_putArray')
        if c_arr:
            return ext_call(c_arr, code, codes, False, None, None, types), jt_from_c_ret(c_arr.get('rt'))
    c = ext_lookup(b, m)
    if c:
        return ext_call(c, code, codes, False, b, m, types), jt_from_c_ret(c.get('rt'))
    # Interface (do jogo ou do Android, ex.: Runnable.run, Listener.onChosen) implementada por classes
    # traduzidas/anonimas: despacho pelo __cls do objeto.
    if (b.split('.')[-1] in EXT_IFACE_METHOD or b not in EXTTYPES) and implementers(m, len(codes)):
        return virt_call(m, len(codes), code, codes)
    if any(k[0] == b for k in EXT):
        return t_todo(ctx, 'API externa sem esse metodo', f'{b}.{m}'), None
    return t_todo(ctx, 'metodo de objeto externo', f'{b}.{m}'), None


OVERLOADS = {
    ('ByteBuffer', 'position'): ('ByteBuffer_positionSet', 'ByteBuffer_position'),
    ('ByteBuffer', 'get'): ('ByteBuffer_get', 'ByteBuffer_getAt', 'ByteBuffer_getArray', 'ByteBuffer_getBuf'),
    ('ByteBuffer', 'put'): ('ByteBuffer_put', 'ByteBuffer_putArray', 'ByteBuffer_putBuffer', 'ByteBuffer_putBuf'),
    ('FloatBuffer', 'position'): ('FloatBuffer_positionSet', 'FloatBuffer_position'),
    ('FloatBuffer', 'put'): ('FloatBuffer_put', 'FloatBuffer_putArray', 'FloatBuffer_putArr'),
    ('FloatBuffer', 'get'): ('FloatBuffer_get', 'FloatBuffer_getBuf'),
    ('IntBuffer', 'position'): ('IntBuffer_positionSet', 'IntBuffer_position'),
    ('IntBuffer', 'put'): ('IntBuffer_put', 'IntBuffer_putArr'),
    ('File', 'new'): ('File_new', 'File_new2'),
    ('BufferedWriter', 'new'): ('BufferedWriter_new', 'BufferedWriter_newFile', 'BufferedWriter_newFileAppend', 'BufferedWriter_newFileWriter'),
    ('BufferedReader', 'new'): ('BufferedReader_new', 'BufferedReader_newFile', 'BufferedReader_newReader', 'BufferedReader_newFileReader'),
    ('FileOutputStream', 'new'): ('FileOutputStream_new', 'FileOutputStream_newAppend'),
    ('FileWriter', 'new'): ('FileWriter_new', 'FileWriter_newAppend'),
    # write(byte[]) e write(int) tem a mesma aridade: o tipo do argumento decide (writeArray vem antes no empate).
    ('OutputStream', 'write'): ('OutputStream_write', 'OutputStream_writeArray', 'OutputStream_writeByte'),
    ('InputStream', 'read'): ('InputStream_read', 'InputStream_readArray', 'InputStream_readBuf'),
    ('ByteArrayOutputStream', 'write'): ('ByteArrayOutputStream_write', 'ByteArrayOutputStream_writeArray', 'ByteArrayOutputStream_writeByte'),
    ('RandomAccessFile', 'write'): ('RandomAccessFile_write', 'RandomAccessFile_writeAll'),
    ('Thread', 'join'): ('Thread_join', 'Thread_joinTimeout'),
    ('Pattern', 'compile'): ('Pattern_compile', 'Pattern_compileFlags'),
    ('SimpleDateFormat', 'new'): ('SimpleDateFormat_new', 'SimpleDateFormat_newLocale'),
    ('GL10', 'glLightfv'): ('GL10_glLightfv', 'GL10_glLightfvOffset'),
    ('ProgressDialog', 'show'): ('ProgressDialog_show', 'Dialog_show'),
    ('MediaPlayer', 'setDataSource'): ('MediaPlayer_setDataSource', 'MediaPlayer_setDataSourceFd', 'MediaPlayer_setDataSourceFdParts'),
    ('Canvas', 'drawBitmap'): ('Canvas_drawBitmap', 'Canvas_drawBitmapRect', 'Canvas_drawBitmapRects', 'Canvas_drawBitmapMatrix'),
    ('View', 'getWidth'): ('View_getWidth', 'View_getWidthWithUnused'),
    ('Drawable', 'draw'): ('Drawable_draw', 'Drawable_drawSimple'),
    ('BitmapDrawable', 'new'): ('BitmapDrawable_new', 'BitmapDrawable_newResources'),
    ('Dialog', 'new'): ('Dialog_new', 'Dialog_newTheme'),
    ('Context', 'getExternalFilesDir'): ('Context_getExternalFilesDir', 'Context_getExternalFilesDirWithType'),
    ('DataInputStream', 'readFully'): ('DataInputStream_readFully', 'DataInputStream_readFullyAll'),
    ('TextView', 'setTextSize'): ('TextView_setTextSize', 'TextView_setTextSizeUnit'),
    ('Paint', 'getFontMetrics'): ('Paint_getFontMetrics', 'Paint_getFontMetricsObject'),
    ('Bitmap', 'createBitmap'): ('Bitmap_createBitmap', 'Bitmap_createBitmapSub'),
    ('AudioTrack', 'getMinBufferSize'): ('AudioTrack_getMinBufferSize', 'AudioTrack_getMinBufferSizeCompat'),
    ('AudioTrack', 'new'): ('AudioTrack_new', 'AudioTrack_newCompat'),
    ('AudioTrack', 'write'): ('AudioTrack_write', 'AudioTrack_writeCompat'),
    ('SoundPool', 'new'): ('SoundPool_new', 'SoundPool_newCompat'),
    ('Vibrator', 'vibrate'): ('Vibrator_vibrate', 'Vibrator_vibrateObj'),
    ('AssetManager', 'openFd'): ('AssetManager_openFd', 'AssetManager_openFdObj'),
    ('AssetManager', 'open'): ('AssetManager_openIS', 'AssetManager_openIS'),   # InputStream (nao FILE*)
    ('Handler', 'postDelayed'): ('Handler_postDelayed', 'Handler_postDelayedCompat'),
    ('Paint', 'getTextWidths'): ('Paint_getTextWidths', 'Paint_getTextWidthsRange'),
}


def ext_call(c, code, codes, is_static, cls=None, meth=None, types=None):
    """Monta a chamada a uma funcao da camada de compatibilidade, adaptando a aridade
    (as APIs de callback do C levam um `void *user` extra) e resolvendo sobrecargas
    que o C separa em nomes diferentes (ver OVERLOADS)."""
    args = list(codes) if is_static else ([code] + list(codes))
    if cls == 'GL10' and not is_static:
        args = list(codes)
    cname = c['cname']
    if len(c['params']) == 0:
        args = []
    if cls == 'File' and meth == 'new' and len(args) == 2:
        # O shim expõe File_new2 como macro _Generic para aceitar tanto
        # (char*, char*) quanto (File*, char*).
        return f'File_new2({", ".join(args)})'
    # A sobrecarga pode estar registrada na classe-base (FileInputStream.read -> InputStream.read).
    alt, k, seen = None, cls, set()
    while k and alt is None and k not in seen:
        seen.add(k)
        alt = OVERLOADS.get((k, meth))
        k = ANDROID_PARENT.get(k)
    if alt:
        choices = [(len(BYCNAME[cand]['params']), cand, BYCNAME[cand])
                   for cand in alt if cand in BYCNAME and len(BYCNAME[cand]['params']) >= len(args)]
        if choices:
            # First prefer exact arity; when overloads have equal arity (notably
            # Canvas.drawBitmap(float,float,Paint) versus the Rect overload),
            # use the Java argument types against the C parameter spelling.
            exact = [x for x in choices if x[0] == len(args)]
            pool = exact or choices
            def type_score(item):
                cc = item[2]
                ps = cc['params'][1:] if not is_static else cc['params']
                score = 0
                for pt, at in zip(ps, types or []):
                    p = pt.lower(); a = (at or '').lower()
                    if a and a in p: score += 4
                    elif a in ('int', 'long', 'float', 'double') and a in p: score += 2
                return (score, -item[0])
            _, cname, c = max(pool, key=type_score)
            if cls == 'Canvas' and meth == 'drawBitmap' and len(codes) == 3:
                ats = [a or '' for a in (types or [])]
                # javalang cannot infer locally-created Android Rect objects
                # after a failed external constructor.  Preserve the real
                # overload instead of emitting pointer arguments to the
                # float/float variant.
                if any('Rect' in a for a in ats) or codes[0] in ('NULL', 'src') or codes[1] in ('NULL', 'dst'):
                    for cand in ('Canvas_drawBitmapRects', 'Canvas_drawBitmapRect'):
                        if cand in BYCNAME and len(BYCNAME[cand]['params']) == len(args):
                            cname, c = cand, BYCNAME[cand]
                            break
    if cname.endswith('_new') and len(c['params']) == 0:
        args = []
    # Metodo herdado (FileInputStream.read -> InputStream_readArray(InputStream *, ...)): o receptor e
    # convertido para o tipo do 1o parametro. No shim a classe-base e o 1o membro da struct derivada,
    # entao o ponteiro e o mesmo (C11 6.7.2.1p15).
    if not is_static and cls and args and c.get('params'):
        owner = cname.split('_')[0]
        p0 = re.sub(r'\b[A-Za-z_]\w*\s*$', '', c['params'][0]).strip()   # tipo sem o nome do parametro
        if owner != cls and owner in ('InputStream', 'OutputStream') and p0.endswith('*'):
            args[0] = f'(({p0})({args[0]}))'
    # Objeto Java (classe anonima/listener/Runnable) onde a camada espera um callback C `fn(..., void *user)`:
    # vira (trampolim, objeto). O trampolim chama o metodo pelo despachante virtual.
    arg_off = 0 if is_static else 1
    if cls != 'GL10' and types:
        i = 0
        inserted = 0
        while i < len(types):
            j = arg_off + i + inserted                             # posicao do arg Java i em `args`
            jt = types[i]
            if 0 <= j < len(c['params']):
                ptype = re.sub(r'\b[A-Za-z_]\w*\s*$', '', c['params'][j]).strip() or c['params'][j].strip()
                b = base_of(jt or '').split('.')[-1] if jt else ''
                is_obj = bool(jt) and (byname(b, b) in CLS or b in EXT_IFACE_METHOD) and jt not in PRIM
                if ptype in CALLBACK_SIG and is_obj:
                    m, k = callback_method_for(ptype, meth, jt)
                    TRAMP_REQ[(ptype, m, k)] = True
                    # onItemClick(parent, view, position, id) do Java tem 4 parametros; o callback C so entrega 3
                    VIRT_REQ[(m, 4 if (m, k) == ('onItemClick', 3) else k)] = True
                    obj = args[j]
                    args[j] = f'({ptype})j2c_tramp_{ptype}_{c_ident(m)}_{k}'
                    nxt = c['params'][j + 1] if j + 1 < len(c['params']) else ''
                    if re.search(r'void\s*\*\s*\w*$', nxt):
                        args.insert(j + 1, f'(void *)({obj})')
                        inserted += 1
            i += 1
    # new Thread(runnable, "nome"): o nome da thread nao existe na camada (Thread_new(fn, user)).
    if cname == 'Thread_new' and len(args) > len(c['params']):
        args = args[:len(c['params'])]
    # Convencao das APIs GL do Java: (..., array, offset) onde o C recebe so o ponteiro.
    # glGenTextures(1, tex, 0) -> glGenTextures(1, (GLuint *)(tex) + (0)).
    if cname.startswith('gl') and len(args) == len(c['params']) + 1:
        for i, pdecl in enumerate(c['params']):
            if '*' in pdecl and i + 1 < len(args):
                pt = re.sub(r'\b[A-Za-z_]\w*\s*$', '', pdecl).strip()
                args[i:i + 2] = [f'(({pt})({args[i]}) + ({args[i + 1]}))']
                break
    if cls == 'Log' and meth in ('e', 'w') and len(args) > 2:
        cname = 'Log_ef' if meth == 'e' else 'Log_wf'
        args = args[:2] + [', '.join(args[2:])]
    # List<Float> etc. erases to pointers in C; Java autounboxing must happen
    # when such a value is passed to a primitive C compatibility parameter.
    arg_offset = 0 if is_static or cls == 'GL10' else 1
    param_types = c['params'][arg_offset:]
    for i, jt in enumerate(types or []):
        j = arg_offset + i
        if j >= len(args) or i >= len(param_types) or jt not in BOXES:
            continue
        decl = param_types[i]
        match = re.match(r'\s*(?:const\s+)?([A-Za-z_]\w*)', decl)
        base = match.group(1) if match else ''
        if '*' not in decl and base in {'int', 'int32_t', 'int64_t', 'long', 'float', 'double', 'bool', '_Bool'}:
            args[j] = list_unbox(jt, args[j])
    if len(args) == len(c['params']) - 1:
        args.append('NULL')
    return f'{cname}({", ".join(args)})'


def ext_lookup(b, m):
    """Procura (Classe, metodo) nos headers da compatibilidade, subindo a hierarquia Android."""
    b0 = b
    seen = set()
    while b and b not in seen:
        seen.add(b)
        c = EXT.get((b, m))
        if c:
            return c
        b = ANDROID_PARENT.get(b)
    # gl.glEnable(...) etc.: sem GL10_glEnable na camada, usa a funcao GL global (estado unico no PSP).
    if b0 in ('GL10', 'GL11') and m in GLPLAIN:
        return GLPLAIN[m]
    return None


def jt_from_c_ret(ret):
    """Best-effort C header return type -> Java type for chained expressions."""
    raw = (ret or '').strip()
    pointers = raw.count('*')
    r = raw.replace('const ', '').replace('*', '').strip()
    mp = {'void': 'void', 'bool': 'boolean', '_Bool': 'boolean',
          'int': 'int', 'int32_t': 'int', 'uint32_t': 'int',
          'short': 'short', 'int16_t': 'short', 'int8_t': 'byte',
          'long': 'long', 'int64_t': 'long', 'float': 'float',
          'double': 'double', 'char': 'char'}
    if pointers:
        if r == 'char':
            return 'String' if pointers == 1 else 'String[]'
        if r == 'void':
            return 'Object'
        if r in mp and mp[r] != 'void':
            return mp[r] + '[]' * pointers
        return r + '[]' * (pointers - 1) if pointers > 1 else r
    return mp.get(r, r if r else None)


def ext_new(b, m='new'):
    return ext_lookup(b, m)


def string_call(code, m, codes, types=None):
    a = ', '.join(codes)
    arg_type = base_of(types[0]) if types and types[0] else ''
    char_search = arg_type in ('char', 'int', 'byte', 'short', 'Character', 'Integer')
    char_search = char_search or bool(codes and codes[0].startswith("'"))
    if m == 'indexOf' and codes:
        if char_search:
            if len(codes) == 2:
                return f'Str_indexOfCharFrom({code}, {codes[0]}, {codes[1]})'
            return f'Str_indexOfC({code}, {codes[0]})'
        if len(codes) == 2:
            return f'Str_indexOfFrom({code}, {codes[0]}, {codes[1]})'
    if m == 'lastIndexOf' and codes:
        if char_search:
            if len(codes) == 2:
                return f'Str_lastIndexOfCharFrom({code}, {codes[0]}, {codes[1]})'
            return f'Str_lastIndexOfCharFrom({code}, {codes[0]}, Str_len({code}) - 1)'
        if len(codes) == 2:
            return f'Str_lastIndexOfFrom({code}, {codes[0]}, {codes[1]})'
    if m == 'split' and len(codes) == 2:
        return f'Str_splitMax({code}, {codes[0]}, {codes[1]})'
    mp = {
        'length': f'Str_len({code})', 'charAt': f'Str_charAt({code}, {a})',
        'substring': f'Str_sub({code}, {a})', 'equals': f'Str_eq({code}, {a})',
        'equalsIgnoreCase': f'Str_eqIC({code}, {a})', 'indexOf': f'Str_indexOf({code}, {a})',
        'lastIndexOf': f'Str_lastIndexOf({code}, {a})', 'startsWith': f'Str_startsWith({code}, {a})',
        'endsWith': f'Str_endsWith({code}, {a})', 'contains': f'Str_contains({code}, {a})',
        'isEmpty': f'Str_isEmpty({code})', 'toUpperCase': f'Str_toUpper({code})',
        'toLowerCase': f'Str_toLower({code})', 'trim': f'Str_trim({code})',
        'replace': f'Str_replace({code}, {a})', 'hashCode': f'Str_hashCode({code})',
        'compareTo': f'Str_compareTo({code}, {a})', 'split': f'Str_split({code}, {a})',
        'replaceAll': f'Str_replaceAll({code}, {a})', 'replaceFirst': f'Str_replaceFirst({code}, {a})',
        'matches': f'Str_matches({code}, {a})', 'compareToIgnoreCase': f'J2C_cmpStrIC({code}, {a})',
        'concat': f'J2C_concat({code}, {a})', 'toString': code, 'intern': code,
        'getBytes': f'Str_getBytes({code})', 'toCharArray': f'Str_toCharArray({code})',
    }
    if m == 'substring' and len(codes) == 2:
        return f'Str_sub2({code}, {codes[0]}, {codes[1]})'
    if m in ('replace',) and len(codes) == 2:
        return f'Str_replace({code}, {codes[0]}, {codes[1]})'
    translated = mp.get(m)
    return translated if translated is not None else todo('String.' + m)


def list_box(elem, code):
    return {'Integer': f'J2C_box({code})', 'Short': f'J2C_box({code})', 'Byte': f'J2C_box({code})',
            'Character': f'J2C_box({code})', 'Long': f'J2C_boxl({code})', 'Float': f'J2C_boxf({code})',
            'Double': f'J2C_boxd({code})', 'Boolean': f'J2C_boxb({code})'}.get(elem, f'(void *)({code})')


EQ_KIND = {'String': 'J2C_K_STR', 'Integer': 'J2C_K_INT', 'Short': 'J2C_K_INT', 'Byte': 'J2C_K_INT',
           'Character': 'J2C_K_INT', 'Long': 'J2C_K_LONG', 'Float': 'J2C_K_FLOAT', 'Double': 'J2C_K_DOUBLE',
           'Boolean': 'J2C_K_BOOL'}
BOX_CTYPE = {'Integer': 'int32_t', 'Short': 'int32_t', 'Byte': 'int32_t', 'Character': 'int32_t',
             'Long': 'int64_t', 'Float': 'float', 'Double': 'double', 'Boolean': 'bool'}
SET_CLASSES = {'Set', 'HashSet', 'LinkedHashSet'}


def eq_kind(t):
    """Como comparar elementos/chaves de List/Set/Map<t>: conteudo para String/Integer/..., ponteiro para o resto."""
    return EQ_KIND.get(base_of(t) if t else '', 'J2C_K_PTR')


def is_boxed_t(t):
    return bool(t) and base_of(t) in BOXES


def box_arg(elem, code, argt):
    """Valor guardado numa colecao de `elem` (Integer, Long...). O que ja e Integer/Long/... nao e embrulhado de novo
    (antes `list.add(Integer.valueOf(x))` virava J2C_box(J2C_box(x)))."""
    if elem in BOXES and is_boxed_t(argt):
        return code
    return list_box(elem, code)


def lookup_arg(elem, code, argt):
    """Argumento de busca (contains/get/remove/containsKey): primitivo vira ponteiro para um temporario
    (compound literal), sem alocar; ja objeto passa como esta."""
    if elem in BOXES and (argt in PRIM_BOX):
        ct = BOX_CTYPE[elem]
        return f'((const void *)&({ct}){{({ct})({code})}})'
    return f'((const void *)({code}))'


def note_type(jt):
    """Tipo usado so em local/cast (ex.: AudioManager, BaseAdapter): ganha typedef opaco em j2c_types.h."""
    b = base_of(jt or '')
    if b and re.fullmatch(r'[A-Za-z_]\w*', b) and b not in PRIM and b not in CLS and b != 'String':
        OPTIONAL_STUB_TYPES.add(b)


PRIM_BOX = {'int': 'Integer', 'short': 'Short', 'byte': 'Byte', 'char': 'Character', 'long': 'Long',
            'float': 'Float', 'double': 'Double', 'boolean': 'Boolean'}
BOX_PRIM = {v: k for k, v in PRIM_BOX.items()}


def list_unbox(elem, code):
    return {'Integer': f'J2C_unboxi({code})', 'Short': f'(int16_t)J2C_unboxi({code})',
            'Byte': f'(int8_t)J2C_unboxi({code})', 'Character': f'(uint16_t)J2C_unboxi({code})',
            'Long': f'J2C_unboxl({code})', 'Float': f'J2C_unboxf({code})',
            'Double': f'J2C_unboxd({code})', 'Boolean': f'J2C_unboxb({code})'}.get(elem, code)


STORE_METHODS = {'add', 'set', 'put', 'push', 'offer', 'addFirst', 'addLast', 'insert', 'putIfAbsent', 'addElement'}


def keep_str(code, jt):
    """String guardada alem do quadro (campo/static/array/colecao): sai da arena temporaria."""
    if jt == 'String' and code not in ('NULL', '""') and not code.startswith('"'):
        return f'J2C_strkeep({code})'
    return code


def container_call(code, t, m, codes, types, ctx):
    b = base_of(t)
    ga = gen_args(t)
    c = CONTAINERS[b]
    if m in STORE_METHODS and types:
        codes = [keep_str(cc, tt) for cc, tt in zip(codes, list(types) + [None] * len(codes))]
    if c == 'J2CList':
        elem = ga[0] if ga else 'Object'
        mp = {
            'add': (f'J2CList_addUniqueK({code}, {box_arg(elem, codes[0] if codes else "0", types[0] if types else None)}, {eq_kind(elem)})'
                    if b in SET_CLASSES else
                    f'J2CList_add({code}, {box_arg(elem, codes[0] if codes else "0", types[0] if types else None)})'),
            'addAll': f'J2CList_addAll({code}, {codes[0] if codes else "NULL"})',
            'size': f'J2CList_size({code})', 'isEmpty': f'(J2CList_size({code}) == 0)',
            'clear': f'J2CList_clear({code})', 'get': (list_unbox(elem, f'J2CList_get({code}, {codes[0] if codes else "0"})') if elem in BOXES else f'(({ctype(elem)})(J2CList_get({code}, {codes[0] if codes else "0"})))'),
            'remove': f'J2CList_removeObjK({code}, {lookup_arg(elem, codes[0] if codes else "NULL", types[0] if types else None)}, {eq_kind(elem)})',
            'contains': f'J2CList_containsK({code}, {lookup_arg(elem, codes[0] if codes else "NULL", types[0] if types else None)}, {eq_kind(elem)})',
            'indexOf': f'J2CList_indexOfK({code}, {lookup_arg(elem, codes[0] if codes else "NULL", types[0] if types else None)}, {eq_kind(elem)})',
            'set': f'J2CList_set({code}, {codes[0] if codes else "0"}, (void *)({box_arg(elem, codes[1], types[1] if len(types) > 1 else None) if len(codes) > 1 else "NULL"}))',
            'iterator': f'J2CList_iter({code})',
            'poll': f'J2CList_pollFirst({code})', 'pollFirst': f'J2CList_pollFirst({code})', 'removeFirst': f'J2CList_pollFirst({code})', 'pop': f'J2CList_pollFirst({code})',
            'peek': f'J2CList_peekFirst({code})', 'peekFirst': f'J2CList_peekFirst({code})', 'getFirst': f'J2CList_peekFirst({code})', 'element': f'J2CList_peekFirst({code})',
            'pollLast': f'J2CList_pollLast({code})', 'removeLast': f'J2CList_pollLast({code})', 'peekLast': f'J2CList_peekLast({code})', 'getLast': f'J2CList_peekLast({code})',
            'push': f'J2CList_addAt({code}, 0, {box_arg(elem, codes[0] if codes else "0", types[0] if types else None)})', 'addFirst': f'J2CList_addAt({code}, 0, {box_arg(elem, codes[0] if codes else "0", types[0] if types else None)})',
            'addLast': f'J2CList_add({code}, {box_arg(elem, codes[0] if codes else "0", types[0] if types else None)})', 'offer': f'J2CList_add({code}, {box_arg(elem, codes[0] if codes else "0", types[0] if types else None)})', 'offerLast': f'J2CList_add({code}, {box_arg(elem, codes[0] if codes else "0", types[0] if types else None)})',
            'toArray': f'J2CList_toArray({code})',
        }
        if m == 'remove' and types and types[0] in ('int', 'short'):
            return f'J2CList_removeAt({code}, {codes[0]})', elem
        if m == 'add' and len(codes) == 2:
            return f'J2CList_addAt({code}, {codes[0]}, (void *)({box_arg(elem, codes[1], types[1] if len(types) > 1 else None)}))', 'void'
        # get de List<Double> ja sai desembrulhado (list_unbox): o tipo e o primitivo
        ret = (BOX_PRIM.get(elem, elem) if elem in BOXES else elem) if m == 'get' else ('void' if m in ('add', 'clear', 'set', 'addAll') else 'int')
        if m in ('poll', 'pollFirst', 'removeFirst', 'pop', 'peek', 'peekFirst', 'getFirst', 'element', 'pollLast', 'removeLast', 'peekLast', 'getLast'):
            ret = elem
        if m in ('push', 'addFirst', 'addLast', 'offer', 'offerLast'):
            ret = 'void'
        if m == 'add' and b in SET_CLASSES:
            ret = 'boolean'
        if m in ('isEmpty', 'contains', 'remove') and not (m == 'remove' and types and types[0] in ('int', 'short')):
            ret = 'boolean'
        translated = mp.get(m)
        return (translated if translated is not None else todo(f'{b}.{m}')), ret
    if c == 'J2CMap':
        k = ga[0] if ga else 'Object'
        v = ga[1] if len(ga) > 1 else 'Object'
        key = lookup_arg(k, codes[0], types[0] if types else None) if codes else 'NULL'
        kk = eq_kind(k)
        pkey = f'((const void *)({box_arg(k, codes[0], types[0] if types else None)}))' if codes else 'NULL'
        pval = box_arg(v, codes[1], types[1] if len(types) > 1 else None) if len(codes) > 1 else 'NULL'
        mp = {
            'put': f'J2CMap_putK({code}, {pkey}, (void *)({pval}), {kk})',
            'get': f'(({ctype(v)})(J2CMap_get({code}, {key})))',
            'containsKey': f'J2CMap_has({code}, {key})',
            'remove': f'J2CMap_remove({code}, {key})',
            'size': f'J2CMap_size({code})', 'isEmpty': f'(J2CMap_size({code}) == 0)',
            'clear': f'J2CMap_clear({code})',
            'keySet': f'J2CMap_keys({code})', 'values': f'J2CMap_values({code})',
        }
        ret = v if m == 'get' else ('boolean' if m == 'containsKey' else 'void')
        if m == 'size':
            ret = 'int'
        translated = mp.get(m)
        return (translated if translated is not None else todo(f'{b}.{m}')), ret
    if c == 'J2CIter':
        mp = {'hasNext': f'J2CIter_hasNext({code})', 'next': f'J2CIter_next({code})'}
        translated = mp.get(m)
        return (translated if translated is not None else todo('Iterator.' + m)), 'Object'
    if c == 'J2CSB':
        # append(char/numero) precisa da funcao certa: J2CSB_append so aceita texto (um char virava ponteiro invalido)
        suf = {'char': 'C', 'int': 'I', 'short': 'I', 'byte': 'I', 'long': 'I', 'float': 'F', 'double': 'F',
               'boolean': 'B'}.get(base_of(types[0]) if types and types[0] else None, '')
        if codes and not suf and re.fullmatch(r"'(\.[^']*|[^'])'", codes[0]):
            suf = 'C'
        mp = {'append': f'J2CSB_append{suf}({code}, {codes[0] if codes else "\"\""})', 'toString': f'J2CSB_str({code})',
              'length': f'J2CSB_len({code})', 'setLength': f'J2CSB_setLen({code}, {codes[0] if codes else "0"})',
              'charAt': f'J2CSB_charAt({code}, {codes[0] if codes else "0"})'}
        translated = mp.get(m)
        # Tipo de retorno de cada metodo: append devolve o proprio builder (encadeado: a.append(x).append(y)),
        # length/charAt devolvem int/char. Antes tudo virava 'String', e o segundo append da cadeia
        # caia em metodo de String sem traducao (J2C_TODO "metodo de objeto sem tipo").
        ret_sb = {'append': 'StringBuilder', 'setLength': 'void', 'toString': 'String',
                  'length': 'int', 'charAt': 'char'}.get(m, 'String')
        return (translated if translated is not None else todo('StringBuilder.' + m)), ret_sb
    return todo('container.' + m), None


def box_call(code, b, m, codes):
    a = codes[0] if codes else '0'
    if m in ('intValue', 'longValue', 'shortValue', 'byteValue'):
        return (f'J2C_unbox_l({code})' if m == 'longValue' else f'J2C_unbox_i({code})'), 'int'
    if m == 'floatValue':
        return f'J2C_unbox_f({code})', 'float'
    if m == 'doubleValue':
        return f'J2C_unbox_d({code})', 'double'
    if m == 'booleanValue':
        return f'J2C_unbox_b({code})', 'boolean'
    if m == 'charValue':
        return f'((uint16_t)J2C_unbox_i({code}))', 'char'
    if m == 'toString':
        return f'J2C_boxstr({code})', 'String'
    if m == 'equals':
        return f'({code} == (void *)({a}))', 'boolean'
    return todo(f'{b}.{m}')


def custom_view_class(key):
    """True se a classe traduzida estende (direta ou indiretamente) android.view.View externo: o objeto vira um View
    customizado da camada de UI (ui_custom_register), desenhado pelo onDraw da classe (TournamentBracketView, SpotlightView...)."""
    seen = set()
    while key in CLS and key not in seen:
        seen.add(key)
        base = CLS[key].extends
        if not base:
            return False
        if base not in CLS:
            return base.split('.')[-1] == 'View'
        key = base
    return False


def super_call(e, ctx):
    base = CLS[ctx.cls].extends
    codes = [expr(a, ctx) for a in (e.arguments or [])]
    if not base or base not in CLS:
        if custom_view_class(ctx.cls) and e.member in ('onDraw', 'onSizeChanged', 'onMeasure', 'onLayout',
                                                       'onAttachedToWindow', 'onDetachedFromWindow'):
            return '((void)0)', 'void'   # View.onDraw etc. do Android nao desenham nada
        return t_todo(ctx, 'super sem base traduzida'), None
    owner, cands = CLS[base].find_method(e.member)
    if not cands:
        return t_todo(ctx, 'super metodo inexistente', e.member), None
    sig = pick_sig(cands, [None] * len(codes))
    return f'{sym_of(owner, e.member, cands, sig)}(self{", " if codes else ""}{", ".join(codes)})', sig['rt']


def chain(code, t, selectors, ctx):
    for s in selectors or []:
        if isinstance(s, ArraySelector):
            code = f'{code}[{expr(s.index, ctx)}]'
            t = t[:-2] if (t and t.endswith('[]')) else None
        elif isinstance(s, MemberReference):
            code, t = field_ct(code, t, s.member, ctx)
            code, t = apply_java_operators(s, code, t, ctx)
        elif isinstance(s, MethodInvocation):
            converted = [expr_ct(a, ctx) for a in (s.arguments or [])]
            codes = [value for value, _ in converted]
            types = [typ for _, typ in converted]
            code, t = method_ct(code, t, s.member, codes, types, ctx)
            code, t = apply_java_operators(s, code, t, ctx)
        else:
            return t_todo(ctx, f'seletor {type(s).__name__}'), None
    return code, t


# ---------------------------------------------------------------- comandos
LOOPS = (WhileStatement, DoStatement, ForStatement)


def stmt(s, ctx, ind):
    if s is None:
        return ''
    if isinstance(s, list):
        return ''.join(stmt(x, ctx, ind) for x in s)
    lbl = getattr(s, 'label', None)
    if not lbl:
        return stmt_plain(s, ctx, ind)
    uid = ctx.new_uid()
    ctx.labels.append((lbl, uid))
    ctx.label_depth[uid] = ctx.break_depth
    if isinstance(s, LOOPS):
        ctx.pending_uid = uid
    try:
        out = stmt_plain(s, ctx, ind)
    finally:
        ctx.pending_uid = None
        ctx.labels.pop()
    return out + '    ' * ind + f'J2C_BRK_{uid}:;\n'


def stmt_plain(s, ctx, ind):
    p = '    ' * ind
    if s is None:
        return ''
    if isinstance(s, list):
        return ''.join(stmt(x, ctx, ind) for x in s)
    if isinstance(s, BlockStatement):
        ctx.push()
        out = ''.join(stmt(x, ctx, ind) for x in (s.statements or []))
        ctx.pop()
        return f'{p}{{\n{out}{p}}}\n'
    if isinstance(s, LocalVariableDeclaration):
        out = ''
        for d in s.declarators:
            jt = jt_of_node(s.type) or 'Object'
            if d.initializer is not None and isinstance(d.initializer, ArrayInitializer):
                init = ' = ' + array_literal(d.initializer, jt, ctx)
            elif d.initializer is not None:
                init = ' = ' + expr(d.initializer, ctx)
            else:
                init = ''
            if jt == 'String' and not init:
                init = ' = NULL'
            note_type(jt)
            ctx.declare(d.name, jt)
            # Funcao com try real (setjmp): locais precisam ser volatile para manter o valor apos o longjmp.
            vol = ' volatile' if (ctx.volatile_locals and (ctx.volatile_names is None or d.name in ctx.volatile_names)) else ''
            out += f'{p}{ctype(jt)}{vol} {c_ident(d.name)}{init};\n'
        return out
    if isinstance(s, StatementExpression):
        return f'{p}{expr(s.expression, ctx)};\n'
    if isinstance(s, IfStatement):
        out = f'{p}if ({expr(s.condition, ctx)}) {{\n' + stmt(s.then_statement, ctx, ind + 1) + f'{p}}}'
        if s.else_statement is not None:
            if isinstance(s.else_statement, IfStatement):
                out += ' else ' + stmt(s.else_statement, ctx, ind).lstrip()
            else:
                out += ' else {\n' + stmt(s.else_statement, ctx, ind + 1) + f'{p}}}\n'
            return out
        return out + '\n'
    if isinstance(s, (WhileStatement, DoStatement, ForStatement, SwitchStatement)):
        loop = not isinstance(s, SwitchStatement)
        ctx.break_depth += 1
        ctx.cont_depth += 1 if loop else 0
        try:
            if isinstance(s, WhileStatement):
                uid = take_uid(ctx)
                return f'{p}while ({expr(s.condition, ctx)}) {{\n' + stmt(s.body, ctx, ind + 1) + cont_label(uid, ind) + f'{p}}}\n'
            if isinstance(s, DoStatement):
                uid = take_uid(ctx)
                return f'{p}do {{\n' + stmt(s.body, ctx, ind + 1) + cont_label(uid, ind) + f'{p}}} while ({expr(s.condition, ctx)});\n'
            if isinstance(s, ForStatement):
                return for_stmt(s, ctx, ind)
            return switch_stmt(s, ctx, ind)
        finally:
            ctx.break_depth -= 1
            ctx.cont_depth -= 1 if loop else 0
    if isinstance(s, ReturnStatement):
        if not ctx.active_resources and not ctx.try_stack:
            return f'{p}return {expr(s.expression, ctx)};\n' if s.expression is not None else f'{p}return;\n'
        out = ''
        if s.expression is not None:
            uid = ctx.new_uid()
            temp = f'j2c_return_{uid}'
            out += f'{p}{ctype(ctx.return_type)} {temp} = {expr(s.expression, ctx)};\n'
        out += resource_close_lines(ctx, ind)
        out += unwind_lines(ctx, ind, lambda e: True)
        out += f'{p}return {temp};\n' if s.expression is not None else f'{p}return;\n'
        return out
    if isinstance(s, BreakStatement):
        if not s.goto:
            return unwind_lines(ctx, ind, lambda e: e['bdepth'] >= ctx.break_depth > 0) + f'{p}break;\n'
        uid = ctx.find_label(s.goto)
        if not uid:
            return todo_line(ctx, ind, 'break rotulado')
        ld = ctx.label_depth.get(uid, 0)
        return unwind_lines(ctx, ind, lambda e: e['bdepth'] > ld) + f'{p}goto J2C_BRK_{uid};\n'
    if isinstance(s, ContinueStatement):
        if not s.goto:
            return unwind_lines(ctx, ind, lambda e: e['cdepth'] >= ctx.cont_depth > 0) + f'{p}continue;\n'
        uid = ctx.find_label(s.goto)
        if not uid:
            return todo_line(ctx, ind, 'continue rotulado')
        ld = ctx.label_depth.get(uid, 0)
        return unwind_lines(ctx, ind, lambda e: e['bdepth'] > ld) + f'{p}goto J2C_CONT_{uid};\n'
    if isinstance(s, TryStatement) and try_is_real(s):
        return try_real(s, ctx, ind)
    if isinstance(s, TryStatement):
        # Nenhuma operacao do corpo lanca no runtime C (analise throw_sites): os catch sao inalcancaveis.
        fin = getattr(s, 'finally_block', None)
        out = p + '/* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */\n'
        if fin is not None:
            ctx.try_stack.append({'frame': None, 'fin': fin, 'bdepth': ctx.break_depth, 'cdepth': ctx.cont_depth})
        resources = []
        if s.resources:
            ctx.push()
            out += p + '{\n'
            for resource in s.resources:
                name = getattr(resource, 'name', None)
                jt = jt_of_node(getattr(resource, 'type', None)) or 'Object'
                if not name:
                    out += '    ' * (ind + 1) + t_todo(ctx, 'recurso try sem nome/tipo') + ';\n'
                    continue
                init = expr(getattr(resource, 'value', None), ctx)
                cname = c_ident(name)
                out += '    ' * (ind + 1) + f'{ctype(jt)} {cname} = {init};\n'
                ctx.declare(name, jt)
                item = (RESOURCE_CLOSE.get(base_of(jt)), cname, jt)
                resources.append(item)
                ctx.active_resources.append(item)
            out += stmt(s.block, ctx, ind + 1)
            out += resource_close_lines(ctx, ind + 1, resources)
            if resources:
                del ctx.active_resources[-len(resources):]
            ctx.pop()
            out += p + '}\n'
        else:
            out += stmt(s.block, ctx, ind)
        if fin is not None:
            ctx.try_stack.pop()
            out += stmt(fin, ctx, ind)
        return out
    if isinstance(s, ThrowStatement):
        # throw: longjmp ate o try que captura; sem nenhum, segue (comportamento das rodadas anteriores).
        ret = 'return;' if ctx.return_type in (None, 'void') else f'return ({ctype(ctx.return_type)})0;'
        if ctx.try_stack or ctx.active_resources:
            ret = '{ ' + resource_close_lines(ctx, 0).replace('\n', ' ') + unwind_lines(ctx, 0, lambda e: True).replace('\n', ' ') + ret + ' }'
        return f'{p}if (!J2C_throw((void *)({expr(s.expression, ctx)}))) {ret}   /* ninguem captura: sai como o Java (sem o crash) */\n'
    if isinstance(s, SynchronizedStatement):
        return stmt(s.block, ctx, ind)
    if isinstance(s, AssertStatement):
        return ''
    if isinstance(s, ExplicitConstructorInvocation):
        return f'{p}/* this(...) */\n'
    return todo_line(ctx, ind, type(s).__name__)


def for_stmt(s, ctx, ind):
    p = '    ' * ind
    uid = take_uid(ctx)
    c = s.control
    if isinstance(c, EnhancedForControl):
        it, iterable_type = expr_ct(c.iterable, ctx)
        t = iterable_type or ''
        # EnhancedForControl.var e uma VariableDeclaration, nao um declarador;
        # o nome fica em var.declarators[0].name (javalang 0.13).
        declaration = c.var
        declarators = getattr(declaration, 'declarators', None) or []
        if len(declarators) != 1:
            return todo_line(ctx, ind, 'for-each sem declarador unico')
        declarator = declarators[0]
        jt = jt_of_node(declaration.type) or 'Object'
        jt += '[]' * len(getattr(declarator, 'dimensions', None) or [])
        var = declarator.name
        cvar = c_ident(var)
        idx = f'j2c_i{uid}'
        if it.startswith('Str_toCharArray(') and not t.endswith('[]'):
            # v030_1: for (char c : s.toCharArray()) -> array uma unica vez, depois laco indexado
            arr = f'j2c_arr{uid}'
            head = (f'{p}{{ uint16_t *{arr} = {it};\n'
                    f'{p}for (int32_t {idx} = 0; {idx} < (int32_t)J2C_ALEN({arr}); {idx}++) {{\n'
                    f'{p}    {ctype(jt)} {cvar} = ({ctype(jt)}){arr}[{idx}];\n')
            ctx.push(); ctx.declare(var, jt)
            body = stmt(s.body, ctx, ind + 1)
            ctx.pop()
            return head + body + cont_label(uid, ind + 1) + f'{p}}} }}\n'
        if t.endswith('[]'):
            head = f'{p}for (int32_t {idx} = 0; {idx} < (int32_t)J2C_ALEN({it}); {idx}++) {{\n{p}    {ctype(jt)} {cvar} = {it}[{idx}];\n'
        else:
            head = f'{p}for (int32_t {idx} = 0; {idx} < J2CList_size({it}); {idx}++) {{\n{p}    {ctype(jt)} {cvar} = ({ctype(jt)})J2CList_get({it}, {idx});\n'
        ctx.push(); ctx.declare(var, jt)
        body = stmt(s.body, ctx, ind + 1)
        ctx.pop()
        return head + body + cont_label(uid, ind + 1) + f'{p}}}\n'
    ctx.push()
    init = ''
    if isinstance(c.init, VariableDeclaration):
        parts = []
        for d in c.init.declarators:
            jt = jt_of_node(c.init.type) or 'int'
            ctx.declare(d.name, jt)
            parts.append(f'{ctype(jt)} {c_ident(d.name)} = {expr(d.initializer, ctx) if d.initializer is not None else "0"}')
        init = ', '.join(parts)
    elif c.init is not None:
        init = ', '.join(expr(x, ctx) for x in (c.init if isinstance(c.init, list) else [c.init]))
    cond = expr(c.condition, ctx) if c.condition is not None else ''
    upd = ', '.join(expr(x, ctx) for x in (c.update or []))
    body = stmt(s.body, ctx, ind + 1) + cont_label(uid, ind)
    ctx.pop()
    return f'{p}for ({init}; {cond}; {upd}) {{\n' + body + f'{p}}}\n'


# C99: label seguido de declaracao (ex.: "case 2:\n float dx = ...;") e erro de compilacao
# ("expected expression"). Emite uma instrucao vazia antes da 1a declaracao do case.
_DECL_RE = re.compile(r'^(?:(?:const|volatile|static|unsigned|signed)\s+)*[A-Za-z_]\w*(?:\s*\*+\s*|\s+)[\w\s\*]*?\w+\s*(?:=|;)')
_NOT_DECL = {'return', 'goto', 'break', 'continue', 'case', 'default', 'if', 'else', 'while', 'for', 'do', 'switch'}


def case_stmts(stmts, ctx, ind):
    out = ''
    for k, st in enumerate(stmts):
        code = stmt(st, ctx, ind)
        if k == 0 and code.strip():
            first = code.lstrip().split()[0]
            if first not in _NOT_DECL and _DECL_RE.match(code.lstrip()):
                lead = code[:len(code) - len(code.lstrip())]
                out += lead + ';\n'
        out += code
    return out


def close_switch_body(out, p):
    """C nao aceita label (case/default) imediatamente antes de '}': acrescenta 'break;' (equivale ao fim do switch Java)."""
    for line in reversed(out.rstrip('\n').split('\n')):
        t = line.strip()
        if not t or t.startswith('//') or (t.startswith('/*') and t.endswith('*/')):
            continue
        if re.match(r'^(case\b.*|default)\s*:$', t):
            return out + f'{p}    break;\n'
        break
    return out


def switch_stmt(s, ctx, ind):
    p = '    ' * ind
    e, t = expr_ct(s.expression, ctx)
    if t == 'String':
        uid = ctx.new_uid()
        sw = f'j2c_switch_string_{uid}'
        ix = f'j2c_switch_index_{uid}'
        labels = []
        for case in s.cases:
            for lb in (case.case or []):
                value = switch_case_code(lb, t, ctx)
                if value not in labels:
                    labels.append(value)
        out = f'{p}{{\n{p}    const char *{sw} = {e};\n{p}    int32_t {ix} = -1;\n'
        for i, value in enumerate(labels):
            out += f'{p}    if ({sw} && strcmp({sw}, {value}) == 0) {ix} = {i};\n'
        out += f'{p}    switch ({ix}) {{\n'
        idx = 0
        for case in s.cases:
            for lb in (case.case or []):
                value = switch_case_code(lb, t, ctx)
                out += f'{p}    case {labels.index(value)}:\n'
            if not case.case:
                out += f'{p}    default:\n'
            out += case_stmts(case.statements or [], ctx, ind + 2)
        return close_switch_body(out, p + '    ') + f'{p}    }}\n{p}}}\n'
    out = f'{p}switch ({e}) {{\n'
    for case in s.cases:
        for lb in (case.case or []):
            out += f'{p}case {switch_case_code(lb, t, ctx)}:\n'
        if not case.case:
            out += f'{p}default:\n'
        out += case_stmts(case.statements or [], ctx, ind + 1)
    return close_switch_body(out, p) + f'{p}}}\n'


def switch_case_code(lb, switch_type, ctx):
    """Inline enum ordinals and primitive/string constant fields in C case labels."""
    if isinstance(lb, (MemberReference, str)):
        name = lb.member if isinstance(lb, MemberReference) else lb.split('.')[-1]
        qualifier = lb.qualifier if isinstance(lb, MemberReference) else (lb.rsplit('.', 1)[0] if '.' in lb else '')
        enum_key = byname(base_of(switch_type or ''))
        if enum_key in CLS and CLS[enum_key].is_enum:
            owner, f = CLS[enum_key].find_field(name)
            if f and f[2] and isinstance(f[3], int):
                return str(f[3])
        candidates = []
        if qualifier:
            q = qualifier.split('.')[-1]
            key = byname(q, q)
            if key in CLS:
                candidates.append(CLS[key])
        candidates.append(CLS[ctx.cls])
        for candidate in candidates:
            owner, f = candidate.find_field(name)
            if f and f[2] and isinstance(f[3], Literal):
                return expr(f[3], ctx)
        # Nested enum type names may be elided by the Java switch syntax.
        for candidate in CLS.values():
            if candidate.is_enum:
                owner, f = candidate.find_field(name)
                if f and isinstance(f[3], int):
                    return str(f[3])
        # javalang represents Java's unqualified case identifiers as plain str;
        # resolve static literal constants in the enclosing type as a fallback.
        for candidate in CLS.values():
            owner, f = candidate.find_field(name)
            if f and f[2] and isinstance(f[3], Literal):
                return expr(f[3], ctx)
    return expr(lb, ctx)


def take_uid(ctx):
    uid = ctx.pending_uid
    ctx.pending_uid = None
    return uid


def cont_label(uid, ind):
    return ('    ' * ind) + f'J2C_CONT_{uid}:;\n' if uid else ''


def todo_line(ctx, ind, why):
    return '    ' * ind + t_todo(ctx, 'comando ' + why) + ';\n'


def resource_close_lines(ctx, ind, resources=None):
    p = '    ' * ind
    out = ''
    for closer, cname, jt in reversed(ctx.active_resources if resources is None else resources):
        if closer:
            out += f'{p}{closer}({cname});\n'
        else:
            out += p + t_todo(ctx, 'close de recurso sem stub', jt) + ';\n'
    return out


def unwind_lines(ctx, ind, pred):
    """Saida antecipada (return/break/continue/throw nao capturado) de dentro de try: desempilha os quadros
    e roda os finally, do mais interno para o mais externo, como o Java."""
    p = '    ' * ind
    out = ''
    saved = list(ctx.try_stack)
    for k in range(len(saved) - 1, -1, -1):
        e = saved[k]
        if not pred(e):
            break
        if e['frame']:
            out += f'{p}J2C_ex_pop(&{e["frame"]});\n'
        if e['fin'] is not None:
            ctx.try_stack = saved[:k]          # um return dentro do finally nao volta a este quadro
            out += stmt(e['fin'], ctx, ind)
    ctx.try_stack = saved
    return out


def try_real(s, ctx, ind):
    """try/catch/finally com setjmp (j2c_except.h). Estrutura gerada:
        { J2CExFrame f; J2C_ex_push(&f, tipos, n);
          if (setjmp(f.jb) == 0) { corpo; J2C_ex_pop(&f); }
          else { void *e = f.exc; if (J2C_ex_is(e, T1)) { catch1 } else ... else { finally; relanca } }
          finally }"""
    p = '    ' * ind
    q = '    ' * (ind + 1)
    uid = ctx.new_uid()
    frame, tbl, ev = f'j2c_tf{uid}', f'j2c_tc{uid}', f'j2c_te{uid}'
    fin = getattr(s, 'finally_block', None)
    catches = []                                   # (tipos, no do catch)
    for c in (s.catches or []):
        tys = list(getattr(c.parameter, 'types', None) or []) or [jt_of_node(getattr(c.parameter, 'type', None)) or 'Throwable']
        catches.append(([exc_simple(t) for t in tys], c))
    ids = [exc_id(t) for tys, _ in catches for t in tys]
    if fin is not None:
        ids.append('J2C_EX_Throwable')             # o finally roda tambem quando a excecao so passa por aqui
    out = f'{p}{{\n{q}J2CExFrame {frame};\n{q}static const int32_t {tbl}[] = {{ {", ".join(ids)} }};\n'
    out += f'{q}J2C_ex_push(&{frame}, {tbl}, {len(ids)});\n{q}if (setjmp({frame}.jb) == 0) {{\n'
    ctx.try_stack.append({'frame': frame, 'fin': fin, 'bdepth': ctx.break_depth, 'cdepth': ctx.cont_depth})
    body = ''
    resources = []
    if s.resources:
        ctx.push()
        for resource in s.resources:
            name = getattr(resource, 'name', None)
            jt = jt_of_node(getattr(resource, 'type', None)) or 'Object'
            if not name:
                body += '    ' * (ind + 2) + t_todo(ctx, 'recurso try sem nome/tipo') + ';\n'
                continue
            cname = c_ident(name)
            body += '    ' * (ind + 2) + f'{ctype(jt)} {cname} = {expr(getattr(resource, "value", None), ctx)};\n'
            ctx.declare(name, jt)
            item = (RESOURCE_CLOSE.get(base_of(jt)), cname, jt)
            resources.append(item)
            ctx.active_resources.append(item)
    body += stmt(s.block, ctx, ind + 2)
    if s.resources:
        body += resource_close_lines(ctx, ind + 2, resources)
        if resources:
            del ctx.active_resources[-len(resources):]
        ctx.pop()
    ctx.try_stack.pop()
    out += body + f'{q}    J2C_ex_pop(&{frame});\n{q}}} else {{\n{q}    void *{ev} = {frame}.exc;\n'
    # Dentro dos catch o quadro ja saiu da pilha; um return ali ainda precisa rodar o finally.
    if fin is not None:
        ctx.try_stack.append({'frame': None, 'fin': fin, 'bdepth': ctx.break_depth, 'cdepth': ctx.cont_depth})
    first = True
    for tys, c in catches:
        cond = ' || '.join(f'J2C_ex_is({ev}, {exc_id(t)})' for t in tys)
        ctx.push()
        ctx.declare(c.parameter.name, 'Throwable')
        cbody = f'{"    " * (ind + 3)}void * {c_ident(c.parameter.name)} = {ev};\n'
        cbody += f'{"    " * (ind + 3)}(void){c_ident(c.parameter.name)};\n'
        cbody += stmt(c.block, ctx, ind + 3)
        ctx.pop()
        out += f'{q}    {"if" if first else "} else if"} ({cond}) {{\n{cbody}'
        first = False
    if fin is not None:
        ctx.try_stack.pop()
        # Nenhum catch pegou: roda o finally e relanca para o try de fora (ou segue, se ninguem captura).
        rethrow = (stmt(fin, ctx, ind + 3) + f'{"    " * (ind + 3)}j2c_tr{uid} = 1;\n'
                   + f'{"    " * (ind + 3)}J2C_throw({ev});\n')
        out += (f'{q}    }} else {{\n' if not first else f'{q}    {{\n') + rethrow
        first = False
    if not first:
        out += f'{q}    }}\n'
    out += f'{q}}}\n'
    if fin is not None:
        out += f'{q}if (!j2c_tr{uid}) {{\n' + stmt(fin, ctx, ind + 2) + f'{q}}}\n'
        out = out.replace(f'{q}J2CExFrame {frame};\n', f'{q}J2CExFrame {frame};\n{q}volatile int j2c_tr{uid} = 0;\n', 1)
    out += f'{p}}}\n'
    return out


# ---------------------------------------------------------------- geracao
def class_header_name(key):
    """Nome seguro do header gerado para uma classe.

    A classe Java legada `string` gera naturalmente PORT_C/string.h. Como o
    diretório PORT_C entra antes do SDK nos includes do PSP, isso sombreia o
    header C padrão <string.h> e remove todas as declarações de memcpy/strlen.
    Mantemos o nome C da classe, mas usamos um nome de arquivo não conflitante.
    """
    return 'j2c_string_class.h' if key == 'string' else f'{key}.h'


def gen_class(info, outdir):
    global CUR_FILE
    CUR_FILE = info.file
    key = info.key
    fields = info.all_fields()
    root = info.extends is None
    hdr = [f'/* j2c v4: {info.simple} (de {os.path.basename(info.file)}) */',
           f'#ifndef J2C_{key.upper()}_H', f'#define J2C_{key.upper()}_H', '']
    hdr.append(f'typedef struct {key} {{')
    # Layout compativel com a classe-base (heranca por prefixo): __cls sempre primeiro, depois os campos
    # herdados na mesma ordem da base e so entao os proprios. Antes a subclasse nao tinha __cls e todos os
    # campos herdados ficavam deslocados 4 bytes quando um metodo da base recebia a subclasse.
    hdr.append('    int32_t __cls;')
    inherited = CLS[info.extends].all_fields() if (info.extends and info.extends in CLS) else []
    inh_names = {n for n, _, _ in inherited}
    for n, jt, ct in fields:
        if n in inh_names:
            hdr.append(f'    {ct} {c_ident(n)};')
    if info.inner_nonstatic and info.outer_key:
        hdr.append(f'    {info.outer_key} *j2c_outer;')
    for n, jt, ct in fields:
        if n not in inh_names:
            hdr.append(f'    {ct} {c_ident(n)};')
    hdr.append(f'}} {key};')
    hdr.append('')
    for n, (jt, ct, st, _init) in info.fields.items():
        if st:
            hdr.append(f'extern {ct} {key}_{n};')
    hdr.append('')
    protos = []
    src = [f'/* j2c v4: {key} */', '#include "j2c_all.h"', '']
    for n, (jt, ct, st, init) in info.fields.items():
        if st:
            src.append(f'{ct} {key}_{n};')
    # construtores
    ctors = info.ctors or [None]
    for i, c in enumerate(ctors):
        params = []
        ctx = Ctx(info, False)
        if c:
            for q in c['node'].parameters:
                jt = jt_of_node(q.type) or 'Object'
                ctx.declare(q.name, jt)
                params.append(f'{ctype(jt)} {c_ident(q.name)}')
        nm = f'{key}___init' if len(ctors) == 1 else f'{key}___init__{i}'
        protos.append(f'void {nm}({key} *self{", " if params else ""}{", ".join(params)});')
        body = ''
        if c:
            try:
                body = stmt(c['node'].body, ctx, 1) if c['node'].body else ''
            except Exception as ex:
                body = todo_line(ctx, 1, f'tradutor: {type(ex).__name__}')
        src.append(f'void {nm}({key} *self{", " if params else ""}{", ".join(params)}) {{\n'
                   f'    if (!self) return;\n' + body + '}\n')
        newp = []
        if info.inner_nonstatic and info.outer_key:
            newp.append(f'{info.outer_key} *j2c_outer')
        caps = getattr(info, 'captures', None) or []
        for n, jt in caps:                       # classe anonima/lambda: locais capturados do metodo
            newp.append(f'{ctype(jt)} j2c_cap_{c_ident(n)}')
        for q in (c['node'].parameters if c else []):
            jt = jt_of_node(q.type) or 'Object'
            newp.append(f'{ctype(jt)} {c_ident(q.name)}')
        args = ', '.join(c_ident(q.name) for q in (c['node'].parameters if c else []))
        nm2 = f'{key}_new' if len(ctors) == 1 else f'{key}_new__{i}'
        protos.append(f'{key} *{nm2}({", ".join(newp) if newp else "void"});')
        inits = ''
        for n, (jt, ct, st, ini) in info.fields.items():
            if not st and ini is not None and not isinstance(ini, ArrayInitializer):
                inits += f'    self->{c_ident(n)} = {keep_str(expr(ini, Ctx(info, False)), jt)};\n'
        outer_init = '    self->j2c_outer = j2c_outer;\n' if info.inner_nonstatic and info.outer_key else ''
        for n, jt in caps:
            outer_init += f'    self->{c_ident(n)} = {keep_str("j2c_cap_" + c_ident(n), jt)};\n'
        reg = ''
        if custom_view_class(key):
            _, dc = info.find_method('onDraw')
            draw = next((sym_of(info, 'onDraw', dc, s_) for s_ in (dc or []) if len(s_['p']) == 1 and not s_['static']), None)
            reg = f'    ui_custom_register(self, {"(UiCustomDraw)" + draw if draw else "NULL"});   /* extends View: View customizado */\n'
        src.append(f'{key} *{nm2}({", ".join(newp) if newp else "void"}) {{\n'
                   f'    {key} *self = ({key} *)J2C_OBJECT_CALLOC(1, sizeof({key}));\n'
                   f'    if (!self) return NULL;\n'
                   + '    self->__cls = ' + key + '_CLSID;\n' + reg + outer_init + inits +
                   f'    {nm}(self{", " if args else ""}{args});\n    return self;\n}}\n')
    # metodos
    for mname, cands in info.methods.items():
        for sig in cands:
            node = sig['node']
            ctx = Ctx(info, sig['static'])
            ctx.return_type = sig['rt']
            ctx.volatile_locals = has_real_try(node.body)
            ctx.volatile_names = try_modified_locals(node.body) if ctx.volatile_locals else None
            params = []
            dparams = []          # na definicao: parametros modificados dentro de try real ficam volatile
            for q in node.parameters:
                jt = jt_of_node(q.type) or 'Object'
                ctx.declare(q.name, jt)
                params.append(f'{ctype(jt)} {c_ident(q.name)}')
                vol = ' volatile' if (ctx.volatile_names and q.name in ctx.volatile_names) else ''
                dparams.append(f'{ctype(jt)}{vol} {c_ident(q.name)}')
            if not sig['static']:
                params.insert(0, f'{key} *self')
                dparams.insert(0, f'{key} *self')
            rt = ctype(sig['rt'])
            sym = sym_of(info, mname, cands, sig)
            protos.append(f'{rt} {sym}({", ".join(params) if params else "void"});')
            try:
                body = stmt(node.body, ctx, 1) if node.body else ''
            except Exception as ex:
                body = todo_line(ctx, 1, f'tradutor: {type(ex).__name__}: {str(ex)[:50]}')
            status = 'parcial' if ctx.todo else ('revisar' if ctx.review else 'completo')
            REPORT.append((key, mname, status, len(ctx.todo)))
            src.append(f'/* {status}: {len(ctx.todo)} TODO */\n{rt} {sym}({", ".join(dparams) if dparams else "void"}) {{\n'
                       + body + '}\n')
    # inicializador estatico: campos static com valor (v030_1) e blocos static
    if info.static_inits or info.static_field_inits:
        protos.append(f'void {key}__clinit(void);')
        body = ''
        ctx = Ctx(info, True)
        for fname_, ftype_, finit in info.static_field_inits:
            sym_ = f'{key}_{fname_}'
            if isinstance(finit, ArrayInitializer):
                val_ = array_literal(finit, ftype_[:-2], ctx)
            else:
                val_, _vt = expr_ct(finit, ctx)
                if ftype_.endswith('[]') and val_ == 'NULL':
                    val_ = 'NULL'
            body += f'    {sym_} = {keep_str(val_, ftype_)};\n'
        for si in info.static_inits:
            body += stmt(si.block, ctx, 1)
        src.append(f'void {key}__clinit(void) {{\n{body}}}\n')
        CLINIT_KEYS.append(key)
    hdr += protos + ['#endif']
    os.makedirs(outdir, exist_ok=True)
    with open(os.path.join(outdir, class_header_name(key)), 'w', encoding='utf-8') as header_file:
        header_file.write('\n'.join(hdr) + '\n')
    with open(os.path.join(outdir, f'{key}.c'), 'w', encoding='utf-8') as source_file:
        source_file.write('\n'.join(src) + '\n')


def _cast(to_t, frm_t, expr_):
    tp, fp = '*' in to_t, '*' in (frm_t or '')
    if tp == fp:
        return f'({to_t})({expr_})'
    if tp:
        return f'({to_t})(intptr_t)({expr_})'
    if to_t in ('float', 'double'):
        return '0'
    return f'({to_t})(intptr_t)({expr_})'


def gen_dispatch():
    """Despachantes virtuais j2c_virt_<m>_<n>(self, ...) (switch no __cls) e trampolins de callback
    j2c_tramp_<Typedef>_<m>_<n>(params C..., void *user) que chamam o despachante com o objeto em `user`."""
    hdr, src = ['', '/* despacho virtual e trampolins de callback (j2c.py gen_dispatch) */'], ['']
    sigs = {}
    for key in sorted(VIRT_REQ):
        m, n = key[0], key[1]
        # classes com '$' (touhouflowerstap$1...) nao entram no build (ver Makefiles)
        impls = [x for x in implementers(m, n, key[2] if len(key) == 3 else None)
                 if not x[0].abstract and '$' not in x[0].key and '$' not in x[1].key]
        name = virt_name(key)
        if not impls:
            hdr.append(f'int64_t {name}();              /* sem implementacao traduzida: devolve 0 */')
            src.append(f'int64_t {name}() {{ return 0; }}')
            sigs[key] = ('int64_t', None)
            continue
        base = impls[0][2]
        rt = ctype(base['rt'])
        ptypes = [ctype(p) for p in base['p']]
        params = ', '.join(['void *self'] + [f'{t} a{i}' for i, t in enumerate(ptypes)])
        hdr.append(f'{rt} {name}({params});')
        sigs[key] = (rt, ptypes)
        body = [f'{rt} {name}({params}) {{', '    switch (self ? *(const int32_t *)self : 0) {']
        for info, owner, sig, cands in impls:
            call_args = [f'({owner.key} *)self'] + [_cast(ctype(sig['p'][i]), ptypes[i], f'a{i}') for i in range(n)]
            call = f'{sym_of(owner, m, cands, sig)}({", ".join(call_args)})'
            if rt == 'void':
                body.append(f'    case {info.key}_CLSID: {call}; return;')
            elif ctype(sig['rt']) == 'void':
                body.append(f'    case {info.key}_CLSID: {call}; return ({rt})0;')
            else:
                body.append(f'    case {info.key}_CLSID: return {_cast(rt, ctype(sig["rt"]), call)};')
        body.append('    default: break;')
        body.append('    }')
        if rt != 'void':
            body.append(f'    return ({rt})0;')
        body.append('}')
        src += body
    for (td, m, k) in sorted(TRAMP_REQ):
        ret, cps = CALLBACK_SIG.get(td, ('void', ['void *user']))
        name = f'j2c_tramp_{td}_{c_ident(m)}_{k}'
        cparams = [f'{re.sub(r"[A-Za-z_]\w*\s*$", "", p).strip() or p} c{i}' for i, p in enumerate(cps[:-1])] + ['void *user']
        ctypes_ = [re.sub(r'[A-Za-z_]\w*\s*$', '', p).strip() or p for p in cps[:-1]]
        drt, dpt = sigs.get((m, k), ('void', None))
        args = ['user']
        for i in range(k):
            if dpt is None:
                break
            args.append(_cast(dpt[i], ctypes_[i], f'c{i}') if i < len(ctypes_) else f'({dpt[i]})0')
        call = f'j2c_virt_{c_ident(m)}_{k}({", ".join(args)})'
        if (m, k) == ('onItemClick', 3):                 # (parent, view, position, id = position)
            drt, dpt = sigs.get((m, 4), ('void', None))
            args = ['user'] + ([_cast(dpt[i], ctypes_[min(i, 2)], f'c{min(i, 2)}') for i in range(4)] if dpt else [])
            call = f'j2c_virt_{c_ident(m)}_4({", ".join(args)})'
        hdr.append(f'{ret} {name}({", ".join(cparams)});')
        if ret == 'void':
            src.append(f'{ret} {name}({", ".join(cparams)}) {{ {call}; }}')
        elif drt == 'void':
            src.append(f'{ret} {name}({", ".join(cparams)}) {{ {call}; return ({ret})0; }}')
        else:
            src.append(f'{ret} {name}({", ".join(cparams)}) {{ return {_cast(ret, drt, call)}; }}')
    return hdr, src


def write_globals(outdir):
    names = sorted(CLS)
    # ids de classe + pai (para instanceof)
    ids = [f'/* j2c v4: ids de classe para instanceof */', '#ifndef J2C_CLS_H', '#define J2C_CLS_H', '']
    for i, n in enumerate(names):
        ids.append(f'#define {n}_CLSID {i + 1}')
    ids.append('')
    ids.append('int32_t J2C_cls_parent(int32_t id);')
    ids.append('bool J2C_isinst(const void *obj, int32_t id);')
    dh, dsrc = gen_dispatch()
    ids += dh
    ids.append('#endif')
    with open(os.path.join(outdir, 'j2c_cls.h'), 'w', encoding='utf-8') as output_file:
        output_file.write('\n'.join(ids) + '\n')
    cs = ['#include "j2c_all.h"', '', 'static const int32_t j2c_parent[] = {']
    cs.append('    0,'.join(['']))
    arr = ['0']
    for n in names:
        p = CLS[n].extends
        arr.append(str(names.index(p) + 1) if p in CLS else '0')
    cs = ['#include "j2c_all.h"', '', 'static const int32_t j2c_parent[] = {' + ', '.join(arr) + '};',
          'int32_t J2C_cls_parent(int32_t id) { return (id > 0 && id < (int32_t)(sizeof(j2c_parent) / sizeof(int32_t))) ? j2c_parent[id] : 0; }',
          'bool J2C_isinst(const void *obj, int32_t id) {',
          '    if (!obj) return false;',
          '    int32_t c = *(const int32_t *)obj;',
          '    for (int32_t i = 0; i < 64 && c; i++) { if (c == id) return true; c = J2C_cls_parent(c); }',
          '    return false;',
          '}'] + dsrc
    with open(os.path.join(outdir, 'j2c_cls.c'), 'w', encoding='utf-8') as output_file:
        output_file.write('\n'.join(cs) + '\n')
    # tipos externos
    lines = ['/* j2c v4: tipos do projeto e externos */', '#ifndef J2C_TYPES_H', '#define J2C_TYPES_H',
             '#include <stdint.h>', '#include <stdbool.h>', '#include "j2c_runtime.h"', '']
    for n in names:
        lines.append(f'typedef struct {n} {n};')
    lines.append('')
    referenced = set()
    for info in CLS.values():
        for jt, ct, st, ini in info.fields.values():
            referenced.add(base_of(jt))
        for cands in info.methods.values():
            for sg in cands:
                referenced.add(base_of(sg['rt']))
                for q in sg['p']:
                    referenced.add(base_of(q))
        for c in info.ctors:
            for q in c['p']:
                referenced.add(base_of(q))
    known_ext = set(EXTTYPES) | SHIM_TYPES | COMPAT_TYPES
    for t in sorted(x for x in referenced if x):
        if t in ('AlertDialog.Builder', 'Notification.Builder', 'AudioAttributes.Builder'):
            continue
        if t in CLS or t in PRIM or t in ('String', 'void', 'null', 'Object') or t in CONTAINERS or t in BOXES:
            continue
        if t in known_ext:
            continue
        lines.append(f'typedef struct {t} {t};')
    for t in sorted(OPTIONAL_STUB_TYPES):
        if t not in CLS and t not in known_ext and t not in PRIM:
            lines.append(f'typedef struct {t} {t};')
    lines.append('#endif')
    with open(os.path.join(outdir, 'j2c_types.h'), 'w', encoding='utf-8') as output_file:
        output_file.write('\n'.join(lines) + '\n')
    allh = ['#ifndef J2C_ALL_H', '#define J2C_ALL_H', '#include "j2c_runtime.h"', '#include "j2c_except.h"', '#include "android_psp.h"',
            '#include "jdk_shim.h"', '#include "j2c_types.h"', '#include "j2c_cls.h"']
    allh += [f'#include "{class_header_name(n)}"' for n in names]
    # v030_1: ponto unico de inicializacao estatica. Chamar uma vez no inicio (game_main), antes de qualquer uso.
    allh.append('static inline void j2c_clinit_all(void) {')
    for k_ in sorted(set(CLINIT_KEYS)):
        allh.append(f'    {k_}__clinit();')
    allh.append('}')
    allh.append('#endif')
    with open(os.path.join(outdir, 'j2c_all.h'), 'w', encoding='utf-8') as output_file:
        output_file.write('\n'.join(allh) + '\n')


def normalize_generated(outdir):
    """Repara construcoes Java sem equivalente direto em C apos a geracao."""
    fixes = {
        'AlphaDecoder.c': [
            (r'J2C_TODO\([^)]*Image\.getPlanes[^)]*\)\[0\]', '(Plane *)0'),
            (r'Thread_new\(self, "AlphaDecoder"\)', 'Thread_new((Task)AlphaDecoder_run, self)'),
        ],
        'AndroidData.c': [(r'J2C_TODO\([^)]*getExternalMediaDirs[^)]*\)\[0\]', '(File *)0'), (r'AndroidData_startActivity\(self, i\)', 'AndroidData_startActivity(self)')],
        'ClickEvent_2.c': [(r'J2C_TODO\([^)]*ALL_CATALOG[^)]*\)\[pos\]', '(CatalogEntry *)0'), (r'\(txt \+= ([^;]+)\)', r'(txt = \1)')],
        'DacParser_2.c': [(r'AnoInstance_addLink\(self->currentAno, bx, by, flag, ano12\)', 'AnoInstance_addLink(self->currentAno, bx, by, 0, flag, 0, ano12)')],
        'DumpMigrator.c': [(r'Str_len\(name\) - "\.xxx\.txt"', 'Str_len(name) - Str_len(".xxx.txt")')],
        'ExtraModes.c': [(r'fmax\(0, fmin\(stage, \(J2C_ALEN\(ExtraModes_opponents\) - 1\)\)\)', '(int32_t)fmax(0, fmin(stage, (J2C_ALEN(ExtraModes_opponents) - 1)))'), (r'\(info \+= ([^;]+)\)', r'(info = \1)')],
        'Elem.c': [(r'Entry_new\(\)', 'Entry_2_new()')],
        'NewMenu.c': [(r'Entry_new\(\)', 'Entry_2_new()')],
        'FileAccessHelper.c': [],
        'ImageDecoder.c': [(r'Paint_setXfermode\(([^,]+), ([^,]+), NULL\)', r'Paint_setXfermode(\1, true, 0)')],
        'IndexedImageHelper.c': [(r'basePalette\[fmin\(idx, \(J2C_ALEN\(basePalette\) - 1\)\)\]', 'basePalette[(int32_t)fmin(idx, (J2C_ALEN(basePalette) - 1))]')],
        'MenuKit.c': [(r'DecelerateInterpolator_new\(NULL\)', 'DecelerateInterpolator_new(1.0f)'), (r'(?m)^\s*\(\(\(OutlineText.*$', '        J2C_UNUSED(t);')],
        'LogBuilder.c': [(r'int8_t var5 = var2\[var3\];', 'int8_t var5 = 0;')],
        'MusicItemClickListener.c': [(r'J2C_TODO\([^)]*musicFiles[^)]*\)\[position\]', '(File *)0')],
        'StoryMode.c': [(r'FrameAnimator \* a = J2CMap_remove\([^;]+\);', 'FrameAnimator * a = NULL; J2CMap_remove(StoryMode_animators, ((const void *)(view)));')],
        'StoryMode.c': [(r'Handler_postDelayed\(([^,]+), ([^,]+), \(fmax\(1, seconds\) \* 1000LL\), NULL\)', r'Handler_postDelayedCompat(\1, \2, (int64_t)(fmax(1, seconds) * 1000LL), NULL)')],
        'TCBMan_2.c': [(r'fabs\((.*)\) >> 16', r'((intptr_t)fabs(\1) >> 16)')],
        'Utility.c': [],
        'SoundEffect.c': [],
        'TCBManajer.c': [(r'fabs\((.*)\) >> 16', r'((intptr_t)fabs(\1) >> 16)'), (r'J2C_TODO\([^)]*Exception\.getStackTrace[^)]*\)\[0\]', '(StackTraceElement *)0'), (r'\(\(const char \*\)\(\(unlockIndex \*\).*?\)\)\)', '" :1"')],
        # audioThread.c: o remendo antigo para `SoundEffect.this.audio_status[...]` saiu na rodada 11;
        # o tradutor agora aplica os seletores de `Outer.this` (ver _expr_ct/This).
        'hdatGD.c': [(r' : v\) & 0xFF', ' : (intptr_t)v) & 0xFF')],
        'XMLBattleAnimationEngine.c': [(r'ViewGroup_addView\(([^,]+), ([^,]+), (?:0|index), ([^)]+)\)', r'ViewGroup_addView(\1, \2, \3)'), (r'Interpolator \* XMLBattleAnimationEngine_getLegacyInterpolator', 'Interpolator XMLBattleAnimationEngine_getLegacyInterpolator')]
    }
    for fn, rules in fixes.items():
        p = os.path.join(outdir, fn)
        if os.path.exists(p):
            with open(p, encoding='utf-8') as source_file:
                s = source_file.read()
            for pat, rep in rules:
                s = re.sub(pat, rep, s)
            if fn == 'StoryMode.c':
                s = re.sub(r'FrameAnimator \* a = J2CMap_remove\(StoryMode_animators,.*?\);', 'FrameAnimator * a = NULL; J2CMap_remove(StoryMode_animators, ((const void *)(view)));', s)
            if fn == 'Utility.c':
                # InputStream.read retorna -1/0 no EOF; 1 e um tamanho valido.
                s = s.replace('if ((read == 1)) {', 'if ((read <= 0)) {')
            # Rodada 11: as antigas substituicoes de Utility_InttoString (ignorava a largura: "0" em vez
            # de "000", quebrava se_000.ogg/bgm_00.ogg) e de SoundEffect_load (nao criava o SoundPool)
            # sairam daqui. As versoes corretas estao em Tools/overrides/{Utility.c,SoundEffect.c}/functions.
            if fn == 'TCBManajer.c':
                s = s.replace('((const char *)(((unlockIndex *)(":1"))))', '" :1"')
            with open(p, 'w', encoding='utf-8') as output_file:
                output_file.write(s)
    rp = os.path.join(outdir, 'AndroidGLRender.c')
    if os.path.exists(rp):
        with open(rp, encoding='utf-8') as source_file:
            s = source_file.read()
        # APIs de dispositivo Android não existem no PSP; GLES2 é fornecido
        # diretamente pela camada sceGu/compatibilidade.
        s = re.sub(r'bool AndroidGLRender_isDeviceSupportGLES2\(void\) \{.*?\n\}',
                   lambda m: ISDEVICEGLES2_C, s, flags=re.S)
        # Não use Build.VERSION.split/parseInt com sentinel (isso acessava
        # memória baixa no PPSSPP). A versão PSP é estável e suficiente.
        s = re.sub(r'    \(self->gw->build_model = .*?\n    \(self->gw->fScreenGameScale',
                   '    (self->gw->build_model = "PSP");\n    (self->gw->build_version[0] = 6);\n    (self->gw->build_version[1] = 0);\n    (self->gw->fScreenGameScale', s, flags=re.S)
        s = s.replace('if ((KeyguardManager_inKeyguardRestrictedInputMode()))',
                      'if ((!KeyguardManager_inKeyguardRestrictedInputMode()))')
        # O dispatch dinâmico Java precisa chamar o método, não apenas emitir
        # um cast C descartado.
        # Substitua somente o dispatch dentro de `!bRenderStop`; há outro
        # bloco semelhante no tratamento de recriação de contexto que não é
        # uma chamada de Run/Dispose.
        run_block = re.compile(r'if \(\(!self->gw->bRenderStop\)\) \{.*?\n        \}', re.S)
        s = run_block.sub('if ((!self->gw->bRenderStop)) {\n            TCBManajer_Run((TCBManajer *)self->tm, self->gw);\n        }', s, count=1)
        with open(rp, 'w', encoding='utf-8') as output_file:
            output_file.write(s)
    hp = os.path.join(outdir, 'XMLBattleAnimationEngine.h')
    if os.path.exists(hp):
        with open(hp, encoding='utf-8') as source_file:
            s = source_file.read()
        s = s.replace('Interpolator * XMLBattleAnimationEngine_getLegacyInterpolator', 'Interpolator XMLBattleAnimationEngine_getLegacyInterpolator')
        with open(hp, 'w', encoding='utf-8') as output_file:
            output_file.write(s)
    ep = os.path.join(outdir, 'Elem.h')
    if os.path.exists(ep):
        with open(ep, encoding='utf-8') as source_file:
            s = source_file.read()
        s = s.replace('Entry * img;', 'Entry_2 * img;')
        with open(ep, 'w', encoding='utf-8') as output_file:
            output_file.write(s)

def main():
    args = sys.argv[1:]
    if len(args) < 2:
        print(__doc__); sys.exit(1)
    src_dir, outdir = args[0], args[1]
    compat = None
    only = None
    if '--compat' in args:
        compat = args[args.index('--compat') + 1]
    if '--only' in args:
        only = set(args[args.index('--only') + 1].split(','))
    index_compat(compat)
    files = index_java(src_dir)
    print(f'classes indexadas: {len(CLS)}  (de {len(files)} arquivos)')
    analyze_throws()
    print(f'metodos que podem lancar no runtime C: {len(MAY_THROW)}')
    compute_overrides()
    print(f'classes anonimas/lambdas geradas: {len(ANON_KEY)}  metodos sobrescritos (despacho virtual): {len(OVERRIDDEN)}')
    todo_cls = [n for n in CLS if only is None or n in only]
    for n in todo_cls:
        gen_class(CLS[n], outdir)
    write_globals(outdir)
    normalize_generated(outdir)
    tot = Counter(r[2] for r in REPORT)
    with open(os.path.join(outdir, 'j2c_report.txt'), 'w') as f:
        f.write(f'classes: {len(CLS)}  traduzidas: {len(todo_cls)}  metodos: {len(REPORT)}\n')
        f.write(f'completos: {tot["completo"]}  revisar: {tot["revisar"]}  parciais: {tot["parcial"]}\n\n')
        f.write('TODOs por motivo:\n')
        for k, v in TODOS.most_common():
            f.write(f'  {v:6d}  {k}\n')
        f.write('\nPor classe (parciais):\n')
        agg = Counter()
        for c, m, st, n in REPORT:
            if st != 'completo':
                agg[c] += n
        for c, n in agg.most_common():
            f.write(f'  {c}: {n} TODO\n')
    print(f'metodos: {len(REPORT)} completos {tot["completo"]} revisar {tot["revisar"]} parciais {tot["parcial"]}')
    print('top TODOs:')
    for k, v in TODOS.most_common(12):
        print(f'  {v:6d}  {k}')


if __name__ == '__main__':
    main()
