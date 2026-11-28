"""Writes every romance event's conditions as Korean text, and counts the ones the AI can break."""
import collections, io, json, struct, sys
from evdec import S, ev, d, parse
import msg

G = msg.load()
N = {c['id']: c['name'] for c in json.load(io.open(r'C:\Program Files (x86)\Steam\steamapps\common\SAN8R\S8RPK_cheat_char.json', encoding='utf-8'))}
CITY = "양평 북평 계 남피 업 평원 북해 제남 진양 상당 하비 소패 복양 진류 허창 초 여남 낙양 홍농 장안 천수 무위 광릉 서평 한중 무도 성도 영안 자동 강주 영창 완 신야 양양 강하 상용 강릉 장사 영릉 무릉 계양 수춘 여강 말릉/건업 오 회계 시상 파양 건녕 운남 교지".split()
SPECIAL = {9001: '주인공', 9002: '주인공의 군주', 9003: '특수9003', 9005: '특수9005', 9040: '세력가', 9041: '세력나', 9042: '세력다',
           9050: '주인공 세력', 9051: '주인공'}
CMP = {0: '미만', 1: '이하', 2: '과 같음', 3: '이상', 4: '초과'}
EMPEROR = {0: '후한황제', 1: '영제', 2: '소제', 3: '헌제'}


def who(i): return SPECIAL.get(i) or N.get(i, '무장%d' % i)
def city(i): return CITY[i - 1] if 1 <= i <= 51 else '도시%d' % i
def cities(a): return ','.join(city(c) for c in a if c)
def desc(number):
    cell = G[216][number - 499] if 0 <= number - 499 < len(G[216]) else None
    return (msg.plain(cell) or '').replace('\n', ' ')


# kind: what part of the world a condition reads. The AI can break the first six.
def render(op, neg, a):
    no = ' (아님)' if neg else ''
    if op == 220: return '영토', '%s이(가) %s 지배%s' % (who(a[0]), cities(a[1:]), no)
    if op == 222: return '영토', '%s이(가) [%s] 가운데 %d곳 %s 지배%s' % (who(a[0]), cities(a[1:7]), a[8], CMP.get(a[7], '?'), no)
    if op == 225: return '영토', '%s이(가) %s%s 인접 도시 지배%s' % (who(a[0]), city(a[1]), ' 또는 그' if a[2] else '의', no)
    if op in (226, 227): return '영토', '%s이(가) 지방%d 의 도시를 %s 지배%s' % (who(a[0]), a[1], '모두' if op == 226 else '하나라도', no)
    if op == 210: return '도시 수', '%s의 지배 도시 %d %s%s' % (who(a[0]), a[2], CMP.get(a[1], '?'), no)
    if op in (212, 213): return '도시 수', '%s이(가) 지배하는 %s%d 의 도시 %d %s%s' % (who(a[0]), '주' if op == 212 else '지방', a[1], a[3], CMP.get(a[2], '?'), no)
    if op == 215: return '도시 수', '%s의 도시 수가 %s 보다 %s%s' % (who(a[0]), who(a[2]), CMP.get(a[1], '?'), no)
    if op == 230: return '도시 수', '%s이(가) 지배 중인 주 %d %s%s' % (who(a[0]), a[2], CMP.get(a[1], '?'), no)
    if op == 228: return '인접', '%s, %s 의 도시가 인접%s' % (who(a[0]), who(a[1]), no)
    if op == 200: return '세력 존속', '군주가 %s 인 세력이 존재%s' % (','.join(who(x) for x in a[:8] if x), no)
    if op == 205: return '세력 존속', '세력 수 %d %s%s' % (a[1], CMP.get(a[0], '?'), no)
    if op == 385: return '세력 존속', '%s의 혈연 세력이 단독으로 존재%s' % (who(a[0]), no)
    if op == 1332: return '황제', '%s이(가) %s 옹립%s' % (who(a[0]), EMPEROR.get(a[1], '?'), no)
    if op == 1330: return '황제', '%s 재위%s' % (EMPEROR.get(a[0], '?'), no)
    if op == 1331: return '황제', '%s이(가) %s 에 있음%s' % (EMPEROR.get(a[0], '?'), city(a[1]), no)
    if op == 440: return '동맹', '%s, %s 동맹%s' % (who(a[0]), who(a[1]), no)
    if op == 450: return '동맹', '%s 을(를) 치는 연합이 존재%s' % (who(a[0]), no)
    if op == 455: return '동맹', '%s이(가) %s 을(를) 치는 연합에 참가%s' % (who(a[1]), who(a[0]), no)
    if op in (330, 332): return '관작', '%s의 관작 %d %s%s' % (who(a[0]), a[2], CMP.get(a[1], '?'), no)
    if op == 360: return '관작', '관작이 %d 인 세력이 존재%s' % (a[0], no)
    if op == 348: return '관작', '국호 %d 을(를) 칭한 세력이 존재%s' % (a[0], no)
    if op in (625, 900, 1110, 680): return '무장 소속', '%s이(가) %s%s 세력에 소속%s' % (who(a[0]), who(a[1]), '의 혈연' if len(a) > 2 and a[2] else '의', no)
    if op == 630: return '무장 소속', '%s이(가) 세력에 소속%s%s' % (who(a[0]), '(방랑군 제외)' if a[1] else '', no)
    if op == 635: return '무장 소속', '%s, %s 같은 세력%s' % (who(a[0]), who(a[1]), no)
    if op == 650: return '무장 신분', '%s의 신분이 %d%s' % (who(a[0]), a[1], no)
    if op in (1120, 670): return '무장 위치', '%s이(가) %s 에 있음%s' % (who(a[0]), city(a[1]) if len(a) > 1 else '?', no)
    if op == 675: return '무장 위치', '%s이(가) %s 또는 인접 도시에 있음%s' % (who(a[0]), city(a[1]), no)
    if op == 130: return '날짜', '%d년 %d월 %s%s' % (a[0], a[1], CMP.get(a[2], '?'), no)
    if op == 120: return '순서', '사건 %d 실행 뒤 %d개월 %s%s' % (a[0] + 501, a[2], CMP.get(a[1], '?'), no)
    if op == 125: return '순서', '기본판 사건 %d 실행 뒤 %d개월 %s%s' % (a[0], a[2], CMP.get(a[1], '?'), no)
    if op == 115: return '순서', '연의전 %d 완료 뒤 %d개월 %s%s' % (a[0], a[2], CMP.get(a[1], '?'), no)
    if op in (150, 155): return '순서', '%s %d 완료%s' % ('연의전' if op == 150 else '사건', a[0], no)
    if op in (690, 695, 696, 703, 705, 1445, 1500, 1530): return '인간관계', '관계 조건(%d) %s%s' % (op, ' '.join(who(x) if x > 20 else str(x) for x in a), no)
    return '기타', '조건 %d %s%s' % (op, ' '.join(str(x) for x in a), no)


def leaves(tree, path=''):
    for x in tree:
        if x[0] in ('AND', 'OR'):
            yield from leaves(x[2], path + ('또는 ' if x[0] == 'OR' else '') + ('(전체 부정) ' if x[1] else ''))
        elif x[0] != '?':
            yield path, x


rom_of = {r['address']: r['number'] for r in d['romances']}
by_rom = collections.defaultdict(list)
kinds = collections.Counter()
events_with = collections.defaultdict(set)
atoms = collections.defaultdict(collections.Counter)
unknown = collections.Counter()
for number, subs in sorted(S.items()):
    e = ev.get(number)
    if not e: continue
    address = struct.unpack_from('<Q', e, 0x10)[0]
    if not address: continue
    code = subs[0][1]
    out = []
    parse(code, 0, 4 + struct.unpack_from('<i', code, 12)[0], out, unknown)
    lines = []
    for path, (op, neg, a) in leaves(out):
        kind, text = render(op, neg, a)
        kinds[kind] += 1
        events_with[kind].add(number)
        atoms[kind][text] += 1
        lines.append((kind, path + text))
    by_rom[rom_of.get(address, 0)].append((number, lines))

if __name__ == "__main__":
  with io.open(sys.argv[1], 'w', encoding='utf-8', newline='\n') as f:
      f.write('# 연의전 사건 발동 조건 (게임 자료 해독)\n\n')
      f.write('> **후속 검증.** [원본 각본 전체 분석과 사건 조회](../engi_20261128/README.md)에서 세 조건 트리와 모든 세부 각본을 확인했다. 아래 표는 첫 세부 각본의 가운데 트리만 읽은 초기 자료다. 아래의 ‘또는’ 중 명령 99997은 조건에 맞는 무장이 한 명 이상 있음을 뜻한다. 실제 OR는 99999다. 선행 사건 번호도 후속 [시간·순서 조건표](../engi_20261128/data/date_rules.csv)의 피연산자와 해석을 따른다.\n\n')
      f.write('게임이 실행 중에 들고 있는 사건 스크립트를 읽어 한글로 푼 것이다. 198년 시나리오에서 읽었고, 연의전에 딸린 사건 %d개가 대상이다.\n' % sum(len(v) for v in by_rom.values()))
      f.write('`주인공`·`주인공 세력`은 플레이어에 따라 바뀌는 자리다. 숫자로 남은 신분·관작·지방 번호는 아직 이름을 붙이지 못했다.\n\n')
      f.write('## 조건 종류별 수\n\n| 종류 | 조건 수 | 걸린 사건 수 |\n|---|---|---|\n')
      for kind, count in kinds.most_common():
          f.write('| %s | %d | %d |\n' % (kind, count, len(events_with[kind])))
      for kind in ('황제', '영토', '세력 존속', '동맹', '도시 수', '인접', '관작'):
          f.write('\n## %s 조건 모음\n\n' % kind)
          for text, count in atoms[kind].most_common():
              if '주인공' in text or '세력가' in text or '세력나' in text or '세력다' in text: continue
              f.write('- %s (%d회)\n' % (text, count))
      f.write('\n## 사건별 조건\n')
      for rom, events in sorted(by_rom.items()):
          f.write('\n### 연의전 %d\n\n' % rom)
          for number, lines in events:
              f.write('- **사건 %d** %s\n' % (number, desc(number)))
              for kind, text in lines:
                  f.write('  - [%s] %s\n' % (kind, text))
  print(kinds.most_common(), unknown.most_common(5))
  for kind in ('황제', '세력 존속', '동맹'):
      print(kind, [(t, c) for t, c in atoms[kind].most_common(40) if '주인공' not in t])
