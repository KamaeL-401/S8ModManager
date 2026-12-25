"""풍운 모드 예고편을 게임 녹화 영상과 갈무리 사진에서 만든다.

SHOTS 표대로 녹화의 장면을 자르거나 사진을 천천히 당겨 1080p 장면으로 만들고, 장면마다 자막을 얹은 뒤
게임 소리를 빼고 배경음만 깐다. 끝에는 풍운 로고를 가운데 둔 마무리 장면을 붙인다.

    python tools/pungun-trailer/build_trailer.py <녹화 폴더> <갈무리 폴더> <배경음.mp3> <출력.mp4>

ffmpeg 가 PATH 에 있어야 한다. 새 녹화로 만들 때는 SHOTS 의 파일·시각과 END_BACKGROUND 를 그 영상에 맞춘다.
창 모드 녹화·갈무리(제목줄이 붙어 1440 보다 높은 것)는 아래쪽 2560x1440 만 잘라 쓴다.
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
END_BACKGROUND = ('화면 녹화 중 2026-11-26 095122.mp4', 2.5)  # 시작 화면. 마무리 장면 배경으로 흐리게 깐다.
END_TEXT = '풍운 1.1.0  ·  S8ModManager 0.0.3 이상  ·  만든 사람 여름의 미사곡'

# 2026-11-23~26 녹화·갈무리 기준. 구현되어 화면에 나온 것만 담는다.
# 녹화: (파일, 시작 초, 끝 초, 큰 자막, 작은 자막). 사진: (파일, None, 길이 초, 큰 자막, 작은 자막).
# 큰 자막 앞의 ^ 는 자막을 위쪽에 둔다(화면 아래에 게임 글자가 있는 장면).
REC = '화면 녹화 중 {}.mp4'
SHOT = '스크린샷 2026-11-{}.png'
SHOTS = [
    (REC.format('2026-11-26 095122'), 1.8, 5.0, '풍운 風雲', '삼국지8 리메이크 PK 확장 모드'),
    (REC.format('2026-11-26 190042'), 35.5, 43.0, '세력 기법', '매화 가지에 새긴 공통 기법 83종'),
    (REC.format('2026-11-26 190042'), 43.0, 52.0, '기법 개방서로 연다', '선행 기법을 따라 세력의 길을 정한다'),
    (SHOT.format('26 080653'), None, 4.5, '세력 고유 기법',
        '둔전제 · 동원술 · 맹습돌격 · 한실부흥 · 사병운용, 창업 세력은 셋 중 하나'),
    (REC.format('2026-11-24 172250'), 206.0, 214.5, '고급 연구', '임무명령에서 비책 · 방책 · 기법을 연구한다'),
    (REC.format('2026-11-24 172250'), 214.8, 220.5, '^비책 · 방책', '연구로 배우고 준비로 재고를 쌓는다'),
    (REC.format('2026-11-23 144629'), 15.6, 20.0, '^비책 발동', ''),
    (REC.format('2026-11-23 144629'), 40.4, 42.6, '', ''),
    (REC.format('2026-11-26 190042'), 19.0, 24.5, '특수 병종', '기법으로 여는 정예 병종'),
]

ENCODE = ['-c:v', 'libx264', '-preset', 'medium', '-crf', '18', '-pix_fmt', 'yuv420p']
FPS = 30


def text_file(name, text):
    # 한글 자막은 필터 문자열에 직접 넣으면 따옴표·쌍점 처리가 까다로워 파일로 넘긴다.
    path = os.path.join(WORK, name)
    with open(path, 'w', encoding='utf-8') as f:
        f.write(text)
    return path.replace('\\', '/').replace(':', '\\:')


def caption_filters(index, duration, big, small):
    t0, t1 = 0.4, duration - 0.3
    alpha = f"if(lt(t,{t0}),0,if(lt(t,{t0 + 0.5}),(t-{t0})/0.5,if(lt(t,{t1 - 0.5}),1,max(0,({t1}-t)/0.5))))"
    top = big.startswith('^')
    big = big.lstrip('^')
    band, line = ('0', '35') if top else ('ih-250', 'h-215')
    filters = [f"drawbox=x=0:y={band}:w=iw:h={150 if top and not small else 250}:color=black@0.55:t=fill",
               f"drawtext=fontfile='{FONT}':textfile='{text_file(f'big{index}.txt', big)}':fontsize=76:fontcolor=0xF3E2B3:"
               f"x=(w-text_w)/2:y={line}:shadowcolor=black@0.8:shadowx=3:shadowy=3:alpha='{alpha}'"]

    if small:
        filters.append(f"drawtext=fontfile='{FONT}':textfile='{text_file(f'small{index}.txt', small)}':fontsize=36:"
                       f"fontcolor=white:x=(w-text_w)/2:y={140 if top else 'h-110'}:shadowcolor=black@0.8:shadowx=2:shadowy=2:alpha='{alpha}'")

    return filters


def size_of(path):
    out = subprocess.run(['ffprobe', '-v', 'error', '-select_streams', 'v:0', '-show_entries', 'stream=width,height',
                          '-of', 'csv=p=0', path], check=True, capture_output=True, text=True).stdout
    width, height = (int(v) for v in out.strip().split(',')[:2])
    return width, height


def frame_filter(path):
    # 창 모드 화면은 위에 제목줄이 붙는다: 아래쪽 16:9 만 남긴다.
    width, height = size_of(path)
    if height > width * 9 // 16 + 8:
        content = width * 9 // 16
        return f'crop={width}:{content}:0:{height - content - 2},'

    return ''


def build_shot(path, index, start, end, big, small):
    still = start is None
    duration = end if still else end - start
    if still:
        # 사진은 조금씩 당겨 움직임을 준다.
        frames = int(duration * FPS)
        filters = [frame_filter(path) + 'scale=3840:-2:flags=lanczos',
                   f"zoompan=z='1+0.05*on/{frames}':x='iw/2-(iw/zoom/2)':y='ih/2-(ih/zoom/2)':d={frames}:s=1920x1080:fps={FPS}"]
        inputs = ['-loop', '1', '-t', f'{duration:.3f}', '-i', path]
    else:
        filters = [frame_filter(path) + 'scale=1920:1080:flags=lanczos', f'fps={FPS}']
        inputs = ['-ss', str(start), '-t', f'{duration:.3f}', '-i', path]

    if big:
        filters += caption_filters(index, duration, big, small)
    filters += [f'fade=t=in:st=0:d={FADE}', f'fade=t=out:st={duration - FADE:.2f}:d={FADE}']
    out = os.path.join(WORK, f'clip{index:02}.mp4')
    subprocess.run(['ffmpeg', '-v', 'error', '-y', *inputs, '-an', '-vf', ','.join(filters),
                    '-t', f'{duration:.3f}', *ENCODE, out], check=True)

    return out, duration


def build_end_card(recordings):
    name, at = END_BACKGROUND
    source = os.path.join(recordings, name)
    alpha = "if(lt(t,1.2),0,min(1,(t-1.2)/0.8))"
    graph = (f"[0:v]{frame_filter(source)}scale=1920:1080,boxblur=18:2,eq=brightness=-0.32,fps={FPS},"
             f"tpad=stop_mode=clone:stop_duration={END},trim=0:{END},setpts=PTS-STARTPTS[bg];"
             f"[1:v]scale=1120:-1,format=rgba,fade=t=in:st=0.3:d=1.0:alpha=1[logo];"
             f"[bg][logo]overlay=(W-w)/2:(H-h)/2-60:shortest=1,"
             f"drawtext=fontfile='{FONT}':textfile='{text_file('end.txt', END_TEXT)}':"
             f"fontsize=34:fontcolor=0xF3E2B3:x=(w-text_w)/2:y=h-200:shadowcolor=black@0.8:shadowx=2:shadowy=2:"
             f"alpha='{alpha}',fade=t=in:st=0:d=0.6,fade=t=out:st={END - 1.2}:d=1.2[v]")
    out = os.path.join(WORK, 'clip_end.mp4')
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-ss', str(at), '-t', '1', '-i', source,
                    '-loop', '1', '-t', str(END), '-i', LOGO, '-filter_complex', graph, '-map', '[v]', '-an',
                    '-t', str(END), *ENCODE, out], check=True)

    return out


def main():
    parser = argparse.ArgumentParser(description='풍운 예고편 만들기')
    parser.add_argument('recordings', help='게임 녹화 폴더')
    parser.add_argument('screenshots', help='갈무리 사진 폴더')
    parser.add_argument('music', help='배경음')
    parser.add_argument('output', help='만들 예고편 파일')
    args = parser.parse_args()
    os.makedirs(WORK, exist_ok=True)

    clips, total = [], END
    for index, (name, start, end, big, small) in enumerate(SHOTS):
        folder = args.screenshots if start is None else args.recordings
        clip, duration = build_shot(os.path.join(folder, name), index, start, end, big, small)
        clips.append(clip)
        total += duration

    clips.append(build_end_card(args.recordings))
    listing = os.path.join(WORK, 'list.txt')
    with open(listing, 'w', encoding='utf-8') as f:
        f.writelines(f"file '{c}'\n" for c in clips)

    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-f', 'concat', '-safe', '0', '-i', listing, '-i', args.music,
                    '-map', '0:v', '-map', '1:a', '-c:v', 'copy',
                    '-af', f'atrim=0:{total:.2f},afade=t=in:d=0.5,afade=t=out:st={total - 4:.2f}:d=4,'
                           'loudnorm=I=-16:TP=-1.5',
                    '-c:a', 'aac', '-b:a', '192k', '-shortest', '-movflags', '+faststart', args.output], check=True)
    print(f'{args.output} ({total:.1f}초)')


if __name__ == '__main__':
    main()
