param([string]$Menu = '')
# Lista TODOS os MenuItems descendentes da janela principal (sem filtro de y).
# Se -Menu for informado, expande antes. Nao invoca nada.
Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes
$p = Get-Process -Name 'ArtPro+' -ErrorAction SilentlyContinue |
     Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
if (-not $p) { Write-Output 'NO_ARTPRO'; exit 2 }
$desk = [System.Windows.Automation.AutomationElement]::RootElement
$condW = New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty, [System.Windows.Automation.ControlType]::Window)
$wins = $desk.FindAll([System.Windows.Automation.TreeScope]::Children, $condW)
$root = $null; $best = 0
foreach ($w in $wins) {
  if ($w.Current.ProcessId -ne $p.Id) { continue }
  $r = $w.Current.BoundingRectangle
  if (($r.Width * $r.Height) -gt $best) { $best = $r.Width * $r.Height; $root = $w }
}
if (-not $root) { Write-Output 'NO_WINDOW'; exit 3 }

if ($Menu -ne '') {
  $cond = New-Object System.Windows.Automation.AndCondition(
    (New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::NameProperty, $Menu)),
    (New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty, [System.Windows.Automation.ControlType]::MenuItem)))
  $m = $root.FindFirst([System.Windows.Automation.TreeScope]::Descendants, $cond)
  if (-not $m) { Write-Output "NO_MENU|$Menu"; exit 5 }
  try { $m.GetCurrentPattern([System.Windows.Automation.ExpandCollapsePattern]::Pattern).Expand() } catch {}
  Start-Sleep -Milliseconds 800
}

$cond = New-Object System.Windows.Automation.PropertyCondition([System.Windows.Automation.AutomationElement]::ControlTypeProperty, [System.Windows.Automation.ControlType]::MenuItem)
$all = $root.FindAll([System.Windows.Automation.TreeScope]::Descendants, $cond)
Write-Output "COUNT=$($all.Count)"
foreach ($e in $all) {
  $r = $e.Current.BoundingRectangle
  Write-Output ("M|{0}|en={1}|off={2}|{3}x{4}@{5},{6}" -f $e.Current.Name, $e.Current.IsEnabled, $e.Current.IsOffscreen, [int]$r.Width, [int]$r.Height, [int]$r.X, [int]$r.Y)
}
