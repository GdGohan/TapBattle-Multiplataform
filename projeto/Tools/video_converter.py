#!/usr/bin/env python3
"""video_converter.py — ferramenta de VIDEO do projeto AndroidToPSP (fase atual: ANALISE).

Estado honesto: este programa so ANALISA (subcomando `probe`). A conversao para o formato de reproducao do PSP
NAO esta implementada: depende da decisao em DOCUMENTATION/VIDEO_STRATEGY.md (D-010) e de dados reais dos videos.

Dependencia externa (documentada, obrigatoria para `probe`): ffprobe (FFmpeg). Nenhuma biblioteca Python de terceiros.
A deteccao de formato espelha FormatDetector.java do jogo (por ASSINATURA, nao por extensao):
  MP4  = caixa ISO-BMFF com tipo ftyp/moov/mdat/wide nos bytes 4..7 ; WebM = cabecalho EBML 1A 45 DF A3.
Alpha de WebM VP8/VP9: o ffprobe reporta pix_fmt yuv420p + tag alpha_mode=1 (o canal alfa fica em BlockAdditional);
o decodificador nativo do FFmpeg DESCARTA o alpha — para extrair e preciso o decodificador libvpx (-c:v libvpx / libvpx-vp9).

Uso:
  video_converter.py probe ENTRADA [--report saida.json] [--max-w 480] [--max-h 272]
  video_converter.py alpha ARQUIVO.webm [--samples 8] [--scale 0.25]   # o alpha varia ou e uma mascara fixa?
  video_converter.py extract-audio ENTRADA SAIDA.ogg [--rate 44100] [--quality 4]   # audio do video -> OGG Vorbis (decodificador do mixer)
  video_converter.py psp-batch ASSETS_IN ASSETS_OUT --template Tools/pmftools/tools/template.pmf
  video_converter.py selftest
ENTRADA = arquivo ou pasta (recursivo; arquivos de qualquer extensao sao testados pela assinatura).
Codigo de saida: 0 ok; 1 houve arquivos com falha de leitura; 2 uso/ferramenta ausente.
"""
import json, os, shutil, subprocess, sys, tempfile

PSP_W, PSP_H = 480, 272
PSP_RAM_MB = 32          # RAM util aproximada do PSP-1000 (usada so como referencia nos calculos)


def detect_kind(path):
    """Replica FormatDetector.java: 'webm', 'mp4' ou None (por assinatura binaria)."""
    try:
        with open(path, "rb") as f:
            h = f.read(16)
    except OSError:
        return None
    if len(h) >= 4 and h[0:4] == b"\x1a\x45\xdf\xa3":
        return "webm"
    if len(h) >= 8 and h[4:8] in (b"ftyp", b"moov", b"mdat", b"wide"):
        return "mp4"
    return None


def ffprobe_json(path):
    cmd = ["ffprobe", "-v", "error", "-show_streams", "-show_format", "-of", "json", path]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(r.stderr.strip() or "ffprobe falhou")
    return json.loads(r.stdout)


def _fps(s):
    for key in ("avg_frame_rate", "r_frame_rate"):
        v = s.get(key, "0/0")
        try:
            a, b = v.split("/")
            if float(b) != 0 and float(a) != 0:
                return float(a) / float(b)
        except ValueError:
            pass
    return 0.0


def summarize(path, kind, info, max_w=PSP_W, max_h=PSP_H):
    v = next((s for s in info.get("streams", []) if s.get("codec_type") == "video"), None)
    a = next((s for s in info.get("streams", []) if s.get("codec_type") == "audio"), None)
    fmt = info.get("format", {})
    out = {"path": path, "kind": kind, "container": fmt.get("format_name"),
           "size_bytes": int(fmt.get("size", 0) or 0), "duration_s": float(fmt.get("duration", 0) or 0),
           "bit_rate": int(fmt.get("bit_rate", 0) or 0), "video": None, "audio": None, "alpha": False, "notes": []}
    if v is None:
        out["notes"].append("sem fluxo de video")
        return out
    tags = {k.lower(): str(val) for k, val in (v.get("tags") or {}).items()}
    alpha = tags.get("alpha_mode") == "1" or (v.get("pix_fmt") or "").startswith("yuva")
    w, h, fps = int(v.get("width", 0)), int(v.get("height", 0)), _fps(v)
    out["video"] = {"codec": v.get("codec_name"), "profile": v.get("profile"), "width": w, "height": h, "fps": round(fps, 3),
                    "pix_fmt": v.get("pix_fmt"), "frames": int(v.get("nb_frames", 0) or 0)}
    out["alpha"] = bool(alpha)
    if a is not None:
        out["audio"] = {"codec": a.get("codec_name"), "sample_rate": int(a.get("sample_rate", 0) or 0), "channels": a.get("channels")}
    # ---- observacoes de compatibilidade (HEURISTICAS; nada foi validado no PSP) ----
    if w > max_w or h > max_h:
        out["notes"].append(f"maior que {max_w}x{max_h}: precisa reduzir")
    if alpha:
        out["notes"].append("WebM com alpha: o formato de video do PSP (PMF/H.264) nao carrega alpha -> exige fluxo auxiliar ou sequencia de quadros")
    if fps > 30.5:
        out["notes"].append("fps > 30: reduzir para <= 30 ao converter")
    if v.get("codec_name") not in ("h264", "vp8", "vp9"):
        out["notes"].append(f"codec inesperado para este jogo: {v.get('codec_name')}")
    # estimativa para a opcao 'sequencia de quadros' (so referencia): RGBA4444 = 2 bytes/pixel
    if w and h and out["duration_s"] and fps:
        s = min(1.0, max_w / w, max_h / h)
        sw, sh, n = max(1, int(w * s)), max(1, int(h * s)), int(out["duration_s"] * min(fps, 30))
        mb = sw * sh * 2 * n / (1024 * 1024)
        out["frame_sequence_estimate"] = {"width": sw, "height": sh, "frames": n, "rgba4444_mb": round(mb, 1),
                                          "percent_of_32mb_ram": round(100 * mb / PSP_RAM_MB, 1)}
    return out


def scan(root):
    if os.path.isfile(root):
        yield root
        return
    for d, _, files in os.walk(root):
        for f in sorted(files):
            yield os.path.join(d, f)


def cmd_probe(args):
    if not args or args[0].startswith("-"):
        print(__doc__); return 2
    if shutil.which("ffprobe") is None:
        print("ERRO: ffprobe nao encontrado no PATH (instale o FFmpeg).", file=sys.stderr); return 2
    root, report, mw, mh = args[0], None, PSP_W, PSP_H
    it = iter(args[1:])
    for a in it:
        if a == "--report": report = next(it)
        elif a == "--max-w": mw = int(next(it))
        elif a == "--max-h": mh = int(next(it))
    results, failed, skipped = [], [], 0
    for p in scan(root):
        kind = detect_kind(p)
        if kind is None:
            skipped += 1; continue
        try:
            results.append(summarize(p, kind, ffprobe_json(p), mw, mh))
        except (RuntimeError, ValueError, OSError) as e:
            failed.append({"path": p, "kind": kind, "error": str(e)})
    print(f"{'arquivo':48} {'tipo':5} {'codec':6} {'WxH':>9} {'fps':>6} {'dur(s)':>7} alpha audio")
    for r in results:
        v = r["video"] or {}
        au = (r["audio"] or {}).get("codec", "-")
        print(f"{os.path.relpath(r['path'], root if os.path.isdir(root) else os.path.dirname(root))[:48]:48} {r['kind']:5} {str(v.get('codec')):6} "
              f"{str(v.get('width'))+'x'+str(v.get('height')):>9} {v.get('fps', 0):>6} {r['duration_s']:>7.1f} {'SIM' if r['alpha'] else 'nao':5} {au}")
        for n in r["notes"]:
            print(f"    - {n}")
    tot = sum(r["size_bytes"] for r in results)
    print(f"\nvideos: {len(results)} (mp4={sum(r['kind']=='mp4' for r in results)}, webm={sum(r['kind']=='webm' for r in results)}, "
          f"com alpha={sum(r['alpha'] for r in results)}) | tamanho total: {tot/1048576:.1f} MB | ignorados (nao-video): {skipped} | falhas: {len(failed)}")
    for f in failed:
        print(f"FALHA: {f['path']}: {f['error']}")
    if report:
        with open(report, "w", encoding="utf-8") as fh:
            json.dump({"videos": results, "failed": failed, "skipped_non_video": skipped}, fh, indent=2, ensure_ascii=False)
        print("relatorio:", report)
    return 1 if failed else 0


def cmd_alpha(args):
    """Amostra N quadros do WebM com alpha e mede se o alpha varia (usa o decodificador libvpx; o nativo descarta o alpha)."""
    if not args or args[0].startswith("-"):
        print(__doc__); return 2
    path, samples, scale = args[0], 8, 0.25
    it = iter(args[1:])
    for a in it:
        if a == "--samples": samples = max(2, int(next(it)))
        elif a == "--scale": scale = float(next(it))
    if detect_kind(path) != "webm":
        print("ERRO: nao e WebM (assinatura EBML)", file=sys.stderr); return 2
    info = ffprobe_json(path); v = next(s for s in info["streams"] if s.get("codec_type") == "video")
    if str((v.get("tags") or {}).get("alpha_mode", (v.get("tags") or {}).get("ALPHA_MODE", ""))) != "1":
        print("sem alpha_mode=1: nao ha canal alpha"); return 0
    codec = {"vp8": "libvpx", "vp9": "libvpx-vp9"}.get(v["codec_name"])
    if codec is None:
        print("codec sem decodificador libvpx:", v["codec_name"]); return 2
    w, h, fps, dur = int(v["width"]), int(v["height"]), _fps(v), float(info["format"].get("duration", 0))
    total = max(samples, int(dur * fps)); idx = sorted({int(i * (total - 1) / (samples - 1)) for i in range(samples)})
    sw, sh = max(1, int(w * scale)), max(1, int(h * scale))
    sel = "+".join(f"eq(n,{i})" for i in idx)
    cmd = ["ffmpeg", "-hide_banner", "-loglevel", "error", "-c:v", codec, "-i", path, "-vf",
           f"alphaextract,scale={sw}:{sh}:flags=neighbor,select='{sel}',format=gray", "-vsync", "0", "-f", "rawvideo", "-"]
    r = subprocess.run(cmd, capture_output=True)
    n = sw * sh
    if r.returncode != 0 or len(r.stdout) < 2 * n:
        print("falha ao extrair alpha:", r.stderr.decode(errors="replace")[-300:]); return 1
    frames = [r.stdout[i * n:(i + 1) * n] for i in range(len(r.stdout) // n)]
    f0 = frames[0]; diffs = []
    for f in frames[1:]:
        diffs.append(100.0 * sum(1 for a, b in zip(f0, f) if abs(a - b) > 8) / n)
    tr = sum(1 for x in f0 if x <= 8) / n; op = sum(1 for x in f0 if x >= 247) / n
    xs = [i % sw for i, x in enumerate(f0) if x > 8]; ys = [i // sw for i, x in enumerate(f0) if x > 8]
    bbox = (int(min(xs) / scale), int(min(ys) / scale), int((max(xs) + 1) / scale), int((max(ys) + 1) / scale)) if xs else None
    res = {"file": path, "decoder": codec, "size": [w, h], "frames_sampled": idx[:len(frames)], "max_diff_percent_vs_first": round(max(diffs), 3) if diffs else 0,
           "transparent_fraction": round(tr, 3), "opaque_fraction": round(op, 3), "partial_fraction": round(1 - tr - op, 3),
           "bbox_of_nonzero_alpha_fullres": bbox, "static_matte_hypothesis": (max(diffs) < 0.5) if diffs else None,
           "note": "hipotese baseada nos quadros amostrados; nao prova que TODOS os quadros tenham o mesmo alpha"}
    print(json.dumps(res, indent=1)); return 0


def cmd_extract_audio(args):
    """Extrai o audio de um mp4/webm para OGG Vorbis (formato que o mixer do PSP ja decodifica: media.c/stb_vorbis).
    Opus NAO e decodificado pelo mixer; por isso a transcodificacao. Requer ffmpeg com libvorbis."""
    if len(args) < 2 or args[0].startswith("-"):
        print(__doc__); return 2
    src, dst, rate, q = args[0], args[1], 44100, 4
    it = iter(args[2:])
    for a in it:
        if a == "--rate": rate = int(next(it))
        elif a == "--quality": q = int(next(it))
    if detect_kind(src) is None:
        print("ERRO: nao e mp4/webm (assinatura)", file=sys.stderr); return 2
    info = ffprobe_json(src)
    if not any(x.get("codec_type") == "audio" for x in info.get("streams", [])):
        print("sem fluxo de audio em", src); return 1
    r = subprocess.run(["ffmpeg", "-hide_banner", "-loglevel", "error", "-y", "-i", src, "-vn", "-ac", "2", "-ar", str(rate),
                        "-c:a", "libvorbis", "-q:a", str(q), dst], capture_output=True, text=True)
    if r.returncode != 0:
        print("falha:", r.stderr[-300:]); return 1
    o = ffprobe_json(dst); d = float(o["format"].get("duration", 0))
    print(f"ok: {dst} codec={o['streams'][0]['codec_name']} {o['streams'][0].get('sample_rate')} Hz, {d:.2f} s, {os.path.getsize(dst)/1024:.0f} KB")
    return 0


def cmd_selftest():
    """Gera amostras com ffmpeg e confere a deteccao. Retorna 0 se tudo certo."""
    if shutil.which("ffmpeg") is None or shutil.which("ffprobe") is None:
        print("selftest: ffmpeg/ffprobe ausentes"); return 2
    d = tempfile.mkdtemp(prefix="vc_selftest_")
    ok = True
    def run(cmd):
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode != 0:
            print("falha ao gerar amostra:", " ".join(cmd[:6]), r.stderr[-200:]); return False
        return True
    base = ["ffmpeg", "-loglevel", "error", "-y", "-f", "lavfi", "-i"]
    cases = [("plain.mp4", base + ["testsrc=s=320x180:d=1:r=24", "-c:v", "libx264", "-pix_fmt", "yuv420p", os.path.join(d, "plain.mp4")], "mp4", "h264", False),
             ("a9.bin", base + ["color=c=red@0.5:s=160x90:d=1:r=15,format=yuva420p", "-c:v", "libvpx-vp9", "-pix_fmt", "yuva420p", "-auto-alt-ref", "0", "-f", "webm", os.path.join(d, "a9.bin")], "webm", "vp9", True),
             ("a8.webm", base + ["color=c=blue@0.5:s=160x90:d=1:r=15,format=yuva420p", "-c:v", "libvpx", "-pix_fmt", "yuva420p", "-auto-alt-ref", "0", os.path.join(d, "a8.webm")], "webm", "vp8", True),
             ("opaque.webm", base + ["testsrc=s=640x360:d=1:r=30", "-c:v", "libvpx-vp9", os.path.join(d, "opaque.webm")], "webm", "vp9", False)]
    for name, cmd, kind, codec, alpha in cases:
        if not run(cmd):
            ok = False; continue
        p = os.path.join(d, name); k = detect_kind(p)
        s = summarize(p, k, ffprobe_json(p)) if k else None
        good = s is not None and k == kind and s["video"]["codec"] == codec and s["alpha"] == alpha
        print(f"selftest {name:12} detectado={k} codec={s and s['video']['codec']} alpha={s and s['alpha']} -> {'OK' if good else 'FALHOU'}")
        ok &= good
    # alpha: mascara fixa x alpha animado
    st = os.path.join(d, "static_alpha.webm"); an = os.path.join(d, "anim_alpha.webm")
    if run(base + ["testsrc=s=160x90:d=2:r=15,format=yuva420p,geq=lum='lum(X,Y)':cb='cb(X,Y)':cr='cr(X,Y)':a='if(gt(X,W/2),255,0)'", "-c:v", "libvpx", "-pix_fmt", "yuva420p", "-auto-alt-ref", "0", st]) and \
       run(base + ["testsrc=s=160x90:d=2:r=15,format=yuva420p,geq=lum='lum(X,Y)':cb='cb(X,Y)':cr='cr(X,Y)':a='if(gt(X,W*mod(T,2)/2),255,0)'", "-c:v", "libvpx", "-pix_fmt", "yuva420p", "-auto-alt-ref", "0", an]):
        import io, contextlib
        def alpha_of(pth):
            buf = io.StringIO()
            with contextlib.redirect_stdout(buf): cmd_alpha([pth, "--samples", "5", "--scale", "1"])
            return json.loads(buf.getvalue())
        a1, a2 = alpha_of(st), alpha_of(an)
        good = a1["static_matte_hypothesis"] is True and a2["static_matte_hypothesis"] is False
        print(f"selftest alpha estatico={a1['static_matte_hypothesis']} animado={a2['static_matte_hypothesis']} -> {'OK' if good else 'FALHOU'}"); ok &= good
    else:
        ok = False
    # extracao de audio (video com audio -> OGG Vorbis)
    av = os.path.join(d, "av.mp4"); og = os.path.join(d, "av.ogg")
    if run(base + ["testsrc=s=160x90:d=2:r=15", "-f", "lavfi", "-i", "sine=frequency=440:duration=2:sample_rate=48000", "-c:v", "libx264", "-pix_fmt", "yuv420p", "-c:a", "aac", "-shortest", av]):
        rc = cmd_extract_audio([av, og]); oi = ffprobe_json(og) if rc == 0 else None
        good = rc == 0 and oi["streams"][0]["codec_name"] == "vorbis" and abs(float(oi["format"]["duration"]) - 2.0) < 0.2
        print(f"selftest extract-audio -> {'OK' if good else 'FALHOU'}"); ok &= good
        ok &= cmd_extract_audio([os.path.join(d, "plain.mp4"), os.path.join(d, "x.ogg")]) == 1      # sem audio => rc 1
    else:
        ok = False
    open(os.path.join(d, "texto.txt"), "w").write("nao e video")
    ok &= detect_kind(os.path.join(d, "texto.txt")) is None
    big = summarize(os.path.join(d, "opaque.webm"), "webm", ffprobe_json(os.path.join(d, "opaque.webm")))
    ok &= any("maior que 480x272" in n for n in big["notes"]) and "frame_sequence_estimate" in big
    shutil.rmtree(d, ignore_errors=True)
    print("selftest:", "TUDO OK" if ok else "HOUVE FALHAS")
    return 0 if ok else 1


if __name__ == "__main__":
    if len(sys.argv) >= 2 and sys.argv[1] == "probe":
        sys.exit(cmd_probe(sys.argv[2:]))
    if len(sys.argv) >= 2 and sys.argv[1] == "alpha":
        sys.exit(cmd_alpha(sys.argv[2:]))
    if len(sys.argv) >= 2 and sys.argv[1] == "extract-audio":
        sys.exit(cmd_extract_audio(sys.argv[2:]))
    if len(sys.argv) >= 2 and sys.argv[1] == "psp-batch":
        from psp_video_batch import main as psp_batch_main
        sys.exit(psp_batch_main(sys.argv[2:]))
    if len(sys.argv) >= 2 and sys.argv[1] == "selftest":
        sys.exit(cmd_selftest())
    print(__doc__); sys.exit(2)
