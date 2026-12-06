"""mugen_moves.py - golpes e combos de um personagem MUGEN, para o ComboEngine do jogo (Config/combos/charNN.ini). Usado por mugen_convert.py.

Do .cmd saem os comandos, a condicao de cada golpe (parado, no ar) e de quais golpes ele cancela; do .cns, a animacao, o dano, o empurrao e o avanco.
Expressoes e variaveis do MUGEN nao sao executadas: vale o primeiro numero escrito nelas.
"""
import re
import mugen_read as mr
import tcb_char as tc

STRENGTH = 'xaybzc'
HURT = (1, -31, -111, 64, 112)
NEAR = 130                                   # px entre os lutadores para o golpe comum sair no lugar da investida do jogo


def num(s, default=None):
    m = re.search(r'-?\d*\.?\d+', s or '')
    return float(m.group()) if m else default


def nums(s):
    return [num(p, 0.0) for p in (s or '').split(',')]


class State:
    def __init__(self, n):
        self.n, self.anim, self.vel, self.physics = n, n, [], 'S'
        self.hit, self.shot, self.next, self.fire = None, False, None, []


def read_states(files):
    out = {}
    for f in files:
        st = None
        for name, lines in mr.sections(mr.text(f)):
            k = mr.keys(lines)
            m = re.match(r'statedef\s+(-?\d+)', name)
            if m:
                st = State(int(m.group(1)))
                st = out.setdefault(st.n, st)
                if num(k.get('anim')) is not None:
                    st.anim = int(num(k['anim']))
                if 'velset' in k:
                    st.vel.append(('time', 0, nums(k['velset'])))
                st.physics = k.get('physics', 'S').upper()[:1]
                continue
            if not st:
                continue
            kind, trig = k.get('type', '').lower(), ' '.join(l for l in lines if l.lower().startswith('trigger')).lower()
            if kind == 'hitdef' and not st.hit:
                st.hit = k
            elif kind in ('projectile', 'helper'):
                st.shot = st.shot or kind == 'projectile' or 'animelem' in trig or 'time' in trig
                ref = k.get('projanim' if kind == 'projectile' else 'stateno', '')
                if re.fullmatch(r'\s*\d+\s*', ref):
                    st.fire.append((kind, int(ref), k))
            elif kind in ('velset', 'veladd'):
                m = re.search(r'\b(time|animelem)\s*=\s*(\d+)', trig)
                if m and ('x' in k or 'y' in k):
                    st.vel.append((m.group(1), int(m.group(2)), [num(k.get('x')), num(k.get('y'))]))
            elif kind == 'changestate' and st.next is None and re.search(r'animtime\s*=\s*0', trig) and re.fullmatch(r'\d+', k.get('value', '')):
                st.next = int(k['value'])
    return out


def read_commands(txt):
    out = {}
    for name, lines in mr.sections(txt):
        if name == 'command':
            k = mr.keys(lines)
            if k.get('name') and k.get('command'):
                out.setdefault(k['name'].lower(), []).append(k['command'])
    return out


def tokens(command):
    """'~D, DF, F, x' -> (['D', 'DF', 'F'], 'x')  |  None se nao terminar em botao"""
    seq = [re.sub(r'[~/$>\d\s]', '', p) for p in command.split(',')]
    last = seq.pop().split('+')
    btn = ''.join(p for p in last if p in tuple('abcxyz'))
    dirs = [p for p in last if p in ('U', 'D', 'F', 'B', 'UF', 'UB', 'DF', 'DB')]
    if not btn or any(p not in ('U', 'D', 'F', 'B', 'UF', 'UB', 'DF', 'DB') for p in seq) or len(btn) + len(dirs) != len(last):
        return None
    return seq, btn, dirs[0] if dirs else ''


class Move:
    """Golpe do .cmd: estado, comando, condicao e de quais estados ele cancela."""


def read_moves(txt, states, air):
    cmds, out = read_commands(txt), {}
    for name, lines in mr.sections(txt):
        k = mr.keys(lines)
        if k.get('type', '').lower() != 'changestate':
            continue
        cond = [l.split('=', 1) for l in lines if re.match(r'(?i)trigger(all|\d+)\s*=', l)]
        cond = [(a.strip().lower(), b.strip().lower()) for a, b in cond]
        whole = ' '.join(b for _, b in cond)
        m = re.match(r'(?i)(?:ifelse\(.*?,\s*)?(\d+)', k.get('value', ''))
        if not m or 'random' in whole or re.search(r'ailevel\s*(>|!=)', whole):
            continue
        n = int(m.group(1))
        st = states.get(n)
        if n < 200 or not st or n in out and len(out[n].src) >= 3:
            continue
        held = {'holddown': 'D', 'down_a': 'D', 'down_b': 'D', 'holdfwd': 'F', 'holdback': 'B', 'holdup': 'U'}
        wanted = [c for c in re.findall(r'command\s*=\s*"(.*?)"', whole)]
        hold = next((held[c] for c in wanted if c in held), '')
        got = next((t for c in wanted if c not in held for t in map(tokens, cmds.get(c, [])) if t), None)
        if not got:
            continue
        seq = chain(n, states, air)
        if not seq or not any(f[6] for f in seq[0]) and not seq[2]:
            continue                                                   # nem acerta nem solta projetil: carga, teleporte...
        v = Move()
        v.n, v.frames, v.hits, v.shot, v.vel = n, seq[0], seq[1], seq[2], seq[3]
        v.bullet = find_bullet(seq[4], states, air) if v.shot else None
        v.dirs, v.btn, v.hold = got
        v.hold = v.hold or hold
        v.air = bool(re.search(r'statetype\s*=\s*a', whole))
        p = re.search(r'power\s*>=?\s*(\d+)', whole)
        v.power = int(p.group(1)) if p else 0
        v.ctrl = bool(re.search(r'\bctrl\b', whole))
        v.src = set()
        for a, b in cond:
            if a == 'triggerall' or '!=' in b:
                continue
            for s in re.finditer(r'stateno\s*=\s*(?:\[\s*(\d+)\s*,\s*(\d+)\s*\]|(\d+))', b):
                lo = int(s.group(1) or s.group(3))
                v.src.add((lo, int(s.group(2) or lo)))
        v.strong = min(STRENGTH.index(c) for c in v.btn)
        out.setdefault(n, v)
    return list(out.values())


def chain(n, states, air):
    """Junta as animacoes dos estados que se seguem: (quadros, hitdef, projetil, velocidade por quadro)."""
    fr, hit, shot, vel, seen, fire = [], None, False, [], set(), []
    while n in states and n not in seen and len(seen) < 4 and len(fr) < 60:
        st = states[n]
        part = air.get(st.anim)
        if not part:
            break
        seen.add(n)
        v = speeds(st, part)
        fr, vel = fr + part, vel + v
        hit, shot, fire = hit or st.hit, shot or st.shot, fire + st.fire
        n = st.next if st.next and st.next >= 200 else None
    return (fr, hit or {}, shot, vel, fire) if fr else None


def find_bullet(fire, states, air):
    """Projetil do golpe: (quadros, hitdef, velocidade x). Entre os ajudantes, vale o primeiro que acerta (os outros sao poeira e brilho)."""
    for kind, n, k in fire:
        if kind == 'projectile':
            if air.get(n):
                return air[n], k, abs(nums(k.get('velocity'))[0])
            continue
        seq = chain(n, states, air)
        if seq and (seq[1] or any(f[6] for f in seq[0])):
            return seq[0], seq[1], max([abs(v[0]) for v in seq[3]] + [0.0])
    return None


def speeds(st, frames):
    """Velocidade media (x, y) em cada quadro, com o atrito e a gravidade do MUGEN."""
    ev, starts, t = {}, [], 0
    for f in frames:
        starts.append(t)
        t += max(1, f[4])
    for kind, at, v in st.vel:
        if kind == 'animelem':
            at = starts[at - 1] if 0 < at <= len(starts) else -1
        ev.setdefault(at, []).append(v)
    out, vx, vy, y, t = [], 0.0, 0.0, 0.0, 0
    for f in frames:
        sx = sy = 0.0
        n = max(1, f[4])
        for _ in range(n):
            for v in ev.get(t, []):
                vx = v[0] if v[0] is not None else vx
                vy = v[1] if len(v) > 1 and v[1] is not None else vy
            sx, sy, y = sx + vx, sy + vy, y + vy
            if st.physics == 'S':
                vx *= .85
            elif st.physics == 'A':
                vy += .44
            if y > 0 and vy > 0:
                vy = y = 0.0
            t += 1
        out.append((sx / n, sy / n))
    return out


def speed_bytes(v, scale):
    x, y = (max(-24.0, min(24.0, c * scale)) for c in v)
    fl, o = 0, b''
    for bit, c in ((1, x), (2, y)):
        if abs(c) >= .4:
            fl |= bit
            o += int(c * 65536).to_bytes(4, 'little', signed=True)
    return bytes([fl]) + o if fl else None


def pick(moves, normals, specials, supers):
    """Escolhe quantos golpes cabem: comuns, especiais e supremos."""
    nor, seen = [], {}
    for m in sorted((m for m in moves if m.n < 700 and not m.dirs), key=lambda m: (m.strong, m.n)):
        k = (m.air, m.hold, m.strong)
        seen[k] = seen.get(k, 0) + 1
        nor.append((m.air, m.hold != '', seen[k], m.strong, m.n, m))       # primeiro um golpe de cada botao
    nor = [t[-1] for t in sorted(nor, key=lambda t: t[:-1])]
    rest = sorted((m for m in moves if m not in nor), key=lambda m: m.n)
    sup = [m for m in rest if m.power >= 1000 or m.n >= 3000]
    spe = [m for m in rest if m not in sup]
    return nor[:normals] + spe[:specials] + sup[:supers]


def reaction(hit):
    """(dano %, reacao do oponente) no formato do jogo."""
    dmg = max(2, min(20, round((num(hit.get('damage'), 40)) / 10)))
    gv, av = nums(hit.get('ground.velocity')) + [0], nums(hit.get('air.velocity')) + [0]
    if gv[1] < -3 or abs(gv[1]) < .1 and av[1] < -8:
        return dmg, 0x38                                               # lanca para o alto
    if abs(gv[0]) >= 8:
        return dmg, 0x37                                               # arremessa longe
    if num(hit.get('fall'), 0):
        return dmg, 0x45                                               # derruba
    return dmg, 2


def make_act(b, mv, limit):
    """Animacao do jogo (Act) para o golpe. b = Builder do mugen_convert."""
    idx = [i for i, f in enumerate(mv.frames) if b.sprite(f)]
    if not idx:
        return None
    hits = [i for i in idx if mv.frames[i][6]]
    first = hits[0] if hits else idx[len(idx) // 2]
    starts = {i for i in hits if i == hits[0] or not mv.frames[i - 1][6]}
    keep = sorted(starts)[:max(1, limit // 3)]
    rest = [i for i in idx if i not in keep]
    room = max(1, limit - len(keep))
    step = max(1.0, len(rest) / room)
    use = sorted(set(keep) | {rest[int(j * step)] for j in range(room) if int(j * step) < len(rest)})
    a = tc.Act()
    a.prio, a.links, a.frames = None, None, []
    dmg, react = reaction(mv.hits)
    for j, i in enumerate(use):
        end = use[j + 1] if j + 1 < len(use) else len(mv.frames)
        f, s = tc.Frame(), mv.frames[i]
        f.img = f.mid = f.wflag = f.se = f.move = f.opt = f.raz = None
        f.time = max(2, min(40, sum(max(1, x[4]) for x in mv.frames[i:end])))
        f.move = speed_bytes(mv.vel[i], b.scale)
        f.hits = [HURT]
        b.put(f, s, -1)
        if i in keep and s[6]:
            x0, y0, x1, y1 = s[6]
            x, y = round((x0 + s[2]) * b.scale), round((y0 + s[3]) * b.scale) + 4
            w, h = max(48, round((x1 - x0) * b.scale)), max(48, round((y1 - y0) * b.scale))
            f.hits = [HURT, (2, x, y, w, h)]
            f.opt = bytes([0, 0, dmg, react, 0, 0])
        elif hits and i > first:
            f.opt = bytes([0, 2, 0, 0, 0, 0])                          # pode cancelar
        elif mv.shot and not hits and i == min(use, key=lambda u: abs(u - first)):
            f.hits = [HURT, (0, 60, -84, 0, 0)]                        # solta o projetil do jogo
        a.frames.append(f)
    a.frames[-1].wflag = None
    a.frames[0].se = 88
    return a


def make_bullet(b, mv):
    """Animacao do projetil: ate 4 desenhos em repeticao por 1 segundo, centrados no ponto de onde ele sai."""
    fr, hit, speed = mv.bullet
    fr = [f for f in fr if b.sprite(f)]
    big = [f for f in fr if f[6]] or fr                                # sem o brilho do comeco
    use = big[::max(1, len(big) // 4)][:4]
    if not use:
        return None
    a = tc.Act()
    a.prio, a.links, a.frames = None, None, []
    dmg, react = reaction(hit or mv.hits)
    for i in range(20):
        f = tc.Frame()
        f.img = f.mid = f.se = f.move = f.raz = None
        f.time, f.wflag = 3, 64 if i else None
        n = b.put(f, use[i % len(use)], -1)
        im, k = b.images[n], b.info[n][2]
        w, h = round(im.width / k * b.scale), round(im.height / k * b.scale)
        left = -40 if w > 160 else -w // 2                             # raio comprido: cresce para a frente
        f.mid = (left, -h // 2)
        if not i:
            f.move = speed_bytes((max(6.0, min(16.0, speed * b.scale)), 0.0), 1)
        hw, hh = max(32, w * 3 // 4), max(32, min(120, h * 3 // 4))
        f.hits = [(2, left + (w - hw) // 2, -hh // 2, hw, hh)]
        f.opt = bytes([0, 0, max(4, dmg), react if react != 2 else 0x37, 0, 0])
        a.frames.append(f)
    return a


# ------------------------------------------------------------------ golpes do jogo
def natives(chosen):
    """Animacao fixa do botao A -> golpe do MUGEN. 30, 32 e 33 = A, A, A; 31, 37 e 36 = frente, tras e baixo no meio da sequencia;
    27 e 29 = investida; 34, 35, 38 e 39 = no ar."""
    nor = sorted((m for m in chosen if m.n < 700 and not m.dirs and any(f[6] for f in m.frames)), key=lambda m: (m.strong, m.n))
    g, d, air = [m for m in nor if not m.air and not m.hold], [m for m in nor if not m.air and m.hold], [m for m in nor if m.air]
    g, out = g or d, {}
    if g:
        up = [m for m in g + d if reaction(m.hits)[1] == 0x38]
        at = lambda i: g[min(i, len(g) - 1)]
        out = {30: at(0), 32: at(1), 33: at(2), 31: at(3), 37: up[0] if up else (d or g)[-1], 36: (d or g)[0], 29: at(1), 27: at(len(g))}
    if air:
        out.update({n: air[min(i, len(air) - 1)] for i, n in enumerate((34, 35, 38, 39))})
    return out


def native_act(act, old, slot):
    """Copia do golpe no lugar da animacao fixa: o avanco do jogo leva ate o oponente e o A seguinte fica liberado."""
    a = tc.Act()
    a.prio, a.links, a.frames = old.prio, None, []
    hit = lambda fr: next((i for i, f in enumerate(fr) if any(h[0] == 2 for h in f.hits or [])), 0)
    k, at = hit(old.frames), hit(act.frames)
    last = next((f.opt for f in reversed(old.frames) if f.opt and f.opt[2]), None)
    run = sum(int.from_bytes(f.move[1:5], 'little', signed=True) / 65536 * (f.time or 1) for f in old.frames[:k + 1] if f.move and f.move[0] & 1)
    ticks = sum(f.time for f in act.frames[:at + 1])
    for i, s in enumerate(act.frames):
        f = tc.Frame()
        for n in tc.Frame.__slots__:
            setattr(f, n, getattr(s, n))
        if slot in (34, 35, 38, 39):                                   # no ar: continua o pulo, com a gravidade do jogo
            f.move, f.wflag = old.frames[min(i, len(old.frames) - 1)].move, 64
        elif i <= at and run > 4:
            f.move = speed_bytes((run / ticks, 0.0), 1) or f.move
        if f.opt and f.opt[2]:
            react = last[3] if last and f.opt[3] == 2 and slot not in (30, 32) else 2 if slot in (30, 32) else f.opt[3]
            f.opt = bytes([0, 2 if slot in (30, 32) else 0, min(f.opt[2], 8), react, 0, 0])
        a.frames.append(f)
    if slot in (34, 35, 38, 39):                                       # espera o chao no ultimo quadro
        a.frames[-1].time = 60
    return a


MELEE = 20                                                             # linha da tabela de golpes sem projetil


def attack_rows(old, chosen, ano, bullets):
    """Tabela de golpes (HDAT 4) -> (linhas, linha de cada golpe). 0 a 2 = especiais no chao, 3 a 5 no ar, 6 a 8 voando, 9 a 12 supremos."""
    width = len(old[0])

    def row(mv):
        r = [0] * width
        r[1], r[13] = ano[mv.n] if mv else 0, 1
        if mv and mv.shot:
            p = bullets.get(mv.n, 47)                                  # sem projetil legivel no .cns: a bola de energia do jogo
            r[2] = r[17] = r[18] = p
            r[3] = 211
        return r

    nor = [m for m in chosen if m.n < 700 and not m.dirs]
    rest = [m for m in chosen if m not in nor]
    sup = [m for m in rest if m.power >= 1000 or m.n >= 3000]
    spe = [m for m in rest if m not in sup]
    strong = sorted(nor, key=lambda m: -m.strong)
    ground = [m for m in spe if not m.air]
    shots = [m for m in ground if m.shot]
    ground = shots[:1] + [m for m in ground if m not in shots[:1]] or [m for m in strong if not m.air] or chosen
    up = [m for m in spe if m.air] or [m for m in strong if m.air] or ground
    sup = sup or ground[-1:]
    rows, where = [list(r) for r in old], {}

    def put(i, mv):
        rows[i] = row(mv)
        where.setdefault(mv.n, i)

    if chosen:
        for i in range(3):
            put(i, ground[i % len(ground)])
            put(i + 3, up[i % len(up)])
            put(i + 6, ground[i % len(ground)])
        for i, k in ((9, 0), (10, 0), (11, 1), (12, 1)):
            put(i, sup[min(k, len(sup) - 1)])
        for i in (13, 16, 17):
            put(i, ground[0])
    while len(rows) <= MELEE:
        rows.append(row(None))
    for m in chosen:
        if m.n not in where or m.shot and where[m.n] < 9:
            where[m.n] = MELEE
            if m.shot:
                where[m.n] = len(rows)
                rows.append(row(m))
        elif where[m.n] < 9:
            where[m.n] = MELEE
    return rows, where


def combos(moves, ano, name, where, alias):
    """Texto do Config/combos/charNN.ini. ano: golpe -> animacao; where: golpe -> linha da tabela; alias: golpe -> todas as animacoes dele."""
    out = ['; Golpes e combos de %s, convertidos do MUGEN por mugen_convert.py. Formato: base/assets/info/MUGEN.md' % name,
           '; A = ataque; B1, B2 = botoes extras. O comentario mostra o comando original.', '[Config]', 'window=14', '']
    taken = set()

    def add(title, mv, inp, **kw):
        out.extend(['[%s]' % title, '; MUGEN: estado %d, comando %s' % (mv.n, ', '.join(mv.dirs + [(mv.hold + '+' if mv.hold else '') + '+'.join(mv.btn)])),
                    'input=' + inp])
        out.extend('%s=%s' % (k, v) for k, v in kw.items() if v is not None)
        out.append('')

    def froms(mv):
        return [a for m in moves if any(lo <= m.n <= hi for lo, hi in mv.src) for a in alias[m.n]]

    normals = [m for m in moves if m.n < 700 and not m.dirs]
    for mv in normals:                                                 # saindo do neutro
        if not mv.ctrl or not mv.hold:                                 # sem direcao: e o proprio botao A do jogo
            continue
        key = (mv.air, mv.hold)
        if key in taken:
            continue
        taken.add(key)
        add('golpe %d' % mv.n, mv, mv.hold + '+A' if mv.hold else 'A', ano=ano[mv.n], type=MELEE, air='air' if mv.air else 'ground',
            near=NEAR, priority=2 if mv.hold else 0)
    rank = {m.n: (m.strong, m.n) for m in normals}
    for src in normals:                                                # A de novo depois da sequencia do jogo (30, 32, 33)
        nxt = [m for m in normals if m is not src and not m.hold and m.air == src.air and ano[src.n] in froms(m)]
        up = [m for m in nxt if rank[m.n] > rank[src.n]]
        mine = [a for a in alias[src.n] if a not in (30, 32)]
        if up and mine:
            mv = min(up, key=lambda m: rank[m.n])
            add('sequencia %d > %d' % (src.n, mv.n), mv, 'A', ano=ano[mv.n], type=MELEE, when='cancel', flash=0,
                **{'from': ', '.join(map(str, sorted(mine)))})
    used = set()
    for mv in sorted(moves, key=lambda m: m.power < 1000):             # supremos escolhem o botao primeiro
        if mv in normals:
            continue
        if not mv.dirs and not mv.hold:
            slots = ['D+A', 'B+A', 'U+A', 'B1', 'B2']                  # no MUGEN era um botao sozinho
        else:
            h = mv.hold + '+' if mv.hold else ''
            slots = [', '.join(mv.dirs + [h + b]) for b in ('A', 'B1', 'B2', 'B3', 'B4')]
        inp = next((s for s in slots if (s, mv.air) not in used and not (s.endswith('+A') and ',' not in s and (mv.air, s[0]) in taken)), None)
        if not inp:
            continue
        used.add((inp, mv.air))
        melee = any(f[6] for f in mv.frames)
        line = where[mv.n]
        fr = froms(mv)
        kw = dict(ano=ano[mv.n], type=line,
                  air='air' if mv.air else 'ground', cost=100 * max(1, min(3, mv.power // 1000)) if mv.power >= 500 else None, priority=5, near=NEAR if melee and ',' not in inp else None)
        add('%s %d' % ('supremo' if mv.power >= 1000 else 'especial', mv.n), mv, inp, when='any' if fr and mv.ctrl else 'cancel' if fr else None,
            **({'from': ', '.join(map(str, sorted(set(fr))))} if fr else {}), **kw)
    return '\n'.join(out) + '\n'
