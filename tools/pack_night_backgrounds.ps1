# 밤 배경 그림을 풍운 모드(S8.Titles) 그림 꾸러미에 붙인다.
# 파일 이름: bg_<낮 그림>_night.png 또는 bg_<배경>_<계절>_<낮 그림>_night.png.
# 키는 0x4E7A0000 | 낮 그림 번호(TitleNightBackgrounds.cs 의 NightKeyBase 와 같아야 한다).
# 그림은 배경 꾸러미(0x98561b5c.fdata)에 붙는다. 빈 설명 파일({ "gameFiles": [] })에 묶은 뒤
# 덧붙일 자료는 pack_season_backgrounds.py 로 lz4 로 묶어 files/night.append.lz4 로,
# 색인 기록은 풍운 files/root.records 끝에 이어 붙이고 mod.json 의 크기·md5 를 고친다.
param(
    [Parameter(Mandatory)] [string] $Folder,
    [Parameter(Mandatory)] [string] $Manifest
)
$ErrorActionPreference = 'Stop'
$tool = "$PSScriptRoot\mod-assets\target\release\s8-mod-assets.exe"
foreach ($file in Get-ChildItem $Folder -Filter 'bg_*_night.png') {
    if ($file.Name -notmatch '_(\d+)_night\.png$') { throw "이름이 맞지 않습니다: $($file.Name)" }
    $key = '{0:x8}' -f (0x4E7A0000 -bor [int]$Matches[1])
    & $tool bg-pack $file.FullName $Manifest $key
    if ($LASTEXITCODE) { throw "붙이기 실패: $($file.Name)" }
    "$($file.Name) -> $key"
}
