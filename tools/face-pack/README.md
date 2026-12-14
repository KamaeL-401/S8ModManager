# 얼굴 묶음 만들기

게임 자원(추가 판매 얼굴 묶음 `DLCFace_N`)으로 새 초상을 넣는 도구.

```powershell
python tools\face-pack\build_face_pack.py --game "C:\Program Files (x86)\Steam\steamapps\common\SAN8R" `
  --prefix scripts\mods\s8.pungun\files\candidate.append --out out\face-pack 5892=그림폴더
```

그림 폴더에는 `anime.png`, `center.png`, `ss.png`, `otomo.png` 를 견본 크기대로 둔다.
번호는 5000~5399(견본 5000), 5500~5899(견본 5500, `_pk_` 이름)만 된다.

## 결과

| 파일 | 쓰는 곳 |
|---|---|
| `faces.append` | `0x01e1e380.fdata` 에 `--prefix` 다음으로 붙인다 |
| `faces.records` | `root.rdb` 의 `records` 에 더한다 |
| `faces.overrides` | `root.rdb` 의 등록표 기록을 같은 길이로 덮는다. 관리자는 아직 못 한다 |
| `dlcFaces.json` | `mod.json` 의 `dlcFaces` |

## 꼭 지킬 것

- 자료는 파일 번호 8(`0x01e1e380.fdata`)에 붙인다. `MountPoint_*` 뒤에 붙이면 읽히지 않는다.
- 압축하지 않고 머리 +0x2e 를 0, +0x30 에 순환 중복 검사값을 넣는다.
- 묶음 등록표는 `SLECommonResource.motor.kidsobjdb` 의 화면 배치 객체 504개에 사본이 있다.
  하나라도 빠지면 그 화면에서 요청이 실패하고, 그 뒤 번호 초상까지 그려지지 않는다.
- 기준 크기 `--base` 는 모드를 붙이기 전 크기(84442447)다. 설치된 파일 크기를 쓰면 안 된다.
