"""Writes the rules the historical AI keeps for the romance events (historical-events.json)."""
import io, json, struct, sys, collections
from evdec import S, ev, parse
from evdoc import who, city, desc

def atoms(tree, barred=False):
    for x in tree:
        if x[0] in ('AND', 'OR'):
            yield from atoms(x[2], barred or bool(x[1]))
        elif x[0] != '?' and not barred and not x[1]:
            yield x[0], x[2]

# The conditions every one of which must hold: an OR's branches are not among them.
def musts(tree):
    for x in tree:
        if x[0] == 'AND' and not x[1]:
            yield from musts(x[2])
        elif x[0] not in ('AND', 'OR', '?') and not x[1]:
            yield x[0], x[2]

holds, rulers, enthroners, orders = [], [], [], []
for number, subs in sorted(S.items()):
    e = ev.get(number)
    if not e or not struct.unpack_from('<Q', e, 0x10)[0]: continue
    code = subs[0][1]
    out = []
    parse(code, 0, 4 + struct.unpack_from('<i', code, 12)[0], out, collections.Counter())
    needed = []
    for op, a in atoms(out):
        if op == 220 and 0 < a[0] < 9000:
            holds.append({'event': number, 'ruler': a[0], 'name': who(a[0]), 'cities': [c for c in a[1:] if c],
                          'cityNames': [city(c) for c in a[1:] if c]})
        if op == 200:
            needed += [r for r in a[:8] if 0 < r < 9000 and r not in needed]
        if op == 1332 and 0 < a[0] < 9000 and a[0] not in enthroners:
            enthroners.append(a[0])
    if needed:
        rulers.append({'event': number, 'rulers': needed, 'names': [who(r) for r in needed]})
    # What must have run before it (orders 120 and 125: an event, 115: a romance) and the
    # month it waits for (130, "at or after").
    after, romances, date = [], [], (0, 0)
    for op, a in musts(out):
        if op in (120, 125): after.append(a[0] + 501)
        if op == 115: romances.append(a[0])
        if op == 130 and a[2] == 3: date = (a[0], a[1])
    if number >= 501 and (after or romances):
        orders.append({'event': number, 'after': after, 'afterRomances': romances, 'year': date[0], 'month': date[1],
                       'what': desc(number)})
# Written by hand: the wars of the history that should not begin before their event.
TRUCES = [
    (619, 521, 35, '관도 대전(허유 전향) 전까지 조조와 원소'),
    (632, 521, 953, '조조의 남정 전까지 조조와 유표'),
    (632, 521, 954, '조조의 남정 전까지 조조와 유표'),
    (648, 521, 771, '마등의 조조 토벌 획책 전까지 조조와 마등'),
    (913, 35, 266, '공손찬의 최후 전까지 원소와 공손찬은 대치만 한다'),
    (605, 521, 952, '조조의 유비 토벌 전까지 조조와 유비'),
]
# Written by hand: the wars the history began once an event had run.
# The month an event's history happened in, where the game's own conditions hold years
# before it. By hand.
FLOORS = [
    # 헌제의 동귀와 허창 천도 (196)
    (586, 195, 7, '헌제의 장안 탈출'),
    (587, 196, 7, '헌제의 낙양 귀환과 비호 요청'),
    (588, 196, 8, '서황의 귀순'),
    (589, 196, 9, '허창 천도'),
    # 서주의 여포와 유비 (196~198)
    (590, 196, 10, '이호경식계'),
    (591, 196, 11, '구호탄랑계'),
    (592, 196, 12, '여포의 하비 탈취'),
    (914, 197, 3, '유비의 독립: 592 석 달 뒤에야 유비가 소패에 앉는다'),
    (831, 196, 12, '미축의 누이'),
    (597, 197, 1, '원술의 제위 참칭'),
    (598, 198, 4, '여포가 소패를 잃는다'),
    (774, 198, 9, '하후돈의 눈'),
    # 599 a month before 600 left 여포 a month in the flooded 하비, and in three plays of six his
    # force was 조조's before 600 could run. The two come in one month.
    (599, 198, 10, '하비 수공'),
    (600, 198, 12, '여포의 최후'),
    (857, 198, 1, '여포와 진궁'),
    # 원술·공손찬의 끝, 동승의 밀칙 (199~200)
    (913, 199, 3, '공손찬의 최후'),
    (522, 199, 12, '손책·주유와 이교'),
    (601, 199, 3, '동승의 밀칙'), (602, 199, 5, '청매자주'),
    (603, 200, 1, '동승의 계획 발각'), (604, 200, 1, '동승의 계획 발각'),
    (605, 200, 1, '조조의 유비 토벌'), (606, 200, 1, '유비군 흩어짐'), (607, 200, 1, '유비의 해명'),
    # 관도 (200~207)
    (861, 200, 1, '곽가의 십승십패'),
    (615, 200, 2, '조조의 관우 환대'),
    (613, 200, 4, '안량과 문추'),
    (609, 200, 4, '손책의 부상'),
    (610, 200, 5, '손책의 죽음'), (611, 200, 5, '손책과 우길'), (612, 200, 5, '손책과 우길'),
    (836, 200, 6, '노숙 천거'),
    (616, 200, 6, '유비의 편지'),
    (617, 200, 7, '관우의 천리행'),
    (618, 200, 8, '조운의 사관'),
    (620, 200, 10, '오소 급습'),
    (621, 201, 9, '유비의 유표 의탁'),
    (623, 202, 5, '원소의 죽음'), (624, 202, 5, '원소의 죽음'), (625, 202, 5, '원소의 죽음'),
    (626, 202, 9, '원담과 원상'),
    (832, 204, 8, '조비와 견씨'),
    (628, 205, 1, '원상의 북행'),
    (915, 207, 8, '오환 정벌'),
    # 삼고초려와 적벽 (207~210)
    (840, 207, 1, '서서의 등장'),
    (841, 207, 9, '서서의 어머니'), (842, 207, 10, '서서의 작별'), (843, 207, 10, '서서의 편지'),
    (629, 207, 10, '삼고초려'), (630, 207, 11, '삼고초려'), (631, 207, 12, '삼고초려'),
    (789, 208, 1, '제갈량을 의심하는 관우와 장비'), (790, 208, 2, '박망파'),
    (833, 203, 1, '감녕과 황조'), (834, 208, 1, '감녕의 귀순'), (835, 208, 1, '감녕의 귀순'),
    (632, 208, 7, '조조의 남정'),
    (634, 208, 8, '유표의 죽음'), (635, 208, 8, '유표의 죽음'),
    (636, 208, 9, '유종의 항복'),
    (779, 208, 10, '이교'), (780, 208, 10, '이교'),
    (637, 208, 10, '장간'),
    (638, 208, 11, '고육계'), (639, 208, 11, '고육계'),
    (640, 208, 11, '동남풍'),
    (642, 208, 12, '적벽'),
    (644, 209, 1, '적벽 승리 선언'),
    (645, 209, 1, '강릉 공방'), (646, 209, 6, '강릉 공방'),
    (647, 209, 10, '손상향과의 혼인'),
    (852, 210, 1, '손상향과 유비'), (853, 210, 2, '손상향과 유비'),
    (781, 210, 1, '뇌양의 방통'), (782, 210, 3, '뇌양의 방통'),
    (783, 210, 1, '여몽의 면학'), (784, 210, 6, '괄목상대'),
    # 서량과 익주 (211~215)
    (649, 211, 3, '마초의 거병'),
    (650, 211, 9, '한수 이간'),
    (808, 211, 10, '손상향의 귀국'), (809, 211, 10, '손상향의 귀국'), (810, 211, 10, '손상향의 귀국'),
    (791, 212, 1, '말릉을 건업으로'),
    (794, 213, 1, '감녕과 능통'), (795, 213, 1, '감녕의 백 기'), (796, 215, 8, '감녕과 능통'),
    (653, 213, 5, '위공'),
    (651, 213, 9, '마초의 장로 의탁'),
    (655, 213, 6, '낙성'),
    (656, 214, 1, '제갈량의 입촉'),
    (657, 214, 4, '마초의 귀순'),
    (660, 215, 7, '한중 평정'),
    (844, 215, 8, '합비'), (845, 215, 8, '합비'),
    (659, 216, 5, '위왕'),
    (806, 216, 1, '양수'), (807, 216, 1, '양수'),
    (811, 217, 3, '주태'), (812, 217, 3, '주태'),
    # 한중과 형주 (218~223)
    (813, 218, 1, '장비와 장합'), (814, 218, 3, '장비와 장합'),
    (856, 218, 6, '엄안과 황충'),
    (917, 219, 1, '정군산'), (918, 219, 1, '정군산'),
    (666, 219, 7, '한중왕'),
    (821, 219, 8, '관우와 화타'),
    (667, 219, 9, '조조와 손권의 밀약'),
    (668, 219, 10, '여몽의 형주 탈취'),
    (670, 219, 12, '관우의 죽음'), (907, 219, 12, '관우와 유봉'),
    (671, 220, 1, '조조의 죽음'),
    (672, 220, 10, '위제 즉위'),
    (673, 221, 4, '촉제 즉위'),
    (792, 221, 6, '곽씨와 견씨'), (793, 221, 6, '곽씨와 견씨'),
    (919, 221, 6, '장비의 죽음'),
    (846, 221, 7, '장포와 관흥'), (847, 221, 7, '장포와 관흥'),
    (674, 221, 8, '오왕'),
    (920, 222, 1, '이릉 서전'),
    (921, 222, 6, '이릉'), (922, 222, 6, '이릉'),
    (923, 223, 4, '유비의 죽음'),
    # 남정과 북벌 (225~234)
    (785, 225, 5, '노수'), (786, 225, 9, '만두'),
    (676, 225, 5, '남정'), (677, 225, 5, '남정'), (678, 225, 9, '칠종칠금'),
    (680, 228, 1, '천수'),
    (681, 228, 2, '강유'),
    (683, 228, 3, '가정'), (908, 228, 3, '가정'),
    (684, 228, 5, '읍참마속'),
    (685, 229, 4, '오제 즉위'),
    (924, 231, 2, '4차 북벌'),
    (817, 234, 1, '강유와 제갈량'), (818, 234, 1, '강유와 제갈량'),
    (925, 234, 8, '오장원'),
    (787, 272, 1, '양호와 육항'), (788, 272, 1, '양호와 육항'),
]
CAMPAIGNS = [
    (589, 521, 893, '허창 천도 뒤 조조는 이각을 친다'),
    (597, 521, 32, '원술의 제위 참칭 뒤 조조는 원술을 친다'),
]
with io.open(sys.argv[1], 'w', encoding='utf-8', newline='\n') as f:
    f.write('{\n  "note": "역사적 AI 가 연의전 사건을 위해 지키는 것. 게임의 사건 조건을 풀어 만든 표다(docs/research/romance-events). holds: 그 사건이 일어나기 전까지 군주가 가진 도시는 다른 AI 가 치지 않고, 아직 못 가진 도시는 그 군주가 먼저 노린다. rulers: 그 사건이 일어나기 전까지 이 군주들의 마지막 도시는 AI 가 치지 않는다. enthroners: 황제가 머무는 도시를 이 군주가 가진 동안 다른 AI 가 치지 않는다. campaigns: 그 사건이 일어난 뒤(sinceYear·sinceMonth 를 적으면 그 달부터) ruler 가 other 의 도시를 모두 노리고 다른 AI 는 그 도시를 치지 않는다. 손으로 적은 줄이다. floors: 그 사건의 역사가 일어난 달. 그 전에는 사건의 조건이 성립하지 않는 것으로 본다(플레이어의 연의전 화면에서도 실행할 수 없다). 손으로 적은 줄이다. orders: 그 사건보다 먼저 일어나야 하는 사건(after)과 연의전(afterRomances), 기다리는 날짜. 앞의 것이 모두 끝나고 날짜도 됐는데 사건이 여섯 달 넘게 성립하지 않거나 게임이 불가로 표시하면, 역사가 어긋난 것으로 보고 역사적 AI 의 제한을 모두 푼다. truces: 그 사건이 일어나기 전까지(또는 untilYear·untilMonth 까지) 두 군주의 AI 가 서로 치지 않는다. 손으로 적은 줄이다. 아직 못 가진 도시를 사건이 원하면 그 군주만 그 도시를 친다(여럿이면 가장 앞선 사건의 군주).",\n')
    f.write('  "truces": [\n' + ',\n'.join('    ' + json.dumps({'event': e, 'ruler': a, 'other': b, 'names': [who(a), who(b)], 'why': why}, ensure_ascii=False) for e, a, b, why in TRUCES) + '\n  ],\n')
    f.write('  "floors": [\n' + ',\n'.join('    ' + json.dumps({'event': e, 'year': y, 'month': m, 'why': why}, ensure_ascii=False) for e, y, m, why in FLOORS) + '\n  ],\n')
    f.write('  "campaigns": [\n' + ',\n'.join('    ' + json.dumps({'event': e, 'ruler': a, 'other': b, 'names': [who(a), who(b)], 'why': why}, ensure_ascii=False) for e, a, b, why in CAMPAIGNS) + '\n  ],\n')
    f.write('  "enthroners": %s,\n' % json.dumps(enthroners))
    f.write('  "enthronerNames": %s,\n' % json.dumps([who(r) for r in enthroners], ensure_ascii=False))
    for key, rows in (('orders', orders), ('holds', holds), ('rulers', rulers)):
        f.write('  "%s": [\n' % key)
        f.write(',\n'.join('    ' + json.dumps(r, ensure_ascii=False) for r in rows))
        f.write('\n  ]%s\n' % (',' if key != 'rulers' else ''))
    f.write('}\n')
print(len(holds), len(rulers), [who(r) for r in enthroners])
