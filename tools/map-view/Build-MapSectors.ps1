param(
    [string]$OutputDirectory = "$PSScriptRoot\..\..\out\map-sectors",
    [string]$Compiler = "${env:ProgramFiles(x86)}\Windows Kits\10\bin\10.0.26100.0\x64\fxc.exe"
)

$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory -Force -Path $OutputDirectory | Out-Null
$source = "$PSScriptRoot\..\..\src\scripting\managed\S8.Titles\assets\map-view.hlsl"
# 시험본은 atlas-direct 폴더에 이 파일이 있으면 지면 구역 교체를 사용한다.
& $Compiler /nologo /O3 /T ps_5_0 /E pixel /D ROAD_ATLAS=1 /D MAP_SECTORS=1 /Fo "$OutputDirectory\map-sectors.cso" $source
if ($LASTEXITCODE) { throw "전국도 구역 셰이더 컴파일 실패 ($LASTEXITCODE)" }
$battle = Join-Path (Split-Path $source) 'map-battle.hlsl'
& $Compiler /nologo /O3 /T ps_5_0 /E composite /D MAP_REFRACTION=1 /D ROAD_ATLAS=1 /Fo "$OutputDirectory\riverAtlas.cso" $battle
if ($LASTEXITCODE) { throw "수면 합성 컴파일 실패 ($LASTEXITCODE)" }
& $Compiler /nologo /O3 /T ps_5_0 /E composite /D MAP_REFRACTION=1 /Fo "$OutputDirectory\riverPaint.cso" $battle
if ($LASTEXITCODE) { throw "수면 합성 컴파일 실패 ($LASTEXITCODE)" }
foreach ($entry in 'screenReflection','downsampleRadiance','shoreCut') {
    & $Compiler /nologo /O3 /T ps_5_0 /E $entry /Fo "$OutputDirectory\$entry.cso" $battle
    if ($LASTEXITCODE) { throw "$entry 컴파일 실패 ($LASTEXITCODE)" }
}

$grass = Join-Path (Split-Path $source) 'map-grass.hlsl'
& $Compiler /nologo /O3 /T gs_5_0 /E grassPatch /D ROAD_ATLAS=1 /D MAP_SECTORS=1 /Fo "$OutputDirectory\grassPatch.cso" $grass
if ($LASTEXITCODE) { throw "전장 풀 배치 컴파일 실패 ($LASTEXITCODE)" }
& $Compiler /nologo /O3 /T ps_5_0 /E grassColor /D ROAD_ATLAS=1 /D MAP_SECTORS=1 /Fo "$OutputDirectory\grassColor.cso" $grass
if ($LASTEXITCODE) { throw "전장 풀 채색 컴파일 실패 ($LASTEXITCODE)" }
& $Compiler /nologo /O3 /T ps_5_0 /E heightFog /D MAP_SHADOWS=1 /Fo "$OutputDirectory\shadowFog.cso" $battle
if ($LASTEXITCODE) { throw "전국도 그림자 컴파일 실패 ($LASTEXITCODE)" }
# 「중」: 가벼운 메시로 그린 햇빛 깊이를 안개 단계에서 읽는다.
$shadow = Join-Path (Split-Path $source) 'map-shadow.hlsl'
& $Compiler /nologo /O3 /T ps_5_0 /E heightFog /D MAP_SUN=1 /Fo "$OutputDirectory\sunFog.cso" $battle
if ($LASTEXITCODE) { throw "전국도 햇빛 그림자 컴파일 실패 ($LASTEXITCODE)" }
& $Compiler /nologo /O3 /T vs_5_0 /E sunDepth /Fo "$OutputDirectory\sunDepth.cso" $shadow
if ($LASTEXITCODE) { throw "전국도 햇빛 깊이 컴파일 실패 ($LASTEXITCODE)" }
& $Compiler /nologo /O3 /T ps_5_0 /E sunLeaf /Fo "$OutputDirectory\sunLeaf.cso" $shadow
if ($LASTEXITCODE) { throw "전국도 햇빛 잎 컴파일 실패 ($LASTEXITCODE)" }
