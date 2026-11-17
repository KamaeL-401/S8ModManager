"""풍운 모드 예고편을 게임 녹화 영상에서 만든다.

녹화 영상의 장면을 SHOTS 표대로 잘라 1080p 로 줄이고, 장면마다 자막을 얹은 뒤
게임 소리를 빼고 배경음만 깐다. 끝에는 풍운 로고를 가운데 둔 마무리 장면을 붙인다.

    python tools/pungun-trailer/build_trailer.py <녹화.mp4> <배경음.mp3> <출력.mp4>

ffmpeg 가 PATH 에 있어야 한다. 새 녹화로 만들 때는 SHOTS 의 시각과 END_BACKGROUND 를 그 영상에 맞춘다.
"""
import argparse
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LOGO = os.path.join(ROOT, 'docs', 'design', 'pungun-logo.png')
WORK = os.path.join(ROOT, 'out', 'trailer-work')
FONT = 'C\\:/Windows/Fonts/HANBatangB.ttf'
FADE = 0.35
END = 7.0
END_BACKGROUND = 13  # 녹화에서 시작 화면이 보이는 시각. 마무리 장면 배경으로 흐리게 깐다.
END_TEXT = '1.0.0  ·  S8ModManager 0.0.2a 이상  ·  만든 사람 여름의 미사곡'

# (시작 초, 끝 초, 큰 자막, 작은 자막). 2026-11-17 녹화 기준. 자막은 비워도 된다.
SHOTS = [
    (0.3, 6.5, '', ''),
    (11.5, 17, '풍운 風雲', '삼국지8 리메이크 PK 확장 모드'),
    (33.5, 37.5, '난세의 이름', '13PK 위명 시스템'),
    (37.5, 41.2, '명성으로 위명을 열다', '6계통 · 위명 63종'),
    (42.3, 49.4, '', ''),
    (61, 66.5, '주점 위명 의뢰', '의뢰를 해내고 명성을 쌓는다'),
    (75, 78.5, '', ''),
    (99, 103.5, '단기접전', '무관 위명은 더 강한 패를 쥔다'),
    (104, 111.5, '', ''),
    (116, 121, '', ''),
    (124.5, 129.5, '', ''),
    (139.3, 144, '효과는 실제로 게임에 적용된다', '습격 · 전법 · 보주 · 부대 능력'),
    (162, 171, '위명을 바꾸다', ''),
    (172, 178, '', ''),
    (183, 189, '', ''),
    (222, 228, '이상위명 편집', '장수마다 꿈꾸는 위명을 정한다'),
]

ENCODE = ['-c:v', 'libx264', '-preset', 'medium', '-crf', '18', '-pix_fmt', 'yuv420p']


def text_file(name, text):
    # 한글 자막은 필터 문자열에 직접 넣으면 따옴표·쌍점 처리가 까다로워 파일로 넘긴다.
    path = os.path.join(WORK, name)
    with open(path, 'w', encoding='utf-8') as f:
        f.write(text)
    return path.replace('\\', '/').replace(':', '\\:')


def caption_filters(index, duration, big, small):
    t0, t1 = 0.4, duration - 0.3
    alpha = f"if(lt(t,{t0}),0,if(lt(t,{t0 + 0.5}),(t-{t0})/0.5,if(lt(t,{t1 - 0.5}),1,max(0,({t1}-t)/0.5))))"
    filters = ["drawbox=x=0:y=ih-250:w=iw:h=250:color=black@0.55:t=fill",
               f"drawtext=fontfile='{FONT}':textfile='{text_file(f'big{index}.txt', big)}':fontsize=76:fontcolor=0xF3E2B3:"
               f"x=(w-text_w)/2:y=h-215:shadowcolor=black@0.8:shadowx=3:shadowy=3:alpha='{alpha}'"]
    if small:
        filters.append(f"drawtext=fontfile='{FONT}':textfile='{text_file(f'small{index}.txt', small)}':fontsize=36:"
                       f"fontcolor=white:x=(w-text_w)/2:y=h-110:shadowcolor=black@0.8:shadowx=2:shadowy=2:alpha='{alpha}'")
    return filters


def build_shot(source, index, start, end, big, small):
    duration = end - start
    filters = ['scale=1920:1080:flags=lanczos', 'fps=30']
    if big:
        filters += caption_filters(index, duration, big, small)
    filters += [f'fade=t=in:st=0:d={FADE}', f'fade=t=out:st={duration - FADE:.2f}:d={FADE}']
    out = os.path.join(WORK, f'clip{index:02}.mp4')
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-ss', str(start), '-t', f'{duration:.3f}', '-i', source, '-an',
                    '-vf', ','.join(filters), *ENCODE, out], check=True)
    return out


def build_end_card(source):
    alpha = "if(lt(t,1.2),0,min(1,(t-1.2)/0.8))"
    graph = (f"[0:v]scale=1920:1080,boxblur=18:2,eq=brightness=-0.32,fps=30,trim=0:{END},setpts=PTS-STARTPTS[bg];"
             f"[1:v]scale=1120:-1,format=rgba,fade=t=in:st=0.3:d=1.0:alpha=1[logo];"
             f"[bg][logo]overlay=(W-w)/2:(H-h)/2-60:shortest=1,"
             f"drawtext=fontfile='{FONT}':textfile='{text_file('end.txt', END_TEXT)}':"
             f"fontsize=34:fontcolor=0xF3E2B3:x=(w-text_w)/2:y=h-200:shadowcolor=black@0.8:shadowx=2:shadowy=2:"
             f"alpha='{alpha}',fade=t=in:st=0:d=0.6,fade=t=out:st={END - 1.2}:d=1.2[v]")
    out = os.path.join(WORK, 'clip_end.mp4')
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-ss', str(END_BACKGROUND), '-t', str(END + 0.5), '-i', source,
                    '-loop', '1', '-t', str(END), '-i', LOGO, '-filter_complex', graph, '-map', '[v]', '-an',
                    *ENCODE, out], check=True)
    return out


def main():
    parser = argparse.ArgumentParser(description='풍운 예고편 만들기')
    parser.add_argument('source', help='게임 녹화 영상')
    parser.add_argument('music', help='배경음')
    parser.add_argument('output', help='만들 예고편 파일')
    args = parser.parse_args()
    os.makedirs(WORK, exist_ok=True)

    clips = [build_shot(args.source, i, *shot) for i, shot in enumerate(SHOTS)]
    clips.append(build_end_card(args.source))
    listing = os.path.join(WORK, 'list.txt')
    with open(listing, 'w', encoding='utf-8') as f:
        f.writelines(f"file '{c}'\n" for c in clips)

    total = sum(end - start for start, end, _, _ in SHOTS) + END
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-f', 'concat', '-safe', '0', '-i', listing, '-i', args.music,
                    '-map', '0:v', '-map', '1:a', '-c:v', 'copy',
                    '-af', f'atrim=0:{total:.2f},afade=t=in:d=0.5,afade=t=out:st={total - 4:.2f}:d=4,'
                           'loudnorm=I=-16:TP=-1.5',
                    '-c:a', 'aac', '-b:a', '192k', '-shortest', '-movflags', '+faststart', args.output], check=True)
    print(f'{args.output} ({total:.1f}초)')


if __name__ == '__main__':
    main()
