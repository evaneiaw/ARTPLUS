Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes
$p = Get-Process -Name 'ArtPro+' -ErrorAction SilentlyContinue |
     Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
if (-not $p) { Write-Output 'NO_ARTPRO'; exit 2 }
Write-Output "PID=$($p.Id)"
$desk = [System.Windows.Automation.AutomationElement]::RootElement
$all = $desk.FindAll([System.Windows.Automation.TreeScope]::Children, [System.Windows.Automation.Condition]::TrueCondition)
foreach ($w in $all) {
  if ($w.Current.ProcessId -ne $p.Id) { continue }
  $r = $w.Current.BoundingRectangle
  Write-Output ("W|{0}|{1}|{2}x{3}@{4},{5}|off={6}|hwnd={7}" -f $w.Current.Name, $w.Current.ControlType.ProgrammaticName, [int]$r.Width, [int]$r.Height, [int]$r.X, [int]$r.Y, $w.Current.IsOffscreen, $w.Current.NativeWindowHandle)
}
Write-Output '--- elevated check ---'
Add-Type @"
using System;
using System.Runtime.InteropServices;
public class Tok {
  [DllImport("advapi32.dll", SetLastError=true)] public static extern bool OpenProcessToken(IntPtr h, uint acc, out IntPtr tok);
  [DllImport("advapi32.dll", SetLastError=true)] public static extern bool GetTokenInformation(IntPtr tok, int cls, out int info, int len, out int ret);
  [DllImport("kernel32.dll", SetLastError=true)] public static extern IntPtr OpenProcess(uint acc, bool inh, uint pid);
  [DllImport("kernel32.dll")] public static extern bool CloseHandle(IntPtr h);
}
"@
$h = [Tok]::OpenProcess(0x1000, $false, [uint32]$p.Id)  # PROCESS_QUERY_LIMITED_INFORMATION
if ($h -eq [IntPtr]::Zero) { Write-Output "OpenProcess FAIL err=$([Runtime.InteropServices.Marshal]::GetLastWin32Error())" } else {
  $tok = [IntPtr]::Zero
  if ([Tok]::OpenProcessToken($h, 0x0008, [ref]$tok)) {   # TOKEN_QUERY
    $val = 0; $ret = 0
    if ([Tok]::GetTokenInformation($tok, 20, [ref]$val, 4, [ref]$ret)) { Write-Output "TokenElevation=$val (1=elevado)" }
    else { Write-Output "GetTokenInformation FAIL err=$([Runtime.InteropServices.Marshal]::GetLastWin32Error())" }
  } else { Write-Output "OpenProcessToken FAIL err=$([Runtime.InteropServices.Marshal]::GetLastWin32Error())" }
  [Tok]::CloseHandle($h) | Out-Null
}
