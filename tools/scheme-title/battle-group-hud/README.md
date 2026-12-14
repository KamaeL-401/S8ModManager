# 전투맵 전투단 표시

이 폴더의 투명 PNG는 전투단 부대번호 테두리와 양쪽 부대 정보창 용 장식의 제작 원본이다. 기존 출진 상세창 명판과 파일 이름을 따로 쓴다.

| 부대장에게 유효한 전투단 | 부대번호 | 선택 부대 정보창 |
| --- | --- | --- |
| 없음 | 그리지 않음 | 그리지 않음 |
| 주인공 직속 ★1 | `battle-group-number-rare-1.g1t` | `battle-group-panel-rare-1.g1t` |
| 주인공 직속 ★2 | `battle-group-number-rare-2.g1t` | `battle-group-panel-rare-2.g1t` |
| 주인공 직속 ★3 | `battle-group-number-rare-3.g1t` | `battle-group-panel-rare-3.g1t` |
| 도시 고유 ★2 | `battle-group-number-normal-2.g1t` | `battle-group-panel-normal-2.g1t` |

## 배치 기준

아래 위치는 게임의 1920×1080 기준 UI에서 각 정보판 안의 좌표다. 다른 해상도에서는 정보판의 배율을 따라간다.

| 장식 | 원본 크기 | 화면 크기 | 원본 안의 기준점 | 기준점이 만나는 위치 |
| --- | --- | --- | --- | --- |
| 부대번호 | 128×128 | 37×41 | (64, 64) | 검은 번호표 중앙 |
| 왼쪽 용 | 512×512 | 218×218 | 약 (395, 268) | `>` 꼭짓점 (545, 128) |
| 오른쪽 용 | 512×512 | 218×218 | 좌우 반전 후 약 (117, 268) | `<` 꼭짓점 (11, 128) |

각 장식은 모든 단계에서 같은 크기와 기준점을 쓴다. 정보창의 청록 여의주는 입, 화면 오른쪽의 위 앞발, 아래 앞발 순서로 늘어난다. PNG의 패딩도 기준점에 포함된다.

## 변환과 패키징

프로젝트 루트에서 `python tools/scheme-title/build_battle_group_hud.py`를 실행하면 기존 풍운 텍스처 변환기를 사용해 `src/scripting/managed/S8.Titles/assets`에 비압축 BGRA G1T 8개를 쓴다. Release 빌드는 이 파일을 `assets/textures`로 복사한다. `out/battle-group-hud/battle-group-hud-textures.zip`은 게임 폴더 기준 `scripts/mods/s8.pungun/assets/textures/` 구조를 갖는 텍스처 패키지다.

`SetBattleGroupMark`에 같은 원본을 넘기면 네이티브에서 정보판별로 부대장 ID를 조회한다. `battle_group_panel.h`가
512×512 BGRA 원본을 읽을 때 수치와 깃발 쪽 경계를 흐리고 오른쪽 그림을 좌우 반전한다. 부대장과 부대번호 테두리는 반전하지 않는다.
