#!/usr/bin/env python3
"""alpha_stability.py — mede se o alpha de um WebM (VP8/VP9) e uma mascara fixa em TODOS os quadros.
Decodifica o alpha com libvpx (o decodificador nativo do FFmpeg o descarta), binariza em >=128 e compara cada
quadro com (a) o quadro 0 e (b) a mascara MAJORITARIA por pixel. Dependencias: ffmpeg/ffprobe + numpy (so esta ferramenta).
Uso: alpha_stability.py ARQUIVO.webm [--json saida.json]      Saida: resumo + (opcional) JSON.   Codigo: 0 ok, 2 uso/ferramenta ausente.
"""
import json, subprocess, sys
try:
    import numpy as np
except ImportError:
    print("ERRO: numpy ausente (pip install numpy)", file=sys.stderr); sys.exit(2)

def frames(path, codec, n):
    p = subprocess.Popen(["ffmpeg", "-hide_banner", "-loglevel", "error", "-c:v", codec, "-i", path, "-vf", "alphaextract,format=gray",
                          "-vsync", "0", "-f", "rawvideo", "-"], stdout=subprocess.PIPE)
    while True:
        b = p.stdout.read(n)
        if len(b) < n: break
        yield np.frombuffer(b, np.uint8) >= 128
    p.wait()

def main(argv):
    if not argv or argv[0].startswith("-"):
        print(__doc__); return 2
    path = argv[0]; out = argv[argv.index("--json") + 1] if "--json" in argv else None
    r = subprocess.run(["ffprobe", "-v", "error", "-select_streams", "v:0", "-show_entries", "stream=codec_name,width,height:stream_tags=alpha_mode",
                        "-of", "json", path], capture_output=True, text=True)
    s = json.loads(r.stdout)["streams"][0]; W, H = int(s["width"]), int(s["height"]); n = W * H
    if str(s.get("tags", {}).get("alpha_mode", s.get("tags", {}).get("ALPHA_MODE", ""))) != "1":
        print("sem alpha_mode=1"); return 0
    codec = {"vp8": "libvpx", "vp9": "libvpx-vp9"}.get(s["codec_name"])
    if codec is None: print("codec sem decodificador libvpx"); return 2
    acc = np.zeros(n, np.uint32); cnt = 0
    for m in frames(path, codec, n): acc += m; cnt += 1
    maj = acc > cnt // 2; flick = (acc > 0) & (acc < cnt)
    d0, dm, ref0 = [], [], None
    for m in frames(path, codec, n):
        if ref0 is None: ref0 = m
        d0.append(int((m != ref0).sum())); dm.append(int((m != maj).sum()))
    M = maj.reshape(H, W); edge = np.zeros_like(M)
    edge[1:, :] |= M[1:, :] != M[:-1, :]; edge[:-1, :] |= M[:-1, :] != M[1:, :]; edge[:, 1:] |= M[:, 1:] != M[:, :-1]; edge[:, :-1] |= M[:, :-1] != M[:, 1:]
    fl = flick.reshape(H, W)
    res = {"file": path, "size": [W, H], "frames": cnt, "threshold": 128,
           "pixels_that_flip_in_any_frame": int(flick.sum()), "percent": round(100 * int(flick.sum()) / n, 4),
           "flipping_pixels_on_mask_edge": int((fl & edge).sum()),
           "mismatch_vs_frame0": {"mean": round(float(np.mean(d0)), 1), "max": max(d0)},
           "mismatch_vs_majority": {"mean": round(float(np.mean(dm)), 1), "max": max(dm)},
           "bit_identical_all_frames": bool(flick.sum() == 0)}
    print(json.dumps(res, indent=1))
    if out: json.dump(res, open(out, "w"), indent=1)
    return 0

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
