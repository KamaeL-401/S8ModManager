# 차기판 명승지 모형 4곳

2026년 12월 14일 · 로컬 Blender 제작본. ‘바람이 가는 길’에 배치하거나 게임에 설치하지 않았다. 건물 배치와 양식은 외출 지도에서 알아보기 쉽게 각색한 시안이다. 역사 건축 복원도와 구별한다.

| Blender 컬렉션 | 안내 도시 후보 | 키 | 변형·조립한 요소 | 삼각형 |
|---|---|---|---|---:|
| 백마사 | 낙양 18 | baima | 석림 정원석, 일주문과 한 쌍의 백마상, 사찰 지붕을 4단씩 쌓은 쌍탑 | 9,434 |
| 감로사 | 오 45 | ganlu | 도강언 수로 일부를 축소·회전한 연못, 석교, 5층 탑, 주황 기와와 비각 | 7,107 |
| 한단 총대 | 업 5 | congtai | 만리장성 망루를 낮춘 쌍대와 누각 지붕, 두 단의 석축, 양쪽 석수 | 7,208 |
| 낭야대 | 낭야 56 | langya | 훼손된 망루와 성벽을 비석 기단과 유구로 재구성하고 문인상과 각석 배치 | 7,161 |

낭야대의 원작 안내 도시는 성양이다. 풍운의 도시 대응은 [연구 대조표](../wind-scenic-sites.csv)의 제안을 따랐다. 도시 번호는 위치를 안내할 때의 후보이며 월드 좌표를 확정하지 않는다.

## 작업본과 재생성

저장소의 `out/next-landmarks/` 아래에 네 컬렉션을 담은 `Landmarks.blend`, 정면 비교 그림 `Landmarks.png`, 각 키 이름으로 저장한 960×760 사시도 PNG가 있다. 비교 그림의 위쪽은 백마사·감로사, 아래쪽은 한단 총대·낭야대 순이다. 로컬 삼탈워의 캠페인 모델 19개와 원본 이미지 11장을 사용했다. 원본 설치 경로는 읽기만 한다. 게임 데이터가 포함된 산출물은 현행 배포 묶음에 넣지 않는다.

저장소 루트에서 Windows PowerShell 5.1, Python 3.13(NumPy·Pillow), Blender 5.1로 작업했다. 기본 설치 경로가 다르면 첫 명령에 `--data '삼탈워 설치 경로\data'`를 지정한다.

```powershell
python tools\next-landmarks\prepare.py
$blender = 'C:\Program Files\Blender Foundation\Blender 5.1\blender.exe'
$env:BLENDER_USER_RESOURCES = (Resolve-Path out\next-landmarks).Path + '\studio'
& $blender -b --factory-startup --python-exit-code 1 -P tools\next-landmarks\build.py
& $blender -b --factory-startup --python-exit-code 1 -P tools\next-landmarks\check.py
```

- [prepare.py](../../../tools/next-landmarks/prepare.py)는 캠페인 모델의 첫 LOD, 재질, 기본색 텍스처를 읽고 각 입력의 팩 이름과 SHA-256을 `sources.json`에 남긴다. 기존 로컬 tw-blender의 팩 인덱스·정점 해석 방식을 참고했다. 훼손된 성벽의 회색 임시 재질은 같은 계열 망루의 석재 텍스처로 대체한다.
- [build.py](../../../tools/next-landmarks/build.py)는 모델 축과 UV를 변환하고 지붕 모서리, 기단 기울기, 바위 윤곽을 바꾼다. 기둥, 창호, 나무, 물과 단상은 별도 메시로 생성한다. `sites.json`에서 장소별 사용 모델을 확인할 수 있다.
- [check.py](../../../tools/next-landmarks/check.py)는 저장한 블렌드 파일을 새 프로세스에서 열어 네 컬렉션, 명승 및 건물 사용, 산 모델 미사용, UV·재질·기준점, 메시 유효성, 내장 이미지 상태를 확인한다. 비교 렌더에만 임시 배치를 사용하고 원본 파일에 다시 쓰지 않는다.

이번 확인에서 네 곳 모두 통과했다. 총 30,910삼각형, 중복을 제외한 메시 62개, 내장 이미지 11장이다. 각 사시도에서 알파가 있는 영역은 이미지 테두리 안쪽이다.

## 이후 배치 단계

1. 새 지도 편집본에서 각 컬렉션을 인스턴스화한다. 원점은 받침 바닥의 중앙이고 입구는 로컬 -Y 방향이다. 받침은 시안용이므로 실제 지형에 맞춰 외곽을 낮추거나 제거하고 길과 접하는 입구 쪽에 접근점을 둔다.
2. [지형 표본화](../../../tools/wind-travel/terrain.py)는 현재 원본 오브젝트의 컬렉션 이름으로 장애물을 판정한다. 인스턴스 이름만 바꿔도 장애물이 생기는 것으로 간주하지 말고, 새 컬렉션의 장애물과 접근 가능 셀을 따로 검증한다.
3. 3D 표식·이동 목표·방문 키를 연결한 뒤 거리별 가독성, 도로와 도시 깃발의 겹침, 시련을 마친 뒤의 복귀를 확인한다. 현재는 게임 좌표, 방문·시련, 연의전 슬롯을 예약하지 않았다.
