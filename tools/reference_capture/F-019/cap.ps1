param(
  [Parameter(Mandatory=$true)][string]$Out,
  [int]$L = -1, [int]$T = -1, [int]$W = -1, [int]$H = -1,
  [switch]$Screen,
  [switch]$Region,
  [int]$Scale = 1
)
# Captura a janela do ArtPro+ por PrintWindow (nao inclui janelas sobrepostas,
# ex. painel flutuante do RustDesk). -Screen usa CopyFromScreen recortado ao rect da janela.
Add-Type -AssemblyName System.Drawing
Add-Type @"
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
public class F19Cap {
  [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr h);
  [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
  [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
  [DllImport("user32.dll")] public static extern int GetWindowTextLength(IntPtr h);
  [DllImport("user32.dll")] public static extern int GetWindowText(IntPtr h, System.Text.StringBuilder s, int n);
  [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr hdc, uint flags);
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }
  public delegate bool EnumProc(IntPtr h, IntPtr p);
  [DllImport("user32.dll")] public static extern bool EnumWindows(EnumProc cb, IntPtr p);
  public static List<IntPtr> Wins = new List<IntPtr>();
  public static bool Cb(IntPtr h, IntPtr p) { if (IsWindowVisible(h)) Wins.Add(h); return true; }
  public static List<IntPtr> All() { Wins.Clear(); EnumWindows(Cb, IntPtr.Zero); return Wins; }
}
"@
if ($Region) {
  $bmp = New-Object System.Drawing.Bitmap($W, $H)
  $g = [System.Drawing.Graphics]::FromImage($bmp)
  $g.CopyFromScreen($L, $T, 0, 0, (New-Object System.Drawing.Size($W, $H)))
  $dir = Split-Path -Parent $Out
  if (-not (Test-Path $dir)) { New-Item -ItemType Directory -Force -Path $dir | Out-Null }
  if ($Scale -gt 1) { $sb2 = New-Object System.Drawing.Bitmap([int]($W*$Scale)), ([int]($H*$Scale)); $g2 = [System.Drawing.Graphics]::FromImage($sb2); $g2.InterpolationMode = 'HighQualityBicubic'; $g2.DrawImage($bmp, 0, 0, $sb2.Width, $sb2.Height); $g2.Dispose(); $bmp.Dispose(); $bmp = $sb2 }
  $bmp.Save($Out, [System.Drawing.Imaging.ImageFormat]::Png)
  $g.Dispose(); $bmp.Dispose()
  Write-Output "SHOT|$Out|$($bmp.Width)x$($bmp.Height)|region=$L,$T"
  exit 0
}
[F19Cap]::SetProcessDPIAware() | Out-Null
$pidArt = (Get-Process -Name 'ArtPro+' -ErrorAction SilentlyContinue |
           Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1).Id
if (-not $pidArt) { Write-Output 'NO_ARTPlus'; exit 2 }
$best = [IntPtr]::Zero; $bestArea = 0; $bestRect = $null; $bestTitle = ''
foreach ($h in [F19Cap]::All()) {
  $wpid = 0; [F19Cap]::GetWindowThreadProcessId($h, [ref]$wpid) | Out-Null
  if ($wpid -ne $pidArt) { continue }
  $r = New-Object F19Cap+RECT
  [F19Cap]::GetWindowRect($h, [ref]$r) | Out-Null
  $w = $r.Right - $r.Left; $hh = $r.Bottom - $r.Top
  if ($w -le 0 -or $hh -le 0) { continue }
  $sb = New-Object System.Text.StringBuilder 512
  [F19Cap]::GetWindowText($h, $sb, 512) | Out-Null
  if (($w * $hh) -gt $bestArea) { $bestArea = $w * $hh; $best = $h; $bestRect = $r; $bestTitle = $sb.ToString() }
}
if ($best -eq [IntPtr]::Zero) { Write-Output 'NO_TOPLEVEL_ARTPlus'; exit 3 }
$wl = $bestRect.Left; $wt = $bestRect.Top
$ww = $bestRect.Right - $bestRect.Left; $wh = $bestRect.Bottom - $bestRect.Top
if ($Screen) {
  $l = $wl; $t = $wt; $w = $ww; $h = $wh
  if ($l -lt 0) { $w += $l; $l = 0 }
  if ($t -lt 0) { $h += $t; $t = 0 }
  if (($l + $w) -gt 1920) { $w = 1920 - $l }
  if (($t + $h) -gt 1080) { $h = 1080 - $t }
  $bmp = New-Object System.Drawing.Bitmap($w, $h)
  $g = [System.Drawing.Graphics]::FromImage($bmp)
  $g.CopyFromScreen($l, $t, 0, 0, (New-Object System.Drawing.Size($w, $h)))
} else {
  $bmp = New-Object System.Drawing.Bitmap($ww, $wh)
  $g = [System.Drawing.Graphics]::FromImage($bmp)
  $hdc = $g.GetHdc()
  [F19Cap]::PrintWindow($best, $hdc, 2) | Out-Null
  $g.ReleaseHdc($hdc)
}
$dir = Split-Path -Parent $Out
if (-not (Test-Path $dir)) { New-Item -ItemType Directory -Force -Path $dir | Out-Null }
# recorte opcional relativo ao rect da janela
if ($L -ge 0) {
  $cl = [Math]::Max(0, $L - $wl); $ct = [Math]::Max(0, $T - $wt)
  $cw = [Math]::Min($W, $bmp.Width - $cl); $ch = [Math]::Min($H, $bmp.Height - $ct)
  if ($cw -gt 0 -and $ch -gt 0) {
    $crop = New-Object System.Drawing.Bitmap($cw, $ch)
    $gc = [System.Drawing.Graphics]::FromImage($crop)
    $gc.DrawImage($bmp, (New-Object System.Drawing.Rectangle(0,0,$cw,$ch)), (New-Object System.Drawing.Rectangle($cl,$ct,$cw,$ch)), [System.Drawing.GraphicsUnit]::Pixel)
    $gc.Dispose(); $bmp.Dispose(); $bmp = $crop
  }
}
if ($Scale -gt 1) { $sb2 = New-Object System.Drawing.Bitmap([int]($bmp.Width*$Scale)), ([int]($bmp.Height*$Scale)); $g2 = [System.Drawing.Graphics]::FromImage($sb2); $g2.InterpolationMode = 'HighQualityBicubic'; $g2.DrawImage($bmp, 0, 0, $sb2.Width, $sb2.Height); $g2.Dispose(); $bmp.Dispose(); $bmp = $sb2 }
$bmp.Save($Out, [System.Drawing.Imaging.ImageFormat]::Png)
$g.Dispose(); $bmp.Dispose()
Write-Output "SHOT|$Out|win=${ww}x${wh}@$wl,$wt|hwnd=$best|title=$bestTitle"
