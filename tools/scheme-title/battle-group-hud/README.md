# 전투맵 전투단 표시

이 폴더의 투명 PNG는 전투단 부대번호 테두리와 선택 부대 정보창 오른쪽 용 장식의 제작 원본이다. 기존 출진 상세창 명판과 파일 이름을 따로 쓴다.

| 부대장에게 유효한 전투단 | 부대번호 | 선택 부대 정보창 |
| --- | --- | --- |
| 없음 | 그리지 않음 | 그리지 않음 |
| 주인공 직속 ★1 | `battle-group-number-rare-1.g1t` | `battle-group-panel-rare-1.g1t` |
| 주인공 직속 ★2 | `battle-group-number-rare-2.g1t` | `battle-group-panel-rare-2.g1t` |
| 주인공 직속 ★3 | `battle-group-number-rare-3.g1t` | `battle-group-panel-rare-3.g1t` |
| 도시 고유 ★2 | `battle-group-number-normal-2.g1t` | `battle-group-panel-normal-2.g1t` |

## 배치 기준

아래 크기는 2048×1152 전투 스크린샷에서 확인한 합성 기준이다. 실제 연결 시 각 UI 요소의 위치와 배율을 따라간다.

| 장식 | 원본 크기 | 화면 크기 | 원본 안의 기준점 | 기준점이 만나는 위치 |
| --- | --- | --- | --- | --- |
| 부대번호 | 128×128 | 40×44 | (64, 64) | 검은 번호표 중앙 |
| 정보창 용 | 512×512 | 148×148 | (228, 256) | 흰색 정보창 오른쪽 꼭짓점 |

각 장식은 모든 단계에서 같은 크기와 기준점을 쓴다. 정보창의 청록 여의주는 입, 화면 오른쪽의 위 앞발, 아래 앞발 순서로 늘어난다. PNG의 패딩도 기준점에 포함된다.

## 변환과 패키징

프로젝트 루트에서 `python tools/scheme-title/build_battle_group_hud.py`를 실행하면 기존 풍운 텍스처 변환기를 사용해 `src/scripting/managed/S8.Titles/assets`에 비압축 BGRA G1T 8개를 쓴다. Release 빌드는 이 파일을 `assets/textures`로 복사한다. `out/battle-group-hud/battle-group-hud-textures.zip`은 게임 폴더 기준 `scripts/mods/s8.pungun/assets/textures/` 구조를 갖는 텍스처 패키지다.

현재 `SetBattleGroupPlaque`가 그리는 대상은 출진 상세창이다. 전투맵에서 자동 표시하려면 지도상의 각 번호표와 선택 부대 정보창이 사용하는 부대장을 확인한 뒤 위 텍스처를 해당 UI에 연결해야 한다.
