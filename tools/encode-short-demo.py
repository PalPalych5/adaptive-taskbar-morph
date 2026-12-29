"""Encode an actual short-demo monitor recording; never manufactures a source."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import statistics
import subprocess


def run(ffmpeg, args):
    result = subprocess.run([str(ffmpeg), '-hide_banner', '-nostdin', *args],
                            capture_output=True, text=True, encoding='utf-8', errors='replace')
    if result.returncode:
        raise RuntimeError(result.stderr[-6000:])
    return result.stderr


def inspect(ffmpeg, path):
    log = run(ffmpeg, ['-i', str(path), '-map', '0:v:0', '-an', '-vf', 'showinfo',
                      '-fps_mode', 'passthrough', '-f', 'null', '-'])
    frames = re.findall(r'\bn:\s*\d+.*?pts_time:([\d.e+-]+).*?\bs:(\d+)x(\d+).*?\bchecksum:([A-F0-9]+)', log)
    if len(frames) < 2:
        raise RuntimeError('Cannot inspect decoded frame timestamps')
    pts = [float(f[0]) for f in frames]
    gaps = [b-a for a,b in zip(pts,pts[1:])]
    if min(gaps) <= 0:
        raise RuntimeError('Non-monotonic source timestamps')
    duration = pts[-1]-pts[0]+statistics.median(gaps)
    return {'width': int(frames[0][1]), 'height': int(frames[0][2]),
            'frames': len(frames), 'duration': duration, 'averageFps': len(frames)/duration,
            'maxGapSeconds': max(gaps),
            'identicalAdjacentFramesDuringScroll': sum(
                a[3]==b[3] for a,b in zip(frames,frames[1:]) if 1.1<float(a[0])-pts[0]<30.9)}


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('source', type=Path)
    parser.add_argument('--ffmpeg', type=Path, required=True)
    parser.add_argument('--poster-time', type=float, default=18)
    args=parser.parse_args()
    source=args.source.resolve(strict=True)
    output=source.parent
    metadata=json.loads(source.with_suffix('.json').read_text(encoding='utf-8'))
    if metadata.get('displaySurface')!='monitor' or metadata.get('route')!=['news','shop','music']:
        raise RuntimeError('Expected real monitor recording metadata for the three-scene route')
    if not 0<=args.poster_time<=32:
        raise RuntimeError('Poster timestamp must fall inside the recording')
    info=inspect(args.ffmpeg,source)
    if not 31.9<=info['duration']<=32.2 or info['averageFps']<59 or info['maxGapSeconds']>.1:
        raise RuntimeError('Capture timing needs a new take; no speed changes or synthesized frames: '+json.dumps(info))
    crop='crop=trunc(iw/2)*2:trunc(ih*0.6/2)*2:0:ih-trunc(ih*0.6/2)*2'
    final=output/'demo-short.mp4'
    if final.exists():
        raise RuntimeError('demo-short.mp4 already exists; preserve it and use a new take folder')
    # 2.2 Mbps * 32 s = 8.8 MB, with room for container overhead below 10 MB.
    for pass_number in [1,2]:
        target=['-f','null','-'] if pass_number==1 else ['-movflags','+faststart',str(final)]
        run(args.ffmpeg,['-i',str(source),'-map','0:v:0','-an','-t','32','-vf',crop,
            '-c:v','libx264','-preset','slow','-pix_fmt','yuv420p','-b:v','2200k',
            '-r','60','-fps_mode','cfr','-pass',str(pass_number),
            '-passlogfile',str(output/'encode-pass'),*target])
    if final.stat().st_size>10_000_000:
        raise RuntimeError('Encoded file exceeds the 10 MB target')
    poster=output/'demo-poster.png'
    run(args.ffmpeg,['-ss',str(args.poster_time),'-i',str(final),'-frames:v','1',str(poster)])
    run(args.ffmpeg,['-ss',str(args.poster_time),'-i',str(final),'-vf','scale=800:-2',
                    '-frames:v','1',str(output/'demo-poster-800.png')])
    encoded=inspect(args.ffmpeg,final)
    if encoded['frames']!=1920 or abs(encoded['duration']-32)>.02:
        raise RuntimeError('Final video does not have the expected 1920 frames / 32 seconds')
    report={'source':str(source),'sourceSha256':hashlib.sha256(source.read_bytes()).hexdigest(),
            'sourceInspection':info,'encodedInspection':encoded,'bytes':final.stat().st_size,
            'posterTime':args.poster_time,'visualReview':'PENDING','liveTaskbarResponse':'PENDING'}
    (output/'encoding-report.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps(report,indent=2))


if __name__=='__main__':
    main()
