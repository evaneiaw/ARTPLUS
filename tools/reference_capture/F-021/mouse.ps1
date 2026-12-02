param([int]$X,[int]$Y,[string]$Op='click',[int]$X2=0,[int]$Y2=0,[int]$Clicks=1,[int]$HoldMs=120)
# Injeta mouse via SendInput (o processo ArtPro+ NAO e elevado; UIA fica bloqueada em dialogo modal).
Add-Type @"
using System;
using System.Runtime.InteropServices;
public class MIn {
  [DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
  [DllImport("user32.dll")] public static extern void mouse_event(uint f, int dx, int dy, uint d, IntPtr e);
  public const uint LEFTDOWN = 0x0002, LEFTUP = 0x0004, MOVE = 0x0001;
  public static void Down() { mouse_event(LEFTDOWN, 0, 0, 0, IntPtr.Zero); }
  public static void Up() { mouse_event(LEFTUP, 0, 0, 0, IntPtr.Zero); }
  public static void Abs(int x, int y) {
    SetCursorPos(x, y);
  }
}
"@
function MoveTo([int]$x,[int]$y) {
  # movimento suave em 10 passos (apps Qt ignoram salto unico em alguns casos)
  $cx = [System.Windows.Forms.Cursor]::Position.X
  $cy = [System.Windows.Forms.Cursor]::Position.Y
  for ($i=1; $i -le 10; $i++) {
    $nx = [int]($cx + ($x-$cx)*$i/10); $ny = [int]($cy + ($y-$cy)*$i/10)
    [MIn]::SetCursorPos($nx, $ny); Start-Sleep -Milliseconds 15
  }
  [MIn]::SetCursorPos($x, $y)
  Start-Sleep -Milliseconds 60
}
Add-Type -AssemblyName System.Windows.Forms
if ($Op -eq 'click') {
  MoveTo $X $Y
  for ($c=0; $c -lt $Clicks; $c++) {
    [MIn]::Down(); Start-Sleep -Milliseconds $HoldMs; [MIn]::Up()
    if ($c -lt ($Clicks-1)) { Start-Sleep -Milliseconds 120 }
  }
  Write-Output "CLICK|$X,$Y|n=$Clicks"
} elseif ($Op -eq 'drag') {
  MoveTo $X $Y
  [MIn]::Down(); Start-Sleep -Milliseconds 250
  $steps = 25
  for ($i=1; $i -le $steps; $i++) {
    $nx = [int]($X + ($X2-$X)*$i/$steps); $ny = [int]($Y + ($Y2-$Y)*$i/$steps)
    [MIn]::SetCursorPos($nx, $ny); Start-Sleep -Milliseconds 25
  }
  [MIn]::SetCursorPos($X2, $Y2); Start-Sleep -Milliseconds 200
  [MIn]::Up()
  Write-Output "DRAG|$X,$Y -> $X2,$Y2"
} elseif ($Op -eq 'move') {
  MoveTo $X $Y
  Write-Output "MOVE|$X,$Y"
}
