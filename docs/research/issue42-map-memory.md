# 이슈 42 조사와 외출 지도 BC7 시험

2026-12-15 · [신고 원문](https://github.com/KamaeL-401/S8ModManager/issues/42) · [1.2.25 조치](https://github.com/KamaeL-401/S8ModManager/issues/42#issuecomment-7725957746)

## 종료 중 접근 위반

매니저 1.2.24에서 종료 두 번 모두 같은 경로로 실패했다. 미리 만든 외출 지도가 DLL 전역 소멸 단계까지 남았고, 그때 마지막 참조를 놓으면서 D3D11 셰이더 리소스 뷰를 해제하다 AMD 드라이버에서 접근 위반이 발생했다. 로그의 ‘프로세스 끝남’은 DLL 분리 시작에 기록되므로 그 줄 뒤에도 전역 소멸이 진행된다.

| 근거 | 확인 내용 |
| --- | --- |
| 14:57:21, 15:01:33 | 두 번 모두 `atidxx64.dll+0x3D048`에서 `0xC0000005` |
| `XINPUT1_4.dll+0x2672A1` | 전역 `PreparedMap.ready`가 가진 공유 참조 정리. 배포 바이너리의 초기화·소멸 코드와 대조 |
| `XINPUT1_4.dll+0x6B5EC` | `MapAssets` 소멸 중 오프셋 `0x130`의 `BattleMapEnvironment` 공유 참조 정리. RTTI와 가상 함수 표로 소유자 확인 |
| D3D11 주소 | 로컬 심벌에서 `CShaderResourceView::Release`, `CLSDestroy`와 일치 |

1.2.24 대조 DLL의 SHA-256은 `0c724153681aa0f1aa93a6cb6b9b9eef705b4df71d22353c98959463c4de7558`이다. 위 RVA는 해당 파일 기준이다. 드라이버 내부에서 어떤 객체가 먼저 파기됐는지까지는 확인할 수 없다. 1.2.25의 `647779a`가 대기 지도 전역 소멸 경로를 제거했고 1.2.27에도 반영돼 있다.

## RAM 95% 경고와 중복 생성

경고는 두 번째 실행의 14:59:26에 한 번 발생했다. 95%는 시스템 물리 메모리 사용률이며 8,058 MiB는 게임 프로세스의 전용 커밋이다. 서로 다른 값이고 둘 다 VRAM 측정치로 쓸 수 없다. 사전 준비 완료 기록은 실행당 한 번씩이며 각각 27.557초, 12.144초가 걸렸다.

경고 시점의 스택 후보 주소는 로컬 D3D11 심벌에서 `Flush`, `FlushDeletionPool` 및 대기 경로와 일치한다. 신고 기록은 스택 메모리에서 주소 후보를 수집한다. 신고자 D3D11의 PDB 식별자와 원본 메모리 덤프가 없어 호출 순서와 RAM 사용처별 비중을 확정할 수 없다. 이 기록에 무한 생성의 증거는 없다.

수정 전 코드와 실제 지도로 다음 두 타이밍을 별도 재현했다. 신고자에게 이 순서가 발생했다는 증거는 없다.

| 조건 | 수정 전 GPU 로컬 사용량 | 수정 후, 동일한 v4 지도 |
| --- | ---: | ---: |
| 사전 준비 요청 후 첫 Present 전에 직접 열기. 다음 Present에서 미처 소비하지 않은 요청 실행 | 화면 표시 중 3,036 MiB. 닫은 뒤에도 대기 지도의 추적 자원 64개 잔류 | 1,609 MiB. 뒤늦은 준비 없음 |
| 백그라운드 준비 중 같은 경로 재요청 | 두 번째 생성 중 2,861 MiB | 1,434 MiB. 재요청 병합 |

## 이번 수정

- 직접 열 때 대기 요청을 소비하고, 준비 중이거나 이미 준비한 같은 경로의 요청을 합친다. 다른 장치에서 만든 지도는 재사용하지 않는다.
- 업로드 뒤 파일 매핑을 닫고 필요한 표와 카메라 값만 남긴다. v4 준비 직후 프로세스 작업 집합은 1,306 MiB에서 62 MiB로 줄었다. 여기에는 회수 가능한 파일 매핑 페이지가 포함된다.
- 사전 준비는 물리 메모리 4 GiB, 커밋 3 GiB, GPU 로컬 예산 2.5 GiB 이상의 여유가 확인될 때 허용한다. v4 호환을 고려한 보수적인 기준이다. 여유가 부족하면 첫 외출 시 직접 생성하므로 진입이 지연될 수 있다.
- RAM 사용률 90% 이상, 물리 여유 2 GiB 미만, 커밋 여유 1 GiB 미만 또는 GPU 로컬 예산 소진 시 대기 지도를 회수한다. 사용 중인 지도는 유지한다. RAM 부족과 취소 여부는 준비 도중에도 검사한다.
- 정상 게임 정리 전에 준비를 취소하고 대기 참조를 놓는다. 입성·취소·외출 실패 시 외출 DLL의 장치 컨텍스트와 NPC 상수 버퍼도 정리한다. 종료 절차를 건너뛰는 경로에서 전역 소멸자가 D3D에 진입하지 않도록 한다.
- 새 로그에 시스템 여유, 프로세스 커밋과 작업 집합, DXGI 로컬 사용량 및 예산을 구분해 기록한다. 덤프를 기록하는 스레드의 중복 덤프 진입을 막는다.

## BC7 비교

RTX 4070 Ti에서 게임 실행 없이 D3D11 지도 렌더러를 별도로 구동했다. 수정된 동일 렌더러에서 지도만 바꾸어 비교했다. GPU 수치는 DXGI가 보고한 시험 프로세스의 로컬 사용량이다.

| 측정 | 원본 v4 | 압축 v5 |
| --- | ---: | ---: |
| 지도 파일 | 1,308,522,732 B | 595,230,900 B |
| 텍스처 데이터 | 976,573,700 B | 263,281,136 B |
| 사전 준비 직후 GPU | 1,434 MiB | 754 MiB |
| 사전 준비 직후 프로세스 전용 커밋 | 1,679 MiB | 990 MiB |
| 지도 표시 6번째 프레임 GPU | 1,609 MiB | 929 MiB |

61장 중 45장은 BC7_UNORM을 GPU에 직접 올린다. 수풀·투명 경계·세부 데이터 등 16장은 RGBA8을 유지한다. 해상도와 총 647개 밉을 유지했고 텍스처 뒤의 재질·지형·인스턴스 데이터는 바이트 단위로 동일하다. v5는 텍스처별 크기와 밉 수 뒤에 DXGI 형식(u32)과 원본 첫 밉의 FNV-1a(u64)를 추가한다. 기존 수풀 자료와 대조할 때 이 지문을 사용한다.

1920×1080 다섯 시점 10,368,000픽셀 비교에서 RGB PSNR은 55.32 dB, 휘도 SSIM은 0.99905였다. 출력 알파가 다른 픽셀은 0개였다. BC7은 손실 압축이다. RGB 중 한 채널이라도 차이가 8/255를 넘는 픽셀은 966개였고 최대 차이는 64/255였다.

- 10회 개폐 시 압축 지도의 6번째 프레임은 매회 929 MiB였다. 닫고 GPU 처리가 끝나면 추적한 텍스처 61개와 주요 버퍼 3개는 모두 해제됐다.
- 반복 준비 검사 10,000회, 첫 Present 전 열기, 중복 요청, 파일 누락, 준비 취소, RAM 95% 모의 입력과 대기 지도 회수를 검사했다.
- 건녕에서 낙양까지 이동과 여행자 조우를 확인했다. 도로·도착 시나리오 16개는 원작 이벤트 선택과 재생을 모의 처리했다. 신고자 AMD 장치에서의 실게임 종료는 미검증이다.

## 재생성과 검증

저장소 루트에서 Microsoft DirectXTex의 texconv를 사용한다. 이번 시험의 texconv SHA-256은 `0b45ededa2cd2ef99e90bdbbc4c201ed96e1cf6497ce188c8a6aedca91f7fa3c`이다. 원본 v4는 보존한다.

```powershell
python tools/map-view/compress_bc7.py out/wind-travel/wind67/map-test/campaign.s8map out/wind-travel/wind67/bc7/campaign.s8map --texconv out/issue42-bc7/texconv.exe
dotnet build src/scripting/managed/S8.Titles/S8.Titles.csproj -c Release -o out/x64/Release/scripts/mods/s8.pungun
```

압축본이 존재하고 원본보다 오래되지 않았으면 빌드에서 압축본을 선택한다. VS x64 개발자 명령 프롬프트에서 아래 독립 시험을 실행할 수 있다. 사전 준비에 충분한 GPU 및 메모리 여유가 필요하다.

```bat
if not exist out\issue42-gpu mkdir out\issue42-gpu
cl /std:c++20 /EHsc /utf-8 /O2 tools\wind-travel\check-map-memory.cpp /Foout\issue42-gpu\check-map-memory.obj /Feout\issue42-gpu\check-map-memory.exe user32.lib d3d11.lib d3dcompiler.lib
out\issue42-gpu\check-map-memory.exe out\scheme-battle-test\game\scripts\mods\s8.pungun
```

## 시험 폴더와 복원

`out/scheme-battle-test/game`에 아래 세 파일만 교체했다. 원본은 `out/issue42-gpu/before-BC7` 아래 동일한 상대 경로에 있다. 복원 시 세 파일을 함께 되돌린다. 매니저의 대응 PDB는 `out/issue42-gpu/symbols`에 있다.

| 파일 | 시험본 SHA-256 |
| --- | --- |
| `xinput1_4.dll` | `f531cc62e597c073fdd228461c6b8b3e4c9ad6726ecdb255e3b571ad97cec07d` |
| `scripts/mods/s8.pungun/S8.Pungun.Travel.dll` | `d9fb03ff0147d94e9c92f2860663cc02afb3357bbf5818c1182fd492b7fd79cb` |
| `scripts/mods/s8.pungun/map-test/campaign.s8map` | `409505362be4330e08daf9e61283d16cf21c106bdc61411928e216a68e255aa0` |

새 매니저는 v1~v5를 읽는다. 기존 매니저는 v5를 읽지 못한다. 정식 배포 시 매니저와 풍운 데이터 패키지의 버전 및 업데이트 순서를 맞춰야 한다. 이번 검증 범위는 로컬 시험 폴더까지다.
