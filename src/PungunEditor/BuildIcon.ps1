# Package the existing 풍운 start-screen wordmark as a multiresolution Windows icon.
Add-Type -AssemblyName System.Drawing
$source = [Drawing.Bitmap]::FromFile((Resolve-Path "$PSScriptRoot/../../docs/design/pungun-logo.png").Path)
$sizes = 16,20,24,32,40,48,64,96,128,256
$writer = [IO.BinaryWriter]::new([IO.File]::Create("$PSScriptRoot/Pungun.ico"))
try {
    $writer.Write([uint16]0)
    $writer.Write([uint16]1)
    $writer.Write([uint16]$sizes.Count)
    $offset = 6 + 16*$sizes.Count
    $images = [Collections.Generic.List[byte[]]]::new()
    foreach ($size in $sizes) {
        $bitmap = [Drawing.Bitmap]::new($size,$size)
        $graphics = [Drawing.Graphics]::FromImage($bitmap)
        $stream = [IO.MemoryStream]::new()
        try {
            $graphics.InterpolationMode = 'HighQualityBicubic'
            $graphics.PixelOffsetMode = 'HighQuality'
            if ($size -le 40) {
                $crop = [Drawing.Rectangle]::new(43,0,202,210)
            } else {
                $crop = [Drawing.Rectangle]::new(36,0,516,211)
            }
            $h = [Math]::Min([int]$size,[int]($size*$crop.Height/$crop.Width))
            $graphics.DrawImage($source,[Drawing.Rectangle]::new(0,[int](($size-$h)/2),$size,$h),$crop,[Drawing.GraphicsUnit]::Pixel)
            $bitmap.Save($stream,[Drawing.Imaging.ImageFormat]::Png)
            $images.Add($stream.ToArray())
            $writer.Write([byte]($size%256))
            $writer.Write([byte]($size%256))
            $writer.Write([uint16]0)
            $writer.Write([uint16]1)
            $writer.Write([uint16]32)
            $writer.Write([int]$stream.Length)
            $writer.Write([int]$offset)
            $offset += $stream.Length
        } finally { $graphics.Dispose(); $bitmap.Dispose(); $stream.Dispose() }
    }
    foreach ($bytes in $images) { $writer.Write($bytes) }
} finally { $writer.Dispose(); $source.Dispose() }
