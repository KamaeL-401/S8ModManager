param(
    [Parameter(Mandatory)][string]$Video,
    [Parameter(Mandatory)][double]$Seconds,
    [Parameter(Mandatory)][string]$Output,
    [switch]$CropCaptions
)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/../..").Path
$template = Join-Path $root 'src/scripting/managed/S8.Titles/assets/lineage-ceremony-rim.g1t'
$frame = Join-Path ([IO.Path]::GetTempPath()) ("gallery-" + [guid]::NewGuid() + ".png")
$filter = 'scale=512:256:flags=lanczos'
if ($CropCaptions) { $filter = 'crop=iw*0.82:ih*0.82:iw*0.09:0,' + $filter }
try {
    & ffmpeg -loglevel error -ss $Seconds.ToString([Globalization.CultureInfo]::InvariantCulture) -i $Video -vf $filter -frames:v 1 $frame
    if ($LASTEXITCODE -ne 0) { throw '대표 장면 추출 실패' }
    & python -c "import sys,pathlib; sys.path.insert(0,sys.argv[1]); from build_titles import g1t,Image; pathlib.Path(sys.argv[4]).write_bytes(g1t(Image.open(sys.argv[2]).convert('RGBA'),pathlib.Path(sys.argv[3]).read_bytes()))" $PSScriptRoot $frame $template $Output
    if ($LASTEXITCODE -ne 0) { throw '게임 그림 변환 실패' }
} finally {
    if (Test-Path -LiteralPath $frame) { Remove-Item -LiteralPath $frame }
}
