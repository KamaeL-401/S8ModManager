param([int]$ProcessId, [string]$Out)
# 창 초점을 바꾸지 않고 게임 창만 그림으로 받는다(PrintWindow, 렌더 내용 포함).
Add-Type -AssemblyName System.Drawing
Add-Type @'
using System; using System.Runtime.InteropServices;
public static class W {
  [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr dc, uint f);
  [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h, out R r);
  [StructLayout(LayoutKind.Sequential)] public struct R { public int L, T, Ri, B; }
}
'@
$h = (Get-Process -Id $ProcessId).MainWindowHandle
$r = New-Object W+R; [void][W]::GetClientRect($h, [ref]$r)
$bmp = New-Object Drawing.Bitmap ($r.Ri - $r.L), ($r.B - $r.T)
$g = [Drawing.Graphics]::FromImage($bmp); $dc = $g.GetHdc()
[void][W]::PrintWindow($h, $dc, 3); $g.ReleaseHdc($dc)
$bmp.Save($Out, [Drawing.Imaging.ImageFormat]::Png); "$($bmp.Width)x$($bmp.Height)"
