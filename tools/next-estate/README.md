# 차기 버전 사전 작업 · 사당의 사유지

빌드 기호 `PUNGUN_NEXT_ESTATE`를 켠 별도 프로젝트에서만 사당 메뉴에 「사유지」를 등록한다. 현재 풍운 프로젝트는 기호를 정의하지 않는다. 이 폴더의 빌드는 모드 설치, 게임 실행, 시험용 세이브 변경을 수행하지 않는다.

## 조작 미리보기

F2는 저택·서재·정원·장서실이 있는 예시, F3은 본채와 네 별채가 모두 들어선 예시, F4는 대저택 증축 첫 달을 불러온다. 세 단축키는 미리보기에서만 동작하며 기존 미리보기 상태를 초기화한다. F4 후 Space를 세 번 눌러 기초, 골조, 지붕 마감, 준공 순으로 확인한다.

저장소 루트에서 다음 명령을 실행한다. Windows용 .NET 10 Desktop Runtime과 SDK가 필요하다. 시험게임 설치 폴더는 읽지 않는다.

```powershell
dotnet build tools/next-estate/preview/EstatePreview.csproj -c Release -m:1 --artifacts-path out/next-estate/worksite
& .\out\next-estate\worksite\bin\EstatePreview\release\EstatePreview.exe
```

빈터에는 건설 가능 여부를 표시한다. 별채가 완공되면 건물에 초점을 두거나 공사가 진행 중일 때만 이름표가 나타난다. 전경 위의 본채나 빈터에 마우스를 올리면 왼쪽에 현재 단계와 개방 조건, 공사비, 기간이 표시된다. 금색 더하기가 있는 곳을 눌러 일람에서 건물을 고른 뒤 결정한다. 자물쇠는 개방 전, 시계는 공사 중, 체크는 완료를 뜻한다. 「전경 감상」은 표식과 건설 입력을 숨긴다. 「사유지 관리」나 뒤로 가기로 돌아온다. 「다음 달」이나 Space로 시간을 진행한다. ESC와 마우스 오른쪽 버튼은 뒤로, R은 초기화다. 미리보기는 유비·성도·금 10,000으로 시작한다. 조작 결과는 실행 중에만 유지된다.

[전경과 건물 그림](art/)을 [변환 도구](art/Program.cs)로 G1T 묶음으로 만들고 차기판 어셈블리에 포함한다. [공통 배치 코드](../../src/scripting/managed/S8.Titles/EstateScene.cs)에서 그림·문구·터 위치를 결정한다. 실제 게임에서는 기본 건설 일람을 쓰고 월 경과를 기다린다. 미리보기에서는 일람과 글꼴을 모사하고 날짜와 다음 달 단추를 덧붙인다.

## 상태와 범위

공사 중에는 해당 터에 작업 현장이 보인다. 한 달짜리 공사는 한 장면, 두 달짜리는 두 장면, 세 달짜리는 세 장면을 거친다. 정원과 연무장에는 연못 조성과 울타리 설치 그림이 있다. 장서실·다실·침실 증설은 본채 앞에 목수와 자재가 나타난다. 「전경 감상」에서도 작업 현장은 유지된다. 공사비와 준공 시점은 그대로이며, 목표 건물과 준공 예정 월에서 현재 공정을 계산한다. 완공 전에는 기존 건물의 단계와 개방 범위를 유지한다.

- [13PK 본거지](https://www.gamecity.ne.jp/sangokushi13/wpk/features4.html)의 개인 거처와 [CK3 사유지](https://ck3.parawikis.com/wiki/庄园)의 본채·일반 건물·실내 증설 구분을 참고했다. 부지와 기간은 풍운용 시안이다.
- 가운데 본채와 주변 별채 네 곳을 관리한다. 초당, 저택, 대저택 순으로 별채 2·3·4곳과 실내 1·2·3칸을 연다. 서재, 객당, 연무장, 정원, 공방 중 한 종류당 하나씩 지을 수 있고 상한은 본채 단계다. 장서실·다실·침실은 본채에서 증설한다.
- 첫 착공 도시를 거처로 고정한다. 다른 도시에서는 조회만 허용한다. 주인공의 소지금과 개인별 공사 한 건을 쓰며 도시 금과 도시 건설 대기열은 건드리지 않는다. 인물 번호별 건설 상태와 준공 예정 월은 `s8.pungun.estate.v1`에 기록한다.
- [상태와 건물표](../../src/scripting/managed/S8.Titles/Estate.cs) · [게임 화면](../../src/scripting/managed/S8.Titles/TitleEstate.cs) · [메뉴·입력 연결](../../src/scripting/managed/S8.Titles/TitleMod.cs)
- 독서·교류·수련 등 용도는 화면에만 표시한다. 실제 활동 보너스, 동거인, 거처 이전은 미구현이다. 현 게임에는 설치하지 않았다.

## 모의 검증

```powershell
dotnet out/next-estate/worksite/bin/EstatePreview/release/EstatePreview.dll --verify out/next-estate/worksite
dotnet build tools/next-estate/mod/EstateMod.csproj -c Release -m:1 -p:EstateDisabled=true --artifacts-path out/next-estate/control
```

첫 명령은 12회 공사를 클릭으로 진행해 각 단계의 미개방·비용 부족·중복·취소·JSON 재개·월 경과·최고 단계와 최종 잔액을 점검한다. 잠긴 터와 감상 모드 입력도 확인한다. 초기, 공사 중, 중간, 잠금, 일람, 완공, 정원 선택, 전경 감상 화면을 PNG로 생성한다. 둘째 명령은 기능을 끄고 같은 관리 코드를 빌드한다. 두 빌드는 검증 전용이며 배포에 필요한 전체 자산을 복사하지 않는다.

게임에서 확인할 항목은 사당의 기록서·야간 독서와 공존, 실제 일람 선택 및 취소, 패드·ESC 복귀, 타지 체류 및 주인공 교체, 월 경과 중 저장 후 복구, 도시 건설과 사유지 공사 동시 진행이다.
