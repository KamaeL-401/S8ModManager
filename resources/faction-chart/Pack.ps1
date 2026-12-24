$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
# 받은 그림판(faction-chart-atlas.png·json)에서 쓸 조각만 잘라 2048x2048 무압축 g1t 하나로 묶는다.
# 작게 그리는 조각(요구 명판·결속 매듭)은 미리 줄여 둔다: 게임은 축소 단계 그림 없이 그려 크게 줄이면 거칠다.
$source = Get-Content -LiteralPath (Join-Path $PSScriptRoot 'faction-chart-atlas.json') -Raw | ConvertFrom-Json
$sheet = [Drawing.Bitmap]::new((Join-Path $PSScriptRoot $source.image))
$plates = [Drawing.Bitmap]::new((Join-Path $PSScriptRoot 'plates.png'))
$duties = [Drawing.Bitmap]::new((Join-Path $PSScriptRoot 'duty-plates.png'))
$atlas = [Drawing.Bitmap]::new(2048,2048)
$paint = [Drawing.Graphics]::FromImage($atlas)
$paint.CompositingMode = [Drawing.Drawing2D.CompositingMode]::SourceCopy
$paint.InterpolationMode = [Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
$paint.PixelOffsetMode = [Drawing.Drawing2D.PixelOffsetMode]::HighQuality
$regions = [ordered]@{}
$parts = @(
    @('council-background','council-background',4,4,1672,941),
    @('divider','divider',1690,4,32,492),
    @('demand','demand',4,960,280,84),
    @('cohesion-1','cohesion-01-breaking',4,1060,128,128),
    @('cohesion-2','cohesion-02-weak',136,1060,128,128),
    @('cohesion-3','cohesion-03-normal',268,1060,128,128),
    @('cohesion-4','cohesion-04-strong',400,1060,128,128),
    @('cohesion-5','cohesion-05-very-strong',532,1060,128,128),
    @('assign','assign',664,1060,128,128),
    @('assign-disabled','assign-disabled',796,1060,128,128),
    @('faction-name',[Drawing.Rectangle]::new(26,104,972,236),4,1200,488,118),
    @('faction-list',[Drawing.Rectangle]::new(26,380,972,236),500,1200,488,118),
    @('office-0',[Drawing.Rectangle]::new(26,654,972,186),4,1328,324,62),
    @('office-1',[Drawing.Rectangle]::new(26,850,972,186),336,1328,324,62),
    @('office-2',[Drawing.Rectangle]::new(26,1050,972,186),668,1328,324,62),
    @('office-3',[Drawing.Rectangle]::new(26,1254,972,186),1000,1328,324,62),
    @('duty-ready',[Drawing.Rectangle]::new(0,0,576,288),4,1400,144,72),
    @('duty-success',[Drawing.Rectangle]::new(0,288,576,288),156,1400,144,72),
    @('duty-waiting',[Drawing.Rectangle]::new(0,576,576,288),308,1400,144,72),
    @('duty-blocked',[Drawing.Rectangle]::new(0,864,576,288),460,1400,144,72)
)
foreach ($part in $parts) {
    $name,$frame,$x,$y,$w,$h = $part
    $rect = [Drawing.Rectangle]::new($x,$y,$w,$h)
    if ($rect.Right -gt 2048 -or $rect.Bottom -gt 2048) { throw $name }
    foreach ($other in $regions.Values) {
        if ($rect.IntersectsWith([Drawing.Rectangle]::new($other[0],$other[1],$other[2],$other[3]))) { throw $name }
    }
    $regions[$name] = @($x,$y,$w,$h)
    if ($frame -is [Drawing.Rectangle]) {
        $image = if ($name.StartsWith('duty-')) { $duties } else { $plates }
        $paint.DrawImage($image,$rect,$frame,[Drawing.GraphicsUnit]::Pixel)
    } else {
        $f = $source.frames.$frame
        $paint.DrawImage($sheet,$rect,[Drawing.Rectangle]::new($f.x,$f.y,$f.width,$f.height),[Drawing.GraphicsUnit]::Pixel)
    }
}
$duties.Dispose()
$plates.Dispose()
$paint.Dispose()
$sheet.Dispose()
$bytes = [byte[]]::new(56+2048*2048*4)
[Convert]::FromHexString('47543147303630303800000120000000010000000a0000000000000000000000040000001001bb00111021100c0000000000000000000001').CopyTo($bytes,0)
$bits = $atlas.LockBits([Drawing.Rectangle]::new(0,0,2048,2048),[Drawing.Imaging.ImageLockMode]::ReadOnly,[Drawing.Imaging.PixelFormat]::Format32bppArgb)
[Runtime.InteropServices.Marshal]::Copy($bits.Scan0,$bytes,56,$bytes.Length-56)
$atlas.UnlockBits($bits)
$atlas.Dispose()
$path = Join-Path $PSScriptRoot 'chart.g1t.gz'
$stream = [IO.Compression.GZipStream]::new([IO.File]::Create($path),[IO.Compression.CompressionLevel]::Optimal)
try { $stream.Write($bytes,0,$bytes.Length) } finally { $stream.Dispose() }
$regions | ConvertTo-Json -Compress | Set-Content -LiteralPath (Join-Path $PSScriptRoot 'regions.json') -Encoding utf8NoBOM
