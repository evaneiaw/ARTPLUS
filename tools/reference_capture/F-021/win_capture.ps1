param(
  [Parameter(Mandatory=$true)][string]$Out,
  [string]$Mode = 'window'   # window = maior janela do processo ArtPro+ (recortada ao monitor); screen = tela inteira do monitor primario
)
# Captura a janela principal do ArtPro+ (maior HWND top-level do processo ArtPro+.exe),
# nunca o desktop/OpenCode/browser. Sem SetForegroundWindow.
Add-Type -AssemblyName System.Drawing
Add-Type @"
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
public class F18Cap {
  [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr h);
  [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
  [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
  [DllImport("user32.dll")] public static extern int GetWindowTextLength(IntPtr h);
  [DllImport("user32.dll")] public static extern int GetWindowText(IntPtr h, System.Text.StringBuilder s, int n);
  [DllImport("user32.dll")] public static extern IntPtr GetWindow(IntPtr h, uint cmd);
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }
  public delegate bool EnumProc(IntPtr h, IntPtr p);
  [DllImport("user32.dll")] public static extern bool EnumWindows(EnumProc cb, IntPtr p);
  public static List<IntPtr> Wins = new List<IntPtr>();
  public static bool Cb(IntPtr h, IntPtr p) { if (IsWindowVisible(h)) Wins.Add(h); return true; }
  public static List<IntPtr> All() { Wins.Clear(); EnumWindows(Cb, IntPtr.Zero); return Wins; }
}
"@
[F18Cap]::SetProcessDPIAware() | Out-Null
$pidArt = (Get-Process -Name 'ArtPro+' -ErrorAction SilentlyContinue |
           Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1).Id
if (-not $pidArt) { Write-Output 'NO_ARTPlus'; exit 2 }
$best = [IntPtr]::Zero; $bestArea = 0; $bestRect = $null; $bestTitle = ''
foreach ($h in [F18Cap]::All()) {
  $wpid = 0; [F18Cap]::GetWindowThreadProcessId($h, [ref]$wpid) | Out-Null
  if ($wpid -ne $pidArt) { continue }
  $r = New-Object F18Cap+RECT
  [F18Cap]::GetWindowRect($h, [ref]$r) | Out-Null
  $w = $r.Right - $r.Left; $hh = $r.Bottom - $r.Top
  if ($w -le 0 -or $hh -le 0) { continue }
  $sb = New-Object System.Text.StringBuilder 512
  [F18Cap]::GetWindowText($h, $sb, 512) | Out-Null
  if (($w * $hh) -gt $bestArea) { $bestArea = $w * $hh; $best = $h; $bestRect = $r; $bestTitle = $sb.ToString() }
}
if ($best -eq [IntPtr]::Zero) { Write-Output 'NO_TOPLEVEL_ARTPlus'; exit 3 }
if ($Mode -eq 'screen') { $l = 0; $t = 0; $w = 1920; $h = 1032 }
else {
  $l = $bestRect.Left; $t = $bestRect.Top
  $w = $bestRect.Right - $bestRect.Left; $h = $bestRect.Bottom - $bestRect.Top
  if ($l -lt 0) { $w += $l; $l = 0 }
  if ($t -lt 0) { $h += $t; $t = 0 }
  if (($l + $w) -gt 1920) { $w = 1920 - $l }
  if (($t + $h) -gt 1080) { $h = 1080 - $t }
}
$bmp = New-Object System.Drawing.Bitmap($w, $h)
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.CopyFromScreen($l, $t, 0, 0, (New-Object System.Drawing.Size($w, $h)))
$dir = Split-Path -Parent $Out
if (-not (Test-Path $dir)) { New-Item -ItemType Directory -Force -Path $dir | Out-Null }
$bmp.Save($Out, [System.Drawing.Imaging.ImageFormat]::Png)
$g.Dispose(); $bmp.Dispose()
Write-Output "SHOT|$Out|${w}x${h}|at=$l,$t|hwnd=$best|title=$bestTitle"
