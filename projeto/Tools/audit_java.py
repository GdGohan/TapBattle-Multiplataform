#!/usr/bin/env python3
"""Auditoria estatica do codigo Java Android (Fase 1). Uso: audit_java.py <pasta_java> <saida_dir>"""
import os, re, sys, json, glob
src, out = sys.argv[1], sys.argv[2]
os.makedirs(out, exist_ok=True)
files = sorted(glob.glob(os.path.join(src, '**', '*.java'), recursive=True))
classes = {}
for f in files:
    classes[os.path.basename(f)[:-5]] = os.path.relpath(f, src)
CATS = [
 ('Sistema grafico', r'android\.opengl|GL10|GLES|android\.graphics\.(Canvas|Bitmap|Paint)|GLSurfaceView'),
 ('Sistema de audio', r'android\.media\.(MediaPlayer|SoundPool|AudioTrack|AudioManager)'),
 ('Sistema de entrada', r'KeyEvent|MotionEvent|InputDevice'),
 ('Armazenamento', r'java\.io\.File|FileInputStream|FileOutputStream|AssetManager|SharedPreferences'),
 ('Comunicacao', r'bluetooth|java\.net|HttpURLConnection|ConnectivityManager|WifiManager'),
 ('Interface Android', r'android\.widget|android\.app\.(Activity|Dialog|AlertDialog)|android\.view\.View|ViewGroup'),
]
rows = []; deps = {}; android_use = {}; java_use = {}
for f in files:
    rel = os.path.relpath(f, src); name = os.path.basename(f)[:-5]
    txt = open(f, errors='ignore').read()
    loc = txt.count('\n') + 1
    imps = re.findall(r'^import\s+(?:static\s+)?([\w.]+)', txt, re.M)
    a = sorted({i for i in imps if i.startswith(('android.', 'javax.microedition', 'org.apache'))})
    j = sorted({i for i in imps if i.startswith('java.')})
    for i in a: android_use.setdefault(i, set()).add(rel)
    for i in j: java_use.setdefault(i, set()).add(rel)
    body = re.sub(r'//.*|/\*.*?\*/', '', txt, flags=re.S)
    d = sorted({c for c in classes if c != name and re.search(r'\b' + re.escape(c) + r'\b', body)})
    deps[name] = d
    cats = [c for c, rx in CATS if re.search(rx, txt)]
    rows.append(dict(file=rel, loc=loc, bytes=len(txt.encode('utf8', 'ignore')), android=len(a), java=len(j), cats=cats, fan_out=len(d)))
fan_in = {c: 0 for c in classes}
for c, d in deps.items():
    for x in d: fan_in[x] += 1
for r in rows: r['fan_in'] = fan_in[os.path.basename(r['file'])[:-5]]
json.dump(dict(files=rows, deps=deps, android={k: sorted(v) for k, v in android_use.items()}, java={k: sorted(v) for k, v in java_use.items()}), open(os.path.join(out, 'audit.json'), 'w'), indent=1)
with open(os.path.join(out, 'INVENTORY.csv'), 'w') as fh:
    fh.write('arquivo,linhas,bytes,imports_android,imports_java,fan_in,fan_out,categorias\n')
    for r in rows: fh.write(f"{r['file']},{r['loc']},{r['bytes']},{r['android']},{r['java']},{r['fan_in']},{r['fan_out']},\"{'; '.join(r['cats'])}\"\n")
print(len(files), 'arquivos;', sum(r['loc'] for r in rows), 'linhas')
