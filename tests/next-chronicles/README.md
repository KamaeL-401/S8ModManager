# 차기판 연의전과 발탁 자격 재검사

[슬롯 표 및 범위](../../docs/research/wind-talent-and-scenery.md#4-연의전-슬롯-검증) · [사유지 미리보기](../../tools/next-estate/README.md)

저장소 최상위에서 Visual Studio x64 개발자 PowerShell로 실행한다. 설치본에는 쓰지 않는다. 아래 검사는 게임을 실행하지 않는다.

```powershell
$ErrorActionPreference = 'Stop'
$env:DOTNET_CLI_TELEMETRY_OPTOUT = '1'
python -B tests/next-chronicles/check_pk_slots.py out/scheme-battle-test/game
if ($LASTEXITCODE) { throw 'PK data' }
foreach ($variant in 'stock','next') {
    $dir = New-Item -ItemType Directory -Force "out/next-chronicles/$variant"
    $native = @('/nologo','/std:c++20','/EHsc','/utf-8')
    $managed = @()
    if ($variant -eq 'next') {
        $native += '/DPUNGUN_NEXT_CHRONICLES'
        $managed += '-p:DefineConstants=PUNGUN_NEXT_CHRONICLES'
    }
    foreach ($name in 'ChronicleLifecycleChecks','ChronicleResultPreviewChecks') {
        $base = Join-Path $dir.FullName $name
        cl.exe @native "/Fo:$base.obj" "/Fe:$base.exe" "tests/scripting/$name.cpp"
        if ($LASTEXITCODE) { throw "Compile $name" }
        & "$base.exe"
        if ($LASTEXITCODE) { throw "Run $name" }
    }
    dotnet build tests/next-chronicles/NextChronicles.csproj -c Release --artifacts-path $dir.FullName @managed
    if ($LASTEXITCODE) { throw 'Compile NextChronicles' }
    dotnet (Join-Path $dir.FullName 'bin/NextChronicles/release/NextChronicles.dll')
    if ($LASTEXITCODE) { throw 'Run NextChronicles' }
}
```

두 기능을 같이 컴파일할 때는 아래 명령으로 실제 풍운 C# 소스와 SDK만 따로 빌드한다. 이 결과물은 배포본이 아니다.

```powershell
dotnet build tools/next-estate/mod/EstateMod.csproj --artifacts-path out/next-chronicles/combined -c Release '-p:DefineConstants=PUNGUN_NEXT_CHRONICLES%3BPUNGUN_NEXT_ESTATE'
```

기본판은 57묶음, 차기판은 65묶음이다. 추가 슬롯은 네이티브와 SDK 양쪽이 같은 설정일 때만 쓸 수 있다. 예전 사용자 연의전 파일의 번호는 바꾸지 않는다.
