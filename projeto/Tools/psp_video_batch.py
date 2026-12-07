#!/usr/bin/env python3
"""Converte recursivamente vídeos de assets/mods para o formato PSP.
A saída mantém os caminhos relativos: vídeo -> .pmf, áudio -> .ogg e alpha -> .mask.
"""
import argparse, json, os, shutil, subprocess, sys, tempfile
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent / 'pmftools' / 'tools'))
from mp4_to_pmf import convert as make_pmf
VC = Path(__file__).resolve().parent / 'video_converter.py'

def run(cmd):
    r = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if r.returncode:
        raise RuntimeError(r.stderr[-500:] or 'comando falhou')

def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument('src'); ap.add_argument('dst'); ap.add_argument('--template', required=True)
    ap.add_argument('--fit', choices=('crop','letterbox'), default='crop')
    ap.add_argument('--report', default='psp-video-report.json')
    a = ap.parse_args(argv); src, dst = Path(a.src).resolve(), Path(a.dst).resolve()
    if src == dst: ap.error('src e dst devem ser diferentes')
    if shutil.which('ffmpeg') is None or shutil.which('ffprobe') is None: ap.error('ffmpeg/ffprobe ausentes')
    results = []; failed = []
    for p in sorted(src.rglob('*')):
        if not p.is_file() or p.suffix.lower() not in ('.mp4','.webm','.avi','.mov'): continue
        rel = p.relative_to(src); outbase = (dst / rel).with_suffix(''); outbase.parent.mkdir(parents=True, exist_ok=True)
        work = Path(tempfile.mkdtemp(prefix='pspvid_'))
        try:
            info = json.loads(subprocess.check_output(['ffprobe','-v','error','-show_streams','-show_format','-of','json',str(p)], text=True))
            v = next(x for x in info['streams'] if x.get('codec_type') == 'video')
            alpha = str((v.get('tags') or {}).get('alpha_mode','')) == '1' or str(v.get('pix_fmt','')).startswith('yuva')
            vf = 'scale=480:272:force_original_aspect_ratio=increase,crop=480:272' if a.fit == 'crop' else 'scale=480:272:force_original_aspect_ratio=decrease,pad=480:272:(ow-iw)/2:(oh-ih)/2:black'
            mp4 = work / 'video.mp4'
            run(['ffmpeg','-hide_banner','-loglevel','error','-y','-i',str(p),'-an','-vf',vf+',fps=30000/1001,format=yuv420p','-c:v','libx264','-profile:v','baseline','-level','3.0','-bf','0','-refs','1','-movflags','+faststart',str(mp4)])
            pmf = outbase.with_suffix('.pmf'); make_pmf(str(mp4), str(pmf), a.template)
            audio = outbase.with_suffix('.ogg')
            has_audio = any(x.get('codec_type') == 'audio' for x in info.get('streams', []))
            if has_audio:
                run(['ffmpeg','-hide_banner','-loglevel','error','-y','-i',str(p),'-vn','-ac','2','-ar','44100','-c:a','libvorbis','-q:a','4',str(audio)])
            mask = None
            if alpha:
                mask = outbase.with_suffix('.mask')
                run(['ffmpeg','-hide_banner','-loglevel','error','-y','-i',str(p),'-vf',vf+',format=gray','-frames:v','1','-f','rawvideo','-pix_fmt','gray',str(mask)])
                if mask.stat().st_size != 480*272: raise RuntimeError('máscara com tamanho diferente de 480x272')
            results.append({'input':str(rel),'pmf':str(pmf.relative_to(dst)),'audio':str(audio.relative_to(dst)) if has_audio else None,'alpha':alpha,'mask':str(mask.relative_to(dst)) if mask else None})
        except Exception as e:
            failed.append({'input':str(rel),'error':str(e)})
        finally: shutil.rmtree(work, ignore_errors=True)
    Path(a.report).write_text(json.dumps({'videos':results,'failed':failed}, indent=2, ensure_ascii=False)+'\n', encoding='utf-8')
    print('PSP vídeo: %d convertidos, %d falhas' % (len(results), len(failed)))
    for x in failed: print('FALHA', x['input'], x['error'])
    return 1 if failed else 0
if __name__ == '__main__': sys.exit(main())
