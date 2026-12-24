# 자문회 업무 전용 명패. 가운데 두 글자는 원작 글꼴로 화면에서 그린다.
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$sheet = [Drawing.Bitmap]::new(576,1152)
$g = [Drawing.Graphics]::FromImage($sheet)
$g.SmoothingMode = 'AntiAlias'
$g.ScaleTransform(4,4)

function New-PlateBrush([string[]]$colors) {
    $rect = [Drawing.RectangleF]::new(0,2,144,68)
    $brush = [Drawing.Drawing2D.LinearGradientBrush]::new($rect,[Drawing.Color]::Black,[Drawing.Color]::White,90.0)
    $blend = [Drawing.Drawing2D.ColorBlend]::new($colors.Length)
    $blend.Colors = [Drawing.Color[]]@($colors | ForEach-Object { [Drawing.ColorTranslator]::FromHtml("#$_") })
    $blend.Positions = [single[]]@(0..($colors.Length-1) | ForEach-Object { $_ / ($colors.Length-1) })
    $brush.InterpolationColors = $blend
    return $brush
}
function Add-PlateLayer([Drawing.Brush]$brush,[float]$inset) {
    $state = $g.Save()
    $g.TranslateTransform(72,36)
    $g.ScaleTransform((72-$inset)/72,(36-$inset)/36)
    $g.TranslateTransform(-72,-36)
    $g.FillPolygon($brush,[Drawing.PointF[]]@(
        [Drawing.PointF]::new(2,19),[Drawing.PointF]::new(11,12),[Drawing.PointF]::new(17,3),
        [Drawing.PointF]::new(127,3),[Drawing.PointF]::new(133,12),[Drawing.PointF]::new(142,19),
        [Drawing.PointF]::new(142,53),[Drawing.PointF]::new(133,60),[Drawing.PointF]::new(127,69),
        [Drawing.PointF]::new(17,69),[Drawing.PointF]::new(11,60),[Drawing.PointF]::new(2,53)))
    $g.Restore($state)
}
$colors = @(
    @('b56610','f8c04a','ffe89b','f9ce62','bf7616'),
    @('072029','11534c','0c4741','073831','051f24'),
    @('202332','484956','363844','292b36','151621'),
    @('400c16','842033','701526','551020','300811')
)
$edge = New-PlateBrush @('382010','6b3712','47220d')
$metal = New-PlateBrush @('fff6bf','e9b34e','996027','ffe8a4','bd802d','754214','e3a84e')
$wire = New-PlateBrush @('b07831','fff0b2','d19838')
$jade = New-PlateBrush @('9b5c22','fde899','ae6413')
for ($i=0;$i -lt 4;$i++) {
    $enamel = New-PlateBrush $colors[$i]
    Add-PlateLayer $edge 0
    Add-PlateLayer $metal 1.7
    Add-PlateLayer $edge 5.2
    Add-PlateLayer $wire 6.7
    Add-PlateLayer $enamel 8
    foreach ($side in 1,-1) {
        $state = $g.Save()
        if ($side -lt 0) { $g.TranslateTransform(144,0); $g.ScaleTransform(-1,1) }
        $trim = [Drawing.Pen]::new($metal,2.0)
        $g.DrawBezier($trim,35,11,15,10,26,24,9,24)
        $g.DrawBezier($trim,35,61,15,62,26,48,9,48)
        $g.FillPolygon($edge,[Drawing.Point[]]@([Drawing.Point]::new(7,36),[Drawing.Point]::new(17,23),
            [Drawing.Point]::new(27,36),[Drawing.Point]::new(17,49)))
        $g.FillPolygon($jade,[Drawing.Point[]]@([Drawing.Point]::new(9,36),[Drawing.Point]::new(17,26),
            [Drawing.Point]::new(25,36),[Drawing.Point]::new(17,46)))
        $g.FillEllipse($enamel,13,32,8,8)
        $g.FillEllipse($wire,15,34,4,4)
        $trim.Dispose()
        $g.Restore($state)
    }
    $enamel.Dispose()
    $g.TranslateTransform(0,72)
}
$edge.Dispose()
$metal.Dispose()
$wire.Dispose()
$jade.Dispose()
$g.Dispose()
$sheet.Save((Join-Path $PSScriptRoot 'duty-plates.png'),[Drawing.Imaging.ImageFormat]::Png)
$sheet.Dispose()
