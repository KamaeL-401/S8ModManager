# 모드 자산 도구

`cargo build --release --manifest-path tools/mod-assets/Cargo.toml`로 빌드합니다.

## 음악 묶음 만들기

```powershell
s8-mod-assets audio files/bgm.append assets/lineage-music.wav 1174511 assets/title-acquisition.wav -
```

출력 경로 뒤에 곡 파일과 반복 시작 표본 번호를 쌍으로 적습니다. 한 번만 재생하는 곡은 `-`를 씁니다. `.g1l`은 기존 압축 자료를 읽고, 나머지는 `ffmpeg`로 48킬로헤르츠 두 채널 곡으로 변환합니다. 음악 묶음은 곡 목록과 게임용 음원 자료를 담습니다. 위명 모드처럼 게임 엔진에 곡을 연결하는 재생 코드가 필요합니다.

## 모드 설정에 등록하기

```powershell
s8-mod-assets register mod.json append 0002/data/0x272c6efb.file files/bgm.append 76741720
s8-mod-assets register mod.json records 0002/root.rdb files/root.records
s8-mod-assets register mod.json records 0002/0xe2bf41b0.fdata files/extra.records 0002/root.rdb
s8-mod-assets register mod.json replace 0002/example.fdata files/example.fdata <원본해시>
```

같은 대상에 같은 항목이 있으면 그대로 둡니다. 다른 항목이 이미 등록되어 있으면 오류를 반환합니다. 모드 매니저가 게임 시작 때 `gameFiles`의 항목을 적용합니다. 목록 등록에는 이미 만든 게임 형식의 기록 파일을 사용합니다.

## 그림을 게임 꾸러미로 만들기

```powershell
s8-mod-assets png-pack assets/icon.png mod.json my_icon 1234abcd 5678abcd
```

위명 모드 파일 없이 그림을 변환하고, 꾸러미 조각과 색인 기록을 생성해 모드 설정에 등록합니다. 같은 모드에 다른 그림을 더할 때는 그림 이름과 두 자원 키를 바꿔 명령을 다시 실행합니다. 두 키는 게임 원본과 함께 사용하는 모드에서 쓰지 않는 열여섯진수 값으로 지정합니다.

대상은 원본 크기가 84,442,447바이트인 공용 그림 꾸러미 `0002/0x01e1e380.fdata`입니다. 그림의 가로와 세로는 각각 4에서 2048 사이의 2의 거듭제곱이어야 합니다. 투명도를 포함해 변환합니다. 그림 이름에는 영문자·숫자·밑줄을 최대 63바이트까지 쓸 수 있습니다.

같은 모드에 꾸러미 덧붙이기와 색인 기록 등록이 이미 있다면 그 자료 뒤에 새 항목을 붙입니다. 기존 자료 파일은 그대로 두고, 합친 새 파일 두 개를 만든 뒤 모드 설정이 그 파일들을 가리키도록 바꿉니다. 해당 대상이 다른 방식으로 등록돼 있거나 자원 키가 겹치면 작업을 중단합니다.
