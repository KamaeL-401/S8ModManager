<#
  게임 성능 기록(ETW). 관리자 PowerShell 에서 돌린다.
    .\Record-S8Trace.ps1 -Start
    (게임에서 잴 장면을 돌린다)
    .\Record-S8Trace.ps1 -Stop -Name council-cheat-on
  결과는 out\perf\<Name>-<시각>.etl 에 남고 WPA 로 연다.
#>
param(
    [switch]$Start,
    [switch]$Stop,
    [string]$Name = 'trace'
)

$ErrorActionPreference = 'Stop'
$principal = New-Object Security.Principal.WindowsPrincipal([Security.Principal.WindowsIdentity]::GetCurrent())
if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    throw '관리자 PowerShell 에서 돌려야 합니다(wpr 이 커널 기록을 켬).'
}

if ($Start -eq $Stop) { throw '-Start 와 -Stop 가운데 하나만 주세요.' }

if ($Start) {
    # CPU 표본(1ms)에만 호출 기록을 붙인다. wpr 의 CPU·GPU 묶음은 스레드 전환마다 호출 기록을 떠서
    # 그 비용이 게임 CPU 의 절반을 차지했다(12-14 시작 장면 기록). 스레드 전환은 기록하되 호출 기록은 안 뜬다.
    $xperf = "${env:ProgramFiles(x86)}\Windows Kits\10\Windows Performance Toolkit\xperf.exe"
    $etl = Join-Path $env:TEMP 's8-kernel.etl'
    & $xperf -on PROC_THREAD+LOADER+PROFILE+CSWITCH+DISPATCHER -stackwalk Profile -f $etl -BufferSize 1024 -MaxFile 4096 -FileMode Circular
    # 화면 갱신(Present) 시각으로 틀 시간 타임라인을 그린다. DXGI 공급자만 켠 사용자 세션.
    & $xperf -start S8Frames -on Microsoft-Windows-DXGI -f (Join-Path $env:TEMP 's8-frames.etl') -BufferSize 256
    Write-Host '기록 시작. 장면을 돌린 뒤 -Stop 으로 멈추세요.'
    return
}

$outDir = Join-Path $PSScriptRoot '..\..\out\perf'
New-Item -ItemType Directory -Force $outDir | Out-Null
$file = Join-Path (Resolve-Path $outDir) ("{0}-{1:yyyyMMdd-HHmmss}.etl" -f $Name, (Get-Date))
$xperf = "${env:ProgramFiles(x86)}\Windows Kits\10\Windows Performance Toolkit\xperf.exe"
& $xperf -stop S8Frames
& $xperf -stop
# 모듈 정보를 합쳐야 다른 컴퓨터·나중 분석에서도 기호를 찾는다.
& $xperf -merge (Join-Path $env:TEMP 's8-kernel.etl') (Join-Path $env:TEMP 's8-frames.etl') $file
Remove-Item (Join-Path $env:TEMP 's8-kernel.etl'), (Join-Path $env:TEMP 's8-frames.etl') -ErrorAction SilentlyContinue
Write-Host "저장: $file"
