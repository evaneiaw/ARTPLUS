param(
  [string]$Out = '',
  [string]$Menu = '',
  [string]$Item = '',
  [string]$Click = '',
  [string]$ClickType = 'invoke',
  [switch]$Escape,
  [int]$X = -9999,
  [int]$Y = -9999,
  [int]$Wait = 600
)
Add-Type -AssemblyName System.Drawing
Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes
Add-Type @"
using System;
using System.Runtime.InteropServices;
public class AppShotW32 {
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
  [DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
  [DllImport("user32.dll")] public static extern void mouse_event(uint f, uint dx, uint dy, uint d, IntPtr e);
  [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }
}
"@

$p = Get-Process ArtPlus -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
if (-not $p) { Write-Output 'NO_ARTPlus'; exit 2 }
$handle = $p.MainWindowHandle
if ($Escape) {
  Add-Type -AssemblyName System.Windows.Forms
  [AppShotW32]::SetForegroundWindow($handle) | Out-Null
  Start-Sleep -Milliseconds 200
  [System.Windows.Forms.SendKeys]::SendWait('{ESC}')
  Start-Sleep -Milliseconds 400
  $p = Get-Process ArtPlus -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
  $handle = $p.MainWindowHandle
}
$root = [System.Windows.Automation.AutomationElement]::FromHandle($handle)

function Find-Element($name, $type) {
  $cond = New-Object System.Windows.Automation.AndCondition(
    (New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::NameProperty, $name)),
    (New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty, $type)))
  return $root.FindFirst([System.Windows.Automation.TreeScope]::Descendants, $cond)
}

[AppShotW32]::SetForegroundWindow($handle) | Out-Null
Start-Sleep -Milliseconds 250

if ($Menu -ne '') {
  $m = Find-Element $Menu ([System.Windows.Automation.ControlType]::MenuItem)
  if (-not $m) { Write-Output "NO_MENU:$Menu"; exit 3 }
  $ec = $m.GetCurrentPattern([System.Windows.Automation.ExpandCollapsePattern]::Pattern)
  $ec.Expand()
  Start-Sleep -Milliseconds $Wait
}

if ($Item -ne '') {
  $it = Find-Element $Item ([System.Windows.Automation.ControlType]::MenuItem)
  if (-not $it) { Write-Output "NO_ITEM:$Item"; exit 4 }
  $ip = $it.GetCurrentPattern([System.Windows.Automation.InvokePattern]::Pattern)
  $ip.Invoke()
  Start-Sleep -Milliseconds $Wait
}

if ($Click -ne '') {
  $el = Find-Element $Click ([System.Windows.Automation.ControlType]::Button)
  if (-not $el) {
    $el = Find-Element $Click ([System.Windows.Automation.ControlType]::CheckBox)
  }
  if (-not $el) { Write-Output "NO_CONTROL:$Click"; exit 5 }
  if ($ClickType -eq 'toggle') {
    $tp = $el.GetCurrentPattern([System.Windows.Automation.TogglePattern]::Pattern)
    $tp.Toggle()
  } else {
    $ip = $el.GetCurrentPattern([System.Windows.Automation.InvokePattern]::Pattern)
    $ip.Invoke()
  }
  Start-Sleep -Milliseconds $Wait
}

if ($X -ne -9999) {
  [AppShotW32]::SetCursorPos($X, $Y) | Out-Null
  Start-Sleep -Milliseconds 120
  [AppShotW32]::mouse_event(0x0002, 0, 0, 0, [IntPtr]::Zero)
  Start-Sleep -Milliseconds 60
  [AppShotW32]::mouse_event(0x0004, 0, 0, 0, [IntPtr]::Zero)
  Start-Sleep -Milliseconds $Wait
}

if ($Out -ne '') {
  $r = New-Object AppShotW32+RECT
  [AppShotW32]::GetWindowRect($handle, [ref]$r) | Out-Null
  $bw = $r.Right - $r.Left
  $bh = $r.Bottom - $r.Top
  $bmp = New-Object System.Drawing.Bitmap($bw, $bh)
  $g = [System.Drawing.Graphics]::FromImage($bmp)
  $g.CopyFromScreen($r.Left, $r.Top, 0, 0, (New-Object System.Drawing.Size($bw, $bh)))
  $dir = Split-Path -Parent $Out
  if ($dir -and -not (Test-Path $dir)) { New-Item -ItemType Directory -Force -Path $dir | Out-Null }
  $bmp.Save($Out, [System.Drawing.Imaging.ImageFormat]::Png)
  $g.Dispose(); $bmp.Dispose()
  Write-Output "SHOT|$Out|$bw x $bh"
}
