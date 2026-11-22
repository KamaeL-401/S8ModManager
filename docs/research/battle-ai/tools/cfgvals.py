"""전투 AI 가 읽는 설정 값을 실행 중인 게임에서 읽는다(읽기만)."""
import pickle, struct
import live

d = pickle.load(open('diff.pkl', 'rb'))
names = [n for b, s, n in live.modules() if n.lower().endswith('san8rpk.exe')] if hasattr(live, 'modules') else []
base = None
for b, s, n in live.modules():
    if n.lower().endswith('san8rpk.exe'):
        base = b
cfg = base + 0x3BAE610
for off in (0x17d8, 0x17dc, 0x17e0, 0x17e4, 0x17f0, 0x17f4, 0x1894, 0x1898, 0x1b18, 0x1c48, 0x1c4c):
    raw = live.rd(cfg + off, 4)
    print('+%X = %d' % (off, struct.unpack('<i', raw)[0]) if raw else '+%X 읽기 실패' % off)
